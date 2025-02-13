#include "include/worker_pool.h"

WorkerPool::WorkerPool(int n_threads) : n_threads(n_threads) { // limit should set from low to high
	for (int i = 0; i < n_threads; i++) {
		workers.push_back(new std::thread(&WorkerPool::work, this));
	}
}

WorkerPool::~WorkerPool() {
	running = false;
	for (auto worker : workers) {
		worker->join();
		delete worker;
	}
}

void WorkerPool::work() {
	work_item *item;
	bool got_work = false;
	while (running) {
		for (auto &group : groups) {
			if (group->get_work(item)) {
				got_work = true;
				item->func(item->arg);
				group->n_work--;
				group->n_running--;
			}
		}
		if (!got_work) {
			std::this_thread::sleep_for(std::chrono::microseconds(1));
		}
	}
}

void WorkerPool::add_group(WorkGroup *group) {
	groups.insert(group);
}

void WorkerPool::remove_group(WorkGroup *group) {
	groups.erase(group);
}