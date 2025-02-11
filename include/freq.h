#ifndef __FREQ_H__
#define __FREQ_H__
#include "common.h"
#include "sam_read.h"
#include "bitset"

class ReadFreq {
  public:
	SAMRead *read;
	int freq;
	ReadFreq(SAMRead *read, int freq);
	~ReadFreq();
};

class UmiFreq {
  public:
	BitSet *umi;
	ReadFreq *read_freq;
	UmiFreq(BitSet *umi, ReadFreq *read_freq);
	~UmiFreq();
};

#endif