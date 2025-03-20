#include "include/common.h"
#include "include/output.h"
#include "include/worker_pool.h"
#include "include/alignment.h"
#include "include/bitset.h"
#include "include/freq.h"
#include "include/merge.h"
#include "include/data.h"
#include "include/map_alias.h"
#include "include/parallel_algo.h"
#include <getopt.h>

auto options = "T:o:i:";

struct read_in_args {
	AlignMap *align_map;
	sam_hdr_t *header;
	bam1_t *record;
	int *umi_length;
};

struct dedup_args {
	UmiMap *umi_map;
	OutputWorker *output;
	int umi_length;
	int k;
	double percentage;
};

void process_read(void *args) {
	read_in_args *read_args = (read_in_args *)args;

	if (read_args->record->core.flag & BAM_FUNMAP) {
		bam_destroy1(read_args->record);
		return;
	}

	int *umi_length = read_args->umi_length;
	AlignMap *align = read_args->align_map;
	Alignment *alignment = new Alignment(read_args->header, read_args->record);
	SAMRead *read = new SAMRead(read_args->record);

	BitSet *umi = read->get_umi(*umi_length);
	if (*umi_length == -1) {
		*umi_length = read->get_umi_length();
	}

	AlignMap::accessor align_pair;
	if (align->insert(align_pair, alignment)) {
		UmiMap *umi_read = new UmiMap(4);
		umi_read->insert({umi, new ReadFreq(read, 1)});
		align_pair->second = umi_read;
	} else {
		align->find(align_pair, alignment);
		UmiMap *umi_read = align_pair->second;
		UmiMap::accessor umi_pair;
		if (umi_read->insert(umi_pair, umi)) {
			umi_pair->second = new ReadFreq(read, 1);
		} else {
			ReadFreq *prev = umi_pair->second;
			prev->read = avg_qual_merge(read, prev->read);
			prev->freq++;
		}
		delete alignment;
	}

	delete read_args;
}

void dedup(void *arg) {
	dedup_args *dedup_arg = (dedup_args *)arg;
	auto data = new ParallelFenwickBKTree();
	auto deduped = parallel_directional(dedup_arg->umi_map, data, dedup_arg->umi_length, dedup_arg->k, dedup_arg->percentage);
	dedup_arg->output->submit(deduped);
	delete dedup_arg;
	delete deduped;
	delete data;
}

int dedup_and_merge(samFile *input_file, sam_hdr_t *header, OutputWorker *output, WorkerPool *pool) {
	std::string umi_separator = "_";
	SAMRead::set_default_umi_pattern(umi_separator);

	int umi_length = -1; // auto-detect
	int k = 1;
	double percentage = 0.5;
	AlignMap *align_map = new AlignMap(1 << 16);

	int res = 0;
	int total_count = 0;
	pool->set_limit(-1);
	bam1_t *plhd = bam_init1();
	while ((res = sam_read1(input_file, header, plhd)) >= 0) {
		total_count++;
		bam1_t *record = bam_init1();
		assert(record);
		record = bam_copy1(record, plhd);
		assert(record);
		read_in_args *args = new read_in_args{align_map, header, record, &umi_length};
		pool->submit(process_read, args);
	}
	if (res < -1) {
		std::cerr << "Error reading record" << std::endl;
		assert(0);
	}
	bam_destroy1(plhd);

	pool->wait_until_done();
	int align_pos_count = align_map->size();
	std::cerr << "Done with reading! Total count: " << total_count << "; align count: " << align_pos_count << std::endl;

	int umi_count(0);

	for (auto entry = align_map->begin(); entry != align_map->end(); entry++) {
		delete entry->first;
		UmiMap *umi_map = entry->second;
		umi_count += umi_map->size();
		dedup_args *args = new dedup_args{umi_map, output, umi_length, k, percentage};
		pool->submit(dedup, args);
	}

	pool->wait_until_done();
	std::cerr << "Done with dedupping! umi count: " << umi_count << std::endl;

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
	output->close();
	delete output;
	sam_hdr_destroy(read_header);
	sam_close(input_file);
	sam_close(output_file);
	return res;
}