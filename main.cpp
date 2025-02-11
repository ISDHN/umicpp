#include "include/common.h"
#include "include/output.h"
#include "include/worker_pool.h"
#include "include/alignment.h"
#include "include/bitset.h"
#include "include/freq.h"
#include "include/merge.h"
#include "include/parallel_hashmap/phmap.h"
#include <getopt.h>

auto options = "T:o:i:";

using UmiMap = phmap::parallel_flat_hash_map<BitSet *, ReadFreq *, hash_bitset, phmap::priv::hash_default_eq<BitSet *>, phmap::priv::Allocator<phmap::priv::Pair<const BitSet *, ReadFreq *>>, 5, std::shared_mutex>;

using AlignMap = phmap::parallel_flat_hash_map<Alignment *, UmiMap *, hash_alignment, phmap::priv::hash_default_eq<Alignment *>, phmap::priv::Allocator<phmap::priv::Pair<const Alignment *, UmiMap *>>, 8, std::shared_mutex>;

struct read_in_args {
	AlignMap *align_map;
	bam1_t *record;
	int *umi_length;
};

void process_read(void *args) {
	read_in_args *read_args = (read_in_args *)args;

	if (read_args->record->core.flag & BAM_FUNMAP) {
		bam_destroy1(read_args->record);
		return;
	}

	int *umi_length = read_args->umi_length;
	AlignMap *align = read_args->align_map;
	Alignment *alignment = new Alignment(read_args->record);
	SAMRead *read = new SAMRead(read_args->record);

	BitSet *umi = read->get_umi(*umi_length);
	if (*umi_length == -1) {
		*umi_length = read->get_umi_length();
	}

	auto modify_umi = [umi, read](std::pair<BitSet *, ReadFreq *> entry) {
		ReadFreq *prev = entry.second;
		prev->read = avg_qual_merge(read, prev->read);
		prev->freq++;
		delete umi;
	};

	auto create_umi = [umi, read](auto ctor) {
		ctor(umi, new ReadFreq(read, 1));
	};

	auto modify_align = [alignment, umi, modify_umi, create_umi](std::pair<Alignment *, UmiMap *> entry) {
		UmiMap *umi_read = entry.second;
		umi_read->lazy_emplace_l(umi, modify_umi, create_umi);
		delete alignment;
	};

	auto create_align = [alignment, umi, read](auto ctor) {
		UmiMap *umi_read = new UmiMap(4);
		umi_read->insert({umi, new ReadFreq(read, 1)});
		ctor(alignment, umi_read);
	};

	align->lazy_emplace_l(alignment, modify_align, create_align);

	delete read_args;
}

int dedup_and_merge(samFile *input_file, sam_hdr_t *header, OutputWorker *output, WorkerPool *pool) {
	std::string umi_separator = "_";
	SAMRead::set_default_umi_pattern(umi_separator);

	int umi_length = -1; // auto-detect
	int k = 1;
	double percentage = 0.5;
	AlignMap *align_map = new AlignMap(1 << 16);

	int res = 0;
	pool->set_limit(8);
	bam1_t *plhd = bam_init1();
	while ((res = sam_read1(input_file, header, plhd)) >= 0) {
		bam1_t *record = bam_init1();
		bam_copy1(record, plhd);
		read_in_args *args = new read_in_args{align_map, record, &umi_length};
		pool->submit(process_read, args);
	}
	if (res < -1) {
		std::cerr << "Error reading record" << std::endl;
		assert(0);
	}
	bam_destroy1(plhd);

	pool->wait_until_done();
	std::cout << "read count " << align_map->size() << std::endl;
	align_map->for_each_m([](std::pair<Alignment *, UmiMap *> entry) {
		Alignment *alignment = entry.first;
		UmiMap *umi_map = entry.second;
		delete alignment;
		umi_map->for_each_m([](std::pair<BitSet *, ReadFreq *> entry) {
			BitSet *umi = entry.first;
			ReadFreq *read_freq = entry.second;
			delete umi;
			delete read_freq;
		});
		delete umi_map;
	});
	delete align_map;
	return 0;
}

int main(int argc, const char **argv) {
	int n_thread;
	int c;
	samFile *input_file;
	samFile *output_file;
	while ((c = getopt(argc, (char *const *)argv, options)) != -1) {
		switch (c) {
			case 'T':
				n_thread = std::stoi(optarg);
				break;
			case 'o':
				output_file = sam_open(optarg, "w");
				break;
			case 'i':
				input_file = sam_open(optarg, "rb");
				break;
			default:
				std::cerr << "Unknown option: " << c << std::endl;
				return 1;
		}
	}
	sam_hdr_t *read_header = sam_hdr_read(input_file);
	assert(read_header);
	OutputWorker *output = new OutputWorker(output_file, read_header);
	WorkerPool *pool = new WorkerPool(n_thread);

	int res = dedup_and_merge(input_file, read_header, output, pool);

	delete pool;
	delete output;
	sam_hdr_destroy(read_header);
	sam_close(input_file);
	sam_close(output_file);
	return res;
}