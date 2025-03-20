#include "include/output.h"

OutputWorker::OutputWorker(samFile *output_file, sam_hdr_t *header) : output_file(output_file), header(header) {
	output_queue = new moodycamel::ConcurrentQueue<SAMRead *>();
	output_thread = new std::thread(&OutputWorker::output, this);
	hts_set_opt(output_file, HTS_OPT_BLOCK_SIZE, BAM_BLOCK_SIZE);
	hts_set_threads(output_file, 8);
	int res = sam_hdr_write(output_file, header);
	assert(res != -1);
}

OutputWorker::~OutputWorker() {
	sam_close(output_file);
	delete output_thread;
	delete output_queue;
}

void OutputWorker::close() {
	running = false;
	output_thread->join();
}

void OutputWorker::output() {
	SAMRead *record;
	int count = 0;
	while (running) {
		if (output_queue->try_dequeue(record)) {
			int res = sam_write1(output_file, header, record->to_sam_record());
			delete record;
			assert(res >= 0);
			count++;
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
	while (output_queue->try_dequeue(record)) {
		int res = sam_write1(output_file, header, record->to_sam_record());
		delete record;
		assert(res >= 0);
		count++;
	}
	std::cerr << "Wrote " << count << " records after dedup" << std::endl;
}

void OutputWorker::submit(std::vector<SAMRead *> *records) {
	output_queue->enqueue_bulk(records->begin(), records->size());
}