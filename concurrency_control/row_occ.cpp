#include "txn.h"
#include "row.h"
#include "row_occ.h"
#include "mem_alloc.h"

void 
Row_occ::init(row_t * row) {
	_row = row;
	// OLD: 
    // int part_id = row->get_part_id();
	// _latch = (pthread_mutex_t *) 
	// 	mem_allocator.alloc(sizeof(pthread_mutex_t), part_id);
	// pthread_mutex_init( _latch, NULL );
	_latch = new FiberMutex();
	wts = 0;
	blatch = false;
}

RC
Row_occ::access(txn_man * txn, TsType type) {
	RC rc = RCOK;
	_latch->lock();
	if (type == R_REQ) {
		if (txn->start_ts < wts)
			rc = Abort;
		else { 
			txn->cur_row->copy(_row);
			rc = RCOK;
		}
	} else 
		assert(false);
	_latch->unlock();;
	return rc;
}

void
Row_occ::latch() {
	_latch->lock();;
}

bool
Row_occ::validate(uint64_t ts) {
	if (ts < wts) return false;
	else return true;
}

void
Row_occ::write(row_t * data, uint64_t ts) {
	_row->copy(data);
	if (PER_ROW_VALID) {
		assert(ts > wts);
		wts = ts;
	}
}

void
Row_occ::release() {
	_latch->unlock();;
}
