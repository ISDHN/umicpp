#include "include/worker_pool.h"

WorkerPool::WorkerPool(int n_threads) : n_threads(n_threads), limit(0) {
	for (int i = 0; i < n_threads; i++) {
		workers.push_back(new std::thread(&WorkerPool::work, this, i));
	}
#ifndef NDEBUG
	watcher = new std::thread(&WorkerPool::watch, this);
#endif
}

WorkerPool::~WorkerPool() {
	running = false;
	for (auto worker : workers) {
		worker->join();
		delete worker;
	}
#ifndef NDEBUG
	watcher->join();
	delete watcher;
#endif
}

#ifndef NDEBUG
void WorkerPool::watch() {
	while (running) {
		std::this_thread::sleep_for(std::chrono::seconds(1));
		std::cerr << "\r\033[kRunning: " << n_runing << ", group count: " << groups.size();
	}
}
#endif

void WorkerPool::work(int thread_id) {
	work_item *item;
	while (running) {
		if (thread_id >= limit) {
			std::this_thread::sleep_for(std::chrono::microseconds(1));
			continue;
		}
		bool got_work = false;
		for (auto &group : groups) {
			if (group->get_work(item)) {
				got_work = true;
#ifndef NDEBUG
				n_runing++;
#endif
				item->func(item->arg);
				group->n_work--;
				group->n_running--;
#ifndef NDEBUG
				n_runing--;
#endif
				delete item;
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

void WorkerPool::set_limit(int limit) {
	if (limit < 0) {
		limit = n_threads;
	}
	this->limit = limit;
}