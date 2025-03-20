#ifndef __ALIGNMENT_H__
#define __ALIGNMENT_H__
#include "common.h"

#define bam_startpos(b) ((b)->core.pos)

class Alignment {
  private:
	bool strand;
	int coord;
	std::string ref;

  public:
	Alignment(sam_hdr_t *header, bam1_t *record);
	std::string &get_ref();
	bool operator==(const Alignment &other) const;
	int compare(const Alignment &other) const;
	int hash_code() const;
};

struct hash_alignment {
	std::size_t operator()(const Alignment *a) const {
		return a->hash_code();
	}
};

struct eq_alignment {
	bool operator()(const Alignment *a, const Alignment *b) const {
		return *a == *b;
	}
};

struct hash_compare_alignment {
	std::size_t hash(const Alignment *a) const {
		return a->hash_code();
	}

	bool equal(const Alignment *a, const Alignment *b) const {
		return *a == *b;
	}
};

#endif