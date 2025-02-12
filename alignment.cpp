#include "include/alignment.h"

Alignment::Alignment(sam_hdr_t *header, bam1_t *record) {
	strand = bam_is_rev(record);
	int clip_len = bam_cliplen(record, strand);
	// not sure; convert 0-based to 1-based
	coord = strand ? bam_endpos(record) + 1 + clip_len : bam_startpos(record) + 1 - clip_len;
	const char *rname = sam_hdr_tid2name(header, record->core.tid);
	ref = std::string(rname ? rname : "*");
}

std::string &Alignment::get_ref() {
	return ref;
}

bool Alignment::operator==(const Alignment &other) const {
	return strand == other.strand && coord == other.coord && ref == other.ref;
}

int Alignment::compare(const Alignment &other) const {
	if (strand != other.strand) {
		return strand ? 1 : -1;
	}
	if (coord != other.coord) {
		return coord - other.coord;
	}

	return ref.compare(other.ref);
}

int Alignment::hash_code() const {
	int hash = strand ? 1231 : 1237;
	hash = 31 * hash + coord;
	hash = 31 * hash + std::hash<std::string>{}(ref);
	return hash;
}