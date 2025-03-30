#include "include/parallel_algo.h"
#include "include/freq.h"

void visit_remove(BitSet *u, UmiAdj *adj, UmiSet *visited) {
	if (visited->contains(u)) {
		return;
	}

	UmiAdj::accessor c;
	adj->find(c, u);
	visited->insert(u);

	for (auto v : *(c->second)) {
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

	for (auto entry = reads->begin(); entry != reads->end(); entry++) {
		(*freq)[idx++] = new UmiFreq(entry->first, entry->second);
		m->insert({entry->first, entry->second->freq});
	}
	delete reads;

	std::sort(freq->begin(), freq->end(), [](UmiFreq *a, UmiFreq *b) {
		return a->read_freq->freq > b->read_freq->freq;
	});
	data->init(m, umi_length, k);
	delete m;

	UmiAdj *adj = new UmiAdj();

	for (int i = 0; i < size; i++) {
		auto res = data->near((*freq)[i]->umi, k, (int)(percentage * ((*freq)[i]->read_freq->freq + 1)));
		adj->insert({(*freq)[i]->umi, res});
	}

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

	delete visited;
	for (auto u : *unselected) {
		delete u;
	}
	delete unselected;

	for (auto umi : *adj) {
		delete umi.second;
	}
	delete adj;

	for (auto f : *freq) {
		delete f;
	}
	delete freq;

	return res;
}