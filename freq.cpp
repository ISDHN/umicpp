#include "include/freq.h"

ReadFreq::ReadFreq(SAMRead *read, int freq) {
	this->read = read;
	this->freq = freq;
}

ReadFreq::~ReadFreq() {
	delete read;
}

UmiFreq::UmiFreq(BitSet *umi, ReadFreq *read_freq) {
	this->umi = umi;
	this->read_freq = read_freq;
}

UmiFreq::~UmiFreq() {
	delete umi;
	delete read_freq;
}