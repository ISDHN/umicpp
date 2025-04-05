#include "include/worker_pool.h"

WorkerPool::WorkerPool(int n_threads) : n_working(0), n_threads(n_threads), queue() { // limit should set from low to high
	for (int i = 0; i < n_threads; i++) {
		workers.push_back(std::thread(&WorkerPool::work, this, i));
	}
}

WorkerPool::~WorkerPool() {
	running = false;
	for (auto &worker : workers) {
		worker.join();
	}
}

void WorkerPool::submit(work_func func, void *arg) {
	n_working++;
	queue.enqueue({func, arg});
}

void WorkerPool::work(int thread_id) {
	while (running) {
		work_item item;
		if (queue.try_dequeue(item)) {
			item.func(item.arg);
			n_working--;
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
}

void WorkerPool::wait_until_done() {
	while (n_working > 0) {
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}