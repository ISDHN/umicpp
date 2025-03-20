#ifndef __MAP_ALIAS_H__
#define __MAP_ALIAS_H__

#include "parallel_hashmap/phmap.h"
#include "bitset.h"
#include "oneapi/tbb/concurrent_hash_map.h"
#include "freq.h"
#include "alignment.h"

using UmiMap = oneapi::tbb::concurrent_hash_map<BitSet *, ReadFreq *, hash_compare_bitset>;

using AlignMap = oneapi::tbb::concurrent_hash_map<Alignment *, UmiMap *, hash_compare_alignment>;

using UmiFreqMap = phmap::parallel_flat_hash_map<BitSet *, int, hash_bitset>;

using UmiSet = phmap::flat_hash_set<BitSet *, hash_bitset>;

using UmiAdj = phmap::parallel_flat_hash_map<BitSet *, UmiSet *, hash_bitset>;

#endif