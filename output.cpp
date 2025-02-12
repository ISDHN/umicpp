#include "include/output.h"

OutputWorker::OutputWorker(samFile *output_file, sam_hdr_t *header) : output_file(output_file), header(header) {
	output_queue = new moodycamel::ConcurrentQueue<bam1_t *>();
	output_thread = new std::thread(&OutputWorker::output, this);
	sam_hdr_write(output_file, header);
}

OutputWorker::~OutputWorker() {
	delete output_thread;
	delete output_queue;
}

void OutputWorker::close() {
	running = false;
	output_thread->join();
}

void OutputWorker::output() {
	bam1_t *record;
	while (running) {
		if (output_queue->try_dequeue(record)) {
			int res = sam_write1(output_file, header, record);
			assert(res >= 0);
			bam_destroy1(record);
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
	while (output_queue->try_dequeue(record)) {
		int res = sam_write1(output_file, header, record);
		assert(res >= 0);
		bam_destroy1(record);
	}
}

void OutputWorker::submit(bam1_t *record) {
	output_queue->enqueue(record);
}