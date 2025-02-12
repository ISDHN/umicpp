#include "include/parallel_algo.h"
#include "include/freq.h"
#include <execution>

void visit_remove(BitSet *u, UmiAdj *adj, UmiSet *visited) {
	if (visited->contains(u)) {
		return;
	}

	auto c = adj->at(u);
	visited->insert(u);

	for (auto v : *c) {
		if (*u == *v) {
			continue;
		}
		visit_remove(v, adj, visited);
	}
}

std::vector<SAMRead *> *parallel_directional(UmiMap *reads, ParallelData *data, int umi_length, int k, double percentage) {
	int size = reads->size();
	std::vector<UmiFreq *> *freq = new std::vector<UmiFreq *>(size);
	std::vector<SAMRead *> *res = new std::vector<SAMRead *>();
	UmiFreqMap *m = new UmiFreqMap();
	int idx = 0;

	reads->for_each_m([&idx, freq, m](std::pair<BitSet *, ReadFreq *> entry) {
		(*freq)[idx++] = new UmiFreq(entry.first, entry.second);
		m->insert({entry.first, entry.second->freq});
	});

	std::sort(std::execution::par_unseq, freq->begin(), freq->end(), [](UmiFreq *a, UmiFreq *b) {
		return a->read_freq->freq > b->read_freq->freq;
	});
	data->init(m, umi_length, k);
	delete m;

	std::vector<UmiSet *> *adj_idx = new std::vector<UmiSet *>(size, nullptr);
	UmiAdj *adj = new UmiAdj();

	std::vector<int> *range = new std::vector<int>(size);
	std::iota(range->begin(), range->end(), 0);
	std::for_each(std::execution::par_unseq, range->begin(), range->end(), [adj, adj_idx, freq, data, k, percentage](int i) {
		auto res = data->near((*freq)[i]->umi, k, (int)(percentage * ((*freq)[i]->read_freq->freq + 1)));
		(*adj_idx)[i] = res;
		adj->insert({(*freq)[i]->umi, res});
	});

	UmiSet *visited = new UmiSet();
	std::vector<SAMRead *> *unselected = new std::vector<SAMRead *>();
	for (int i = 0; i < size; i++) {
		if (!visited->contains((*freq)[i]->umi)) {
			visit_remove((*freq)[i]->umi, adj, visited);
			res->push_back((*freq)[i]->read_freq->read);
		} else {
			unselected->push_back((*freq)[i]->read_freq->read);
		}
	}

	for (auto u : *unselected) {
		bam_destroy1(u->to_sam_record());
		delete u;
	}
	delete unselected;
	delete visited;
	delete range;
	delete adj;
	for (auto a : *adj_idx) {
		delete a;
	}
	delete adj_idx;
	delete reads;
	for (auto f : *freq) {
		delete f;
	}
	delete freq;
	return res;
}