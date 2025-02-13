#ifndef __WORK_GROUP_H__
#define __WORK_GROUP_H__

#include "worker_pool.h"
#include "work_basic.h"
#include "concurrent_queue.h"
#include <atomic>

class WorkGroup {

	friend class WorkerPool;

  private:
	WorkerPool *pool;
	moodycamel::ConcurrentQueue<work_item *> *queue;
	std::atomic_int32_t n_work;
	std::atomic_int32_t n_running;
	int size;
	bool get_work(work_item *&res);

  public:
	WorkGroup(WorkerPool *pool, int size);
	~WorkGroup();
	void submit(work_func func, void *arg);
	void wait_until_done();
};

#endif