#include "include/common.h"

int ENCODING_MAP(char c) {
	switch (c) {
		case 'A':
			return 0b000;
		case 'T':
			return 0b101;
		case 'C':
			return 0b110;
		case 'G':
			return 0b011;
		case UNDETERMINED_CHAR:
			return UNDETERMINED;
	}
	std::cerr << "Unknown base: " << c << std::endl;
	assert(0);
}

int ENCODING_IDX(int i) {
	switch (i) {
		case 0b000:
			return 0;
		case 0b101:
			return 1;
		case 0b110:
			return 2;
		case 0b011:
			return 3;
		case UNDETERMINED:
			return 4;
	}
	std::cerr << "Unknown encoding: " << i << std::endl;
	assert(0);
}

int bam_cliplen(const bam1_t *b, bool strand) {
	int clip = 0;
	uint32_t *cigar = bam_get_cigar(b);
	int size = b->core.n_cigar;
	if (strand) {
		for (int i = size - 1; i >= 0; i--) {
			int op = bam_cigar_op(cigar[i]);
			if (op == BAM_CSOFT_CLIP || op == BAM_CHARD_CLIP) {
				clip += bam_cigar_oplen(cigar[i]);
			} else {
				break;
			}
		}
	} else {
		for (int i = 0; i < size; i++) {
			int op = bam_cigar_op(cigar[i]);
			if (op == BAM_CSOFT_CLIP || op == BAM_CHARD_CLIP) {
				clip += bam_cigar_oplen(cigar[i]);
			} else {
				break;
			}
		}
	}
	return clip;
}