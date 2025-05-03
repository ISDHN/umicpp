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
	std::mutex _mutex;
	samFile *output_file;
	sam_hdr_t *header;
	htsThreadPool p = {NULL, 0};

  public:
	void close();
	void submit(std::vector<SAMRead *> *record);
	void submit(SAMRead *records);
	OutputWorker(samFile *output_file, sam_hdr_t *header);
};

#endif