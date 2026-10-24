#include "AppMedia.h"
#include "MediaManager.h"
#include "smf_stream_api.h"
#include "smf_debug_ext.h"

using namespace smf;
using namespace smf::mmgr;

//
//bool AppMedia::ids_add(uint8_t id) {
//	unique_lock<mutex> lck(_svc->_mtx);
//	for (int i = 0; i < 8;i++) {
//	//for (auto& idx : _ids) {
//		if (!_ids[i]) {
//			_ids[i] = id;
//			//_idsBak[i] = id;
//			_idc++;
//			return true;
//		}
//	}
//	return false;
//}
//bool AppMedia::ids_remove(uint8_t id) { 
//	unique_lock<mutex> lck(_svc->_mtx);
//	for (auto& idx : _ids) {
//		if (idx == id) {
//			idx = 0;
//			return true;
//		}
//	}
//	return true;
//}
void AppMedia::ids_copy(uint8_t* ids) {
	unique_lock<mutex> lck(_svc->_mtx);
	memcpy(ids, _ids, sizeof(_ids));
}
bool AppMedia::ids_clear() { 
	unique_lock<mutex> lck(_svc->_mtx);
	memset(_ids, 0, sizeof(_ids));
	memset(_idsBak, 0, sizeof(_idsBak));
	memset(_idsNO, 0, sizeof(_idsNO));
	_id = 0;
	_idc = 0;
	_eos = 0;
	_error.err64 = 0;
	_startResponseIndex = 0;
	_stopResponseIndex = 0;
	return true; 
}
bool AppMedia::ids_start_0(uint8_t id, const char* param) { 
	dbgMmgrPXL("[%02x]%s", id, param);
	for (int i = 0; i < eIDMax; i++) {
		if (!_ids[i]) {
			returnIfErrC(false, !smf_stream_start_string_wait(id, param, _timeout_start));
			_idsNO[i] = smf_stream_get_seqno(id);
			_ids[i] = id;
			_idsBak[i] = id;
			_idc++;
			return true;
		}
	}
	dbgErrPXL("[%02x]%s", id, param);
	return false;
}
bool AppMedia::ids_start(uint8_t begin, uint8_t end, const char* param, bool ismain) {
	returnIfErrC(false, !begin);
	if (!end)end = begin;
	unique_lock<mutex> lck(_svc->_mtx);
	uint8_t stream = smf_stream_get_free(begin, end);
	returnIfErrC(false, !smf_stream_check(stream));
	if (ismain)_id = stream;
	return ids_start_0(stream, param);
}
bool AppMedia::ids_start(uint8_t stream, const char* param, bool ismain) {
	return ids_start(stream, stream, param, ismain);
}

bool AppMedia::ids_stop(uint8_t id) { 
	dbgMmgrPXL("[%02x]", id);
	unique_lock<mutex> lck(_svc->_mtx);
	for (auto& idx : _ids) {
		if (idx == id) {
			idx = 0;
			return smf_stream_stop(id);
		}
	}
	dbgErrPXL("[%02x]", id);
	return false;
}
bool AppMedia::ids_stop(uint8_t* ids, uint8_t c) {
	for (int i = 0; i < c; i++) {
		if (ids[i]) {
			ids_stop(ids[i]);
		}
	}
	return true;
}
bool AppMedia::ids_stop() {
	uint8_t ids[eIDMax];
	{
		unique_lock<mutex> lck(_svc->_mtx);
		memcpy(ids, _ids, sizeof(_ids));
		memset(_ids, 0, sizeof(_ids));
	}
	for (auto& idx : ids) {
		if (idx) {
			smf_stream_stop(idx);
		}
	}
	return true;
}
bool AppMedia::ids_has(const uint8_t* ids, uint8_t id, uint8_t seqno) const {
	for (auto i = 0; i < eIDMax; i++) {
		if (ids[i] == id) {
			if (seqno == 0xff) {
				return true;
			}
			else if (seqno == _idsNO[i]) {
				return true;
			}
			else {
				dbgWarnPXL("%s:%u,%u<>%u", _type, id, seqno, _idsNO[i]);
				return false;
			}
		}
	}
	return false;
}

