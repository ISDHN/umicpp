#include "include/output.h"

OutputWorker::OutputWorker(samFile *output_file, sam_hdr_t *header) : output_file(output_file), header(header), _mutex() {
	hts_set_opt(output_file, HTS_OPT_BLOCK_SIZE, BAM_BLOCK_SIZE);
	p.pool = hts_tpool_init(2);
	p.qsize = 8;
	hts_set_opt(output_file, HTS_OPT_THREAD_POOL, &p);
	int res = sam_hdr_write(output_file, header);
	assert(res != -1);
}

void OutputWorker::close() {
	sam_close(output_file);
	hts_tpool_destroy(p.pool);
}

void OutputWorker::submit(std::vector<SAMRead *> *records) {
	for (auto record : *records) {
		_mutex.lock();
		int res = sam_write1(output_file, header, record->to_sam_record());
		_mutex.unlock();
		delete record;
		assert(res >= 0);
	}
}

void OutputWorker::submit(SAMRead *record) {
	_mutex.lock();
	int res = sam_write1(output_file, header, record->to_sam_record());
	_mutex.unlock();
	delete record;
	assert(res >= 0);
}