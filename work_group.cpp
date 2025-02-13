#include "include/work_group.h"

WorkGroup::WorkGroup(WorkerPool *pool, int size) : pool(pool), n_work(0), n_running(0) {
	if (size < 0) {
		size = pool->n_threads;
	}
	this->size = size;
	queue = new moodycamel::ConcurrentQueue<work_item *>();
	pool->add_group(this);
}

WorkGroup::~WorkGroup() {
	pool->remove_group(this);
	delete queue;
}

void WorkGroup::wait_until_done() {
	while (n_work > 0) {
		std::this_thread::sleep_for(std::chrono::microseconds(1));
	}
}

void WorkGroup::submit(work_func func, void *arg) {
	n_work++;
	queue->enqueue(new work_item{func, arg});
}

bool WorkGroup::get_work(work_item *&res) {
	if (n_work == 0) {
		return false;
	}
	if (n_running++ < size) {
		if (queue->try_dequeue(res)) {
			return true;
		}
	}
	n_running--;
	return false;
}
