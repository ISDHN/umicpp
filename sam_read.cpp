#include "include/sam_read.h"

SAMRead::SAMRead(bam1_t *record) {
	this->record = record;
	double avg = 0;
	uint8_t *qual = bam_get_qual(record);
	int count = record->core.l_qseq;
	for (int i = 0; i < count; i++) {
		avg += qual[i];
	}
	avg_qual = avg / count;
}

SAMRead::~SAMRead() {
	bam_destroy1(record);
}

// default_umi_pattern = new std::regex("^(.*)" + sep + "([ATCGN]+)(.*?)$", std::regex_constants::icase);
std::string SAMRead::get_umi_str() {
	std::string qname(bam_get_qname(record));
	int start = qname.find('_') + 1;
	return qname.substr(start);
}

BitSet *SAMRead::get_umi(int max_length) {
	std::string umi = get_umi_str();
	std::cout << "umi: " << umi << std::endl;
	if (max_length > 0 && umi.length() > max_length) {
		umi = umi.substr(0, max_length);
	}
	return BitSet::fromUMI(umi);
}

int SAMRead::get_umi_length() {
	return get_umi_str().length();
}

int SAMRead::get_avg_qual() {
	return avg_qual;
}

int SAMRead::get_map_qual() {
	return record->core.qual;
}

bam1_t *SAMRead::to_sam_record() {
	return record;
}
