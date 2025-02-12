#include "include/parallel_fenwick_bktree.h"

void ParallelFenwickBKTree::init(UmiFreqMap *umi_freq, int umi_length, int max_edits) {
	initialized = true;
	this->umi_length = umi_length;
	freqs = new std::map<int, int>();
	umi_freq->for_each([this](std::pair<BitSet *, int> entry) {
		freqs->insert({entry.second, 0});
	});
	int idx = 0;
	for (auto it = freqs->begin(); it != freqs->end(); it++) {
		it->second = idx++;
	}
	fenwick = new std::vector<Node *>(freqs->size() + 1, nullptr);
	umi_freq->for_each([this](std::pair<BitSet *, int> entry) {
		insert(entry.first, entry.second);
	});
}

ParallelFenwickBKTree::~ParallelFenwickBKTree() {
	delete freqs;
	for (Node *node : *fenwick) {
		if (node) {
			delete node;
		}
	}
	delete fenwick;
}

UmiSet *ParallelFenwickBKTree::near(BitSet *umi, int k, int max_freq) const {
	if (!initialized) {
		std::cerr << "Fenwick tree not initialized" << std::endl;
		assert(0);
	}
	UmiSet *res = new UmiSet();
	res->insert(umi);

	// get the largest of the the frequencies that are less than or equal to max_freq
	auto floor_entry = freqs->lower_bound(max_freq);
	if (floor_entry->first != max_freq) {
		if (floor_entry == freqs->begin()) {
			return res;
		} else {
			floor_entry--;
		}
	}

	int freq_idx = floor_entry->second + 1;

	for (; freq_idx > 0; freq_idx -= freq_idx & -freq_idx) {
		recursive_near(umi, (*fenwick)[freq_idx], k, res);
	}

	return res;
}

void ParallelFenwickBKTree::recursive_near(BitSet *umi, Node *curr, int k, UmiSet *res) const {
	int dist = umi_dist(umi, curr->get_umi());

	if (dist <= k) {
		res->insert(curr->get_umi());
	}

	if (curr->hase_nodes()) {
		int lo = std::max(0, dist - k);
		int hi = std::min(dist + k, umi_length);
		for (int i = lo; i <= hi; i++) {
			if (curr->has_node(i)) {
				recursive_near(umi, curr->get(i), k, res);
			}
		}
	}
}

void ParallelFenwickBKTree::insert(BitSet *umi, int freq) {
	int freq_idx = (*freqs)[freq] + 1;
	int freqs_size = freqs->size();
	for (; freq_idx <= freqs_size; freq_idx += freq_idx & -freq_idx) {
		if (!(*fenwick)[freq_idx]) {
			(*fenwick)[freq_idx] = new Node(umi);
		} else {
			Node *curr = (*fenwick)[freq_idx];
			int dist = umi_dist(umi, curr->get_umi());

			do {
				dist = umi_dist(umi, curr->get_umi());
			} while (curr = curr->init_node(dist, umi, umi_length));
		}
	}
}

ParallelFenwickBKTree::Node::~Node() {
	delete umi;
	if (c) {
		for (Node *node : *c) {
			if (node) {
				delete node;
			}
		}
		delete c;
	}
}

ParallelFenwickBKTree::Node *ParallelFenwickBKTree::Node::init_node(int k, BitSet *umi, int umi_length) {
	if (!c) {
		c = new std::vector<Node *>(umi_length + 1, nullptr);
	}
	if (!(*c)[k]) {
		(*c)[k] = new Node(umi);
		return nullptr;
	} else {
		return (*c)[k];
	}
}

BitSet *ParallelFenwickBKTree::Node::get_umi() {
	return umi;
}

ParallelFenwickBKTree::Node *ParallelFenwickBKTree::Node::get(int k) {
	return (*c)[k];
}

bool ParallelFenwickBKTree::Node::has_node(int k) {
	return (*c)[k] != nullptr;
}

bool ParallelFenwickBKTree::Node::hase_nodes() {
	return c != nullptr;
}