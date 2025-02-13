#ifndef __WORKER_POOL_H__
#define __WORKER_POOL_H__

#include <thread>
#include <mutex>
#include "common.h"
#include "work_group.h"
#include "work_basic.h"
#include "parallel_hashmap/phmap.h"

class WorkerPool {
  private:
	std::vector<std::thread *> workers;
	phmap::flat_hash_set<WorkGroup *> groups;
	bool running = true;
	int limit;
#ifndef NDEBUG
	std::atomic_uint32_t n_runing = 0;
	std::thread *watcher;
	void watch();
#endif
	void work(int thread_id);

  public:
	WorkerPool(int n_threads);
	~WorkerPool();
	int n_threads;
	void add_group(WorkGroup *group);
	void remove_group(WorkGroup *group);
	void set_limit(int limit);
};

#endif