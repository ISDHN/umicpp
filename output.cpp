#include "include/output.h"

OutputWorker::OutputWorker(samFile *output_file, sam_hdr_t *header) : output_file(output_file), header(header), output_queue() {
	hts_set_opt(output_file, HTS_OPT_BLOCK_SIZE, BAM_BLOCK_SIZE);
	p.pool = hts_tpool_init(10);
	p.qsize = 20;
	hts_set_opt(output_file, HTS_OPT_THREAD_POOL, &p);
	int res = sam_hdr_write(output_file, header);
	assert(res != -1);
	output_thread = std::thread(&OutputWorker::output, this);
}

void OutputWorker::close() {
	running = false;
	output_thread.join();
	sam_close(output_file);
	hts_tpool_destroy(p.pool);
}

void OutputWorker::output() {
	SAMRead *record;
	int count = 0;
	while (running) {
		if (output_queue.try_dequeue(record)) {
			int res = sam_write1(output_file, header, record->to_sam_record());
			delete record;
			assert(res >= 0);
			count++;
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
	while (output_queue.try_dequeue(record)) {
		int res = sam_write1(output_file, header, record->to_sam_record());
		delete record;
		assert(res >= 0);
		count++;
	}
	std::cerr << "Wrote " << count << " records after dedup" << std::endl;
}

void OutputWorker::submit(std::vector<SAMRead *> *records) {
	output_queue.enqueue_bulk(records->begin(), records->size());
}