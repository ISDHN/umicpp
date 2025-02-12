#ifndef __PARALLEL_ALGO_H__
#define __PARALLEL_ALGO_H__

#include "sam_read.h"
#include "common.h"
#include "map_alias.h"
#include "worker_pool.h"
#include "data.h"

std::vector<SAMRead *> *parallel_directional(UmiMap *reads, ParallelData *data, int umi_length, int k, double percentage);

#endif