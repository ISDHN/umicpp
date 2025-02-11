#ifndef __MERGE_H__
#define __MERGE_H__

#include "sam_read.h"

auto avg_qual_merge = [](SAMRead *a, SAMRead *b) -> SAMRead * {
	if (a->get_avg_qual() >= b->get_avg_qual()) {
		delete b;
		return a;
	} else {
		delete a;
		return b;
	}
};

#endif