#ifndef __PARALLEL_DATA_H__
#define __PARALLEL_DATA_H__

#include "bitset.h"
#include "map_alias.h"

class ParallelData {

  public:
	virtual void init(UmiFreqMap *umi_freq, int umi_length, int max_edits) = 0;
	virtual ~ParallelData() {};
	virtual UmiSet *near(BitSet *umi, int k, int max_freq) const = 0;
};

#endif