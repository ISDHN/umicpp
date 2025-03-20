#ifndef __BITSET_H__
#define __BITSET_H__

#include "common.h"
#include <vector>

class BitSet {
  private:
	std::vector<uint64_t> bits;
	std::vector<uint64_t> n_bits;
	bool recalc_hash;
	uint64_t hash;

  public:
	BitSet(int length);
	static BitSet *fromUMI(std::string umi);
	BitSet(const BitSet &other);
	bool get(int idx);
	void set(int idx, bool bit);
	void set_n_biit(int idx, bool bit);
	int bit_count_xor(const BitSet &other);
	bool operator==(const BitSet &other) const;
	int compare(const BitSet &other);
	int hash_code();
	std::string to_string();
};

BitSet *char_set(BitSet *a, int idx, int b);
BitSet *char_set_nbit(BitSet *a, int idx);

struct hash_bitset {
	size_t operator()(const BitSet *bs) const {
		return ((BitSet *)bs)->hash_code();
	}
};

struct eq_bitset {
	bool operator()(const BitSet *a, const BitSet *b) const {
		return *a == *b;
	}
};

struct hash_compare_bitset {
	std::size_t hash(const BitSet *bs) const {
		return ((BitSet *)bs)->hash_code();
	}

	bool equal(const BitSet *a, const BitSet *b) const {
		return *a == *b;
	}
};

int umi_dist(BitSet *a, BitSet *b);

#endif