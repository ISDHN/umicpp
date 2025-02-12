#include "include/sam_read.h"

std::regex *SAMRead::default_umi_pattern = nullptr;

SAMRead::SAMRead(bam1_t *record) {
	if (!default_umi_pattern) {
		std::cerr << "No UMI pattern set" << std::endl;
		exit(1);
	}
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

void SAMRead::set_default_umi_pattern(std::string sep) {
	if (default_umi_pattern) {
		delete default_umi_pattern;
	}
	default_umi_pattern = new std::regex("^(.*)" + sep + "([ATCGN]+)(.*?)$", std::regex_constants::icase);
}

BitSet *SAMRead::get_umi(int max_length) {
	std::string qname(bam_get_qname(record));
	std::smatch match;
	if (std::regex_search(qname, match, *default_umi_pattern)) {
		std::string umi = match[2];
		if (max_length > 0 && umi.length() > max_length) {
			umi = umi.substr(0, max_length);
		}
		return BitSet::fromUMI(umi);
	}
	std::cerr << "No UMI found" << std::endl;
	assert(0);
	return NULL;
}

int SAMRead::get_umi_length() {
	std::string qname(bam_get_qname(record));
	std::smatch match;
	if (std::regex_search(qname, match, *default_umi_pattern)) {
		return match[2].length();
	}
	std::cerr << "No UMI found" << std::endl;
	assert(0);
	return -1;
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
