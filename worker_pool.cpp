#include "include/worker_pool.h"

WorkerPool::WorkerPool(int n_threads) : n_working(0), n_threads(n_threads), limit(0) { // limit should set from low to high
	queue = new moodycamel::ConcurrentQueue<work_item *>();
	for (int i = 0; i < n_threads; i++) {
		workers.push_back(new std::thread(&WorkerPool::work, this, i));
	}
}

WorkerPool::~WorkerPool() {
	running = false;
	for (auto worker : workers) {
		worker->join();
		delete worker;
	}
	delete queue;
}

void WorkerPool::submit(work_func func, void *arg) {
	work_item *item = new work_item{func, arg};
	assert(~(uintptr_t)queue);
	n_working++;
	queue->enqueue(item);
}

void WorkerPool::set_limit(int limit) {
	if (n_working > 0) {
		std::cerr << "Cannot set limit while workers are working" << std::endl;
		return;
	}
	if (limit < 0) {
		limit = n_threads;
	}

	this->limit = limit;
}

void WorkerPool::work(int thread_id) {
	work_item *item;
	while (running) {
		if (thread_id >= limit) {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}
		assert(~(uintptr_t)queue);
		if (queue->try_dequeue(item)) {
			item->func(item->arg);
			delete item;
			n_working--;
		} else {
			n_working--;
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
}

void WorkerPool::wait_until_done() {
	while (n_working > 0) {
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}