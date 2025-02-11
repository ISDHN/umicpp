#ifndef __SAM_READ_H__
#define __SAM_READ_H__

#include "common.h"
#include "bitset.h"
#include <regex>

class SAMRead {
  private:
	static std::regex *default_umi_pattern;
	bam1_t *record;
	int avg_qual;

  public:
	SAMRead(bam1_t *record);
	~SAMRead();
	static void set_default_umi_pattern(std::string sep);
	BitSet *get_umi(int max_length);
	int get_umi_length();
	int get_avg_qual();
	int get_map_qual();
	bam1_t *to_sam_record();
	// bool operator==(const SAMRead &other);
};

#endif