#ifndef __OUTPUT_H__
#define __OUTPUT_H__

#include "common.h"
#include "sam_read.h"
#include <queue>
#include <thread>
#include <htslib/thread_pool.h>
#include "concurrent_queue.h"

constexpr int BAM_BLOCK_SIZE = 2 * 1024 * 1024;

class OutputWorker {
  private:
	samFile *output_file;
	sam_hdr_t *header;
	moodycamel::ConcurrentQueue<SAMRead *> output_queue;
	bool running = true;
	htsThreadPool p = {NULL, 0};
	std::thread output_thread;

  public:
	void output();
	void close();
	void submit(std::vector<SAMRead *> *records);
	OutputWorker(samFile *output_file, sam_hdr_t *header);
};

#endif