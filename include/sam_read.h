#ifndef __SAM_READ_H__
#define __SAM_READ_H__

#include "common.h"
#include "bitset.h"
#include <regex>

class SAMRead {
  private:
	bam1_t *record;
	int avg_qual;

  public:
	SAMRead(bam1_t *record);
	~SAMRead();
	BitSet *get_umi(int max_length);
	std::string get_umi_str();
	int get_umi_length();
	int get_avg_qual();
	int get_map_qual();
	bam1_t *to_sam_record();
	// bool operator==(const SAMRead &other);
};

#endif