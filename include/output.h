#ifndef __OUTPUT_H__
#define __OUTPUT_H__

#include "common.h"
#include <queue>
#include <thread>
#include "concurrent_queue.h"

class OutputWorker {
  private:
	samFile *output_file;
	sam_hdr_t *header;
	moodycamel::ConcurrentQueue<bam1_t *> *output_queue;
	bool running = true;
	std::thread *output_thread;

  public:
	void output();
	void close();
	void submit(bam1_t *record);
	OutputWorker(samFile *output_file, sam_hdr_t *header);
	~OutputWorker();
};

#endif