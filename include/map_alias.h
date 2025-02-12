#ifndef __MAP_ALIAS_H__
#define __MAP_ALIAS_H__

#include "parallel_hashmap/phmap.h"
#include "bitset.h"
#include "freq.h"
#include "alignment.h"

using UmiMap = phmap::parallel_flat_hash_map<BitSet *, ReadFreq *, hash_bitset, phmap::priv::hash_default_eq<BitSet *>, phmap::priv::Allocator<phmap::priv::Pair<const BitSet *, ReadFreq *>>, 5, std::shared_mutex>;

using AlignMap = phmap::parallel_flat_hash_map<Alignment *, UmiMap *, hash_alignment, phmap::priv::hash_default_eq<Alignment *>, phmap::priv::Allocator<phmap::priv::Pair<const Alignment *, UmiMap *>>, 8, std::shared_mutex>;

using UmiFreqMap = phmap::parallel_flat_hash_map<BitSet *, int, hash_bitset>;

using UmiSet = phmap::flat_hash_set<BitSet *, hash_bitset>;

using UmiAdj = phmap::parallel_flat_hash_map<BitSet *, UmiSet *, hash_bitset>;

#endif