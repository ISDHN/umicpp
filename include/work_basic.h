#ifndef __WORK_BASIC_H__
#define __WORK_BASIC_H__

typedef void (*work_func)(void *);

struct work_item {
	work_func func;
	void *arg;
};

class WorkGroup;
class WorkerPool;

#endif