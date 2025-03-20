#ifndef __MAP_ALIAS_H__
#define __MAP_ALIAS_H__

#include "bitset.h"
#include "oneapi/tbb/concurrent_hash_map.h"
#include "oneapi/tbb/concurrent_unordered_set.h"
#include "freq.h"
#include "alignment.h"

using UmiMap = oneapi::tbb::concurrent_hash_map<BitSet *, ReadFreq *, hash_compare_bitset>;

using AlignMap = oneapi::tbb::concurrent_hash_map<Alignment *, UmiMap *, hash_compare_alignment>;

using UmiFreqMap = oneapi::tbb::concurrent_hash_map<BitSet *, int, hash_compare_bitset>;

using UmiSet = oneapi::tbb::concurrent_unordered_set<BitSet *, hash_bitset, eq_bitset>;

using UmiAdj = oneapi::tbb::concurrent_hash_map<BitSet *, UmiSet *, hash_compare_bitset>;

#endif