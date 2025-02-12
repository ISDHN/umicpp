#ifndef __PARALLEL_FENWICK_BKTREE_H__
#define __PARALLEL_FENWICK_BKTREE_H__

#include "common.h"
#include "bitset.h"
#include "map_alias.h"
#include "parallel_data.h"
#include <map>

class ParallelFenwickBKTree : public ParallelData {
  private:
	class Node;
	int umi_length;
	bool initialized = false;
	std::map<int, int> *freqs;
	std::vector<Node *> *fenwick;
	void insert(BitSet *umi, int freq);

  public:
	~ParallelFenwickBKTree();
	void init(UmiFreqMap *umi_freq, int umi_length, int max_edits);
	UmiSet *near(BitSet *umi, int k, int max_freq) const;
	void recursive_near(BitSet *umi, Node *curr, int k, UmiSet *res) const;
};

class ParallelFenwickBKTree::Node {
  private:
	BitSet *umi;
	std::vector<Node *> *c = nullptr;

  public:
	Node(BitSet *umi) : umi(umi) {}
	~Node();
	Node *init_node(int k, BitSet *umi, int umi_length);
	BitSet *get_umi();
	Node *get(int k);
	bool has_node(int k);
	bool hase_nodes();
};

#endif