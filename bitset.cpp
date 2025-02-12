#include "include/bitset.h"

BitSet::BitSet(int length) {
	bits = std::vector<uint64_t>(length / CHUNK_SIZE + !!(length % CHUNK_SIZE), 0);
	n_bits = std::vector<uint64_t>(0);
	recalc_hash = true;
	hash = 0;
}

BitSet::BitSet(const BitSet &other) {
	bits = other.bits;
	recalc_hash = other.recalc_hash;
	if (recalc_hash) {
		hash = other.hash;
	} else {
		hash = 0;
	}
}

BitSet *BitSet::fromUMI(std::string umi) {
	BitSet *bitset = new BitSet(umi.length() * ENCODING_LENGTH);
	for (int i = 0; i < umi.length(); i++) {
		char_set(bitset, i, ENCODING_MAP(umi[i]));
		if (umi[i] == UNDETERMINED_CHAR) {
			char_set_nbit(bitset, i);
		}
	}
	return bitset;
}

bool BitSet::get(int idx) {
	return bits[idx / CHUNK_SIZE] & (1ULL << (idx % CHUNK_SIZE));
}

void BitSet::set(int idx, bool bit) {
	recalc_hash = true;
	int i = idx / CHUNK_SIZE;
	int j = idx % CHUNK_SIZE;
	bits[i] = bit ? (bits[i] | (1L << j)) : (bits[i] & ~(1L << j));
}

void BitSet::set_n_biit(int idx, bool bit) {
	if (n_bits.empty()) {
		n_bits = std::vector<uint64_t>(bits.size(), 0);
	}

	int i = idx / CHUNK_SIZE;
	int j = idx % CHUNK_SIZE;
	n_bits[i] = bit ? (n_bits[i] | (1L << j)) : (n_bits[i] & ~(1L << j));
}

int BitSet::bit_count_xor(const BitSet &other) {
	int count = 0;
	for (int i = 0; i < bits.size(); i++) {
		int64_t __xor = (n_bits.empty() ? 0L : n_bits[i]) ^ (other.n_bits.empty() ? 0L : other.n_bits[i]);
		count += __builtin_popcountll(__xor | (bits[i] ^ other.bits[i])) - __builtin_popcountll(__xor) / ENCODING_LENGTH;
	}
	return count;
}

bool BitSet::operator==(const BitSet &other) const {
	if (bits.size() != other.bits.size()) {
		return false;
	}
	for (int i = 0; i < bits.size(); i++) {
		if (bits[i] != other.bits[i]) {
			return false;
		}
	}
	return true;
}

int BitSet::compare(const BitSet &other) {
	if (bits.size() != other.bits.size()) {
		return bits.size() - other.bits.size();
	}
	for (int i = 0; i < bits.size(); i++) {
		if (bits[i] != other.bits[i]) {
			return bits[i] - other.bits[i];
		}
	}
	return 0;
}

int BitSet::hash_code() {
	if (recalc_hash) {
		long h = 1234L;
		for (int i = bits.size(); --i >= 0;)
			h ^= bits[i] * (i + 1L);

		hash = (int)((h >> 32) ^ h);
		recalc_hash = false;
	}
	return hash;
}

std::string BitSet::to_string() {
	std::string str = "";
	for (int i = 0; i < bits.size(); i++) {
		for (int j = 0; j < CHUNK_SIZE; j++) {
			str += (bits[i] & (1ULL << j)) ? "1" : "0";
		}
	}
	return str;
}

BitSet *char_set(BitSet *a, int idx, int b) {
	for (int i = 0; i < ENCODING_LENGTH; i++) {
		a->set(idx * ENCODING_LENGTH + i, !!(b & (1 << i)));
	}
	return a;
}

BitSet *char_set_nbit(BitSet *a, int idx) {
	for (int i = 0; i < ENCODING_LENGTH; i++) {
		a->set_n_biit(idx * ENCODING_LENGTH + i, true);
	}
	return a;
}

int umi_dist(BitSet *a, BitSet *b) {
	return a->bit_count_xor(*b) / ENCODING_DIST;
}