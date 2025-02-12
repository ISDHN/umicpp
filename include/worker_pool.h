#ifndef __WORKER_POOL_H__
#define __WORKER_POOL_H__

#include <thread>
#include <mutex>
#include <atomic>
#include "common.h"
#include "concurrent_queue.h"

typedef void (*work_func)(void *);

struct work_item {
	work_func func;
	void *arg;
};

class WorkerPool {
  private:
	std::vector<std::thread *> workers;
	bool running = true;
	int limit;
	int n_threads;
	std::atomic_int32_t n_working;
	moodycamel::ConcurrentQueue<work_item *> *queue;
	void work(int thread_id);

  public:
	WorkerPool(int n_threads);
	~WorkerPool();
	void submit(work_func func, void *arg);
	void set_limit(int limit);
	void wait_until_done();
};

#endif