#include "AppMedia.h"
#include "MediaManager.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api.h"
#include "smf_debug_ext.h"
#include "stdarg.h"

using namespace smf;
using namespace smf::mmgr;
///

bool AppMedia::Has(uint8_t id, uint8_t seqno) const {
	auto ids = _status >= eStatus::play ? _ids : _idsBak;
	return ids_has(ids, id, seqno);
}

bool AppMedia::PrepareAppend(const char* params) {
	dbgMmgrPXL("%u", _status);
	returnIfErrC(false, _status > eStatus::ready);
	returnIfErrC(false, !prepareAppend(params));
	_status = eStatus::ready;
	return true;
}

bool AppMedia::Prepare(const char* params) {
	dbgMmgrPXL("%p,%u", this, _status);
	returnIfErrC(false, _status > eStatus::ready);
	returnIfErrC(false, !prepare(params));
	_status = eStatus::ready;
	return true;
}

bool AppMedia::Prepare(prepare_t* params) {
	dbgMmgrPXL("%p,%u", this, _status);
	returnIfErrC(false, _status > eStatus::ready);
	returnIfErrC(false, !prepare(params));
	_status = eStatus::ready;
	return true;
}

bool AppMedia::Start() {
	dbgMmgrPXL("%p,%u",this,_status);
	returnIf(true, _status >= eStatus::play);
	returnIfErrC(false, !start());
	_status = eStatus::play;
	return true;
}

bool AppMedia::Stop() {
	dbgMmgrPXL("%u", _status);
	returnIf(true, _status < eStatus::play);
	returnIfErrC(false, !stop());
	_status = eStatus::ready;
	return true;
}

bool AppMedia::Pause() {
	dbgMmgrPXL("%u", _status);
	returnIfErrC(false, _status != eStatus::play);
	returnIfErrC(false, !_id);
	_status = eStatus::pause;
	return smf_stream_pause(_id);
}
bool AppMedia::Resume() {
	dbgMmgrPXL("%u", _status);
	returnIfErrC(false, _status != eStatus::pause);
	returnIfErrC(false, !_id);
	_status = eStatus::play;
	return smf_stream_resume(_id);
}
bool AppMedia::Set(uint32_t setid, const char* param) {
	returnIfErrC(false, !_id);
	return smf_stream_set(_id, setid, (void*)param, strlen(param) + 1);
}
bool AppMedia::Set(uint32_t setid, const void* param, uint32_t size) {
	returnIfErrC(false, !_id);
	return smf_stream_set(_id, setid, (void*)param, size);
}
bool AppMedia::Set32(uint32_t setid, uint32_t param) {
	returnIfErrC(false, !_id);
	return smf_stream_set32(_id, setid, param);
}
bool AppMedia::Get(uint32_t getid, void* buff, uint32_t max) {
	returnIfErrC(false, !_id);
	return smf_stream_get(_id, getid, buff, max, _timeout_get);
}
bool AppMedia::Get(uint32_t getid, smf_cb_data callback, void* priv) {
	returnIfErrC(false, !_id);
	return smf_stream_get_async(_id, getid, callback, priv);
}
bool AppMedia::Get32(uint32_t getid, uint32_t& param) {
	returnIfErrC(false, !_id);
	return smf_stream_get32(_id, getid, &param, _timeout_get);
}
bool AppMedia::Push(smf_frame_t* frame) {
	returnIfErrC(false, !_id);
	return smf_stream_push(_id, frame);
}
bool AppMedia::Pull(smf_frame_t* frame) {
	returnIfErrC(false, !_id);
	return smf_stream_pull(_id, frame);
}
bool AppMedia::Status(eStatus& sts) {
	sts = _status;
	return true;
}
bool AppMedia::Seek(uint32_t timepoint) {
	returnIfErrC(false, !(_flags & ePlayer));
	return smf_stream_seek(_id, timepoint);
}
bool AppMedia::Position(uint32_t&position)const {
	returnIfErrC(false, !(_flags & ePlayer));
	returnIfErrC(false, !_meta);
	returnIfErrC(false, !_meta->timepoint);
	position = _meta->timepoint->current;
	return true;
}
bool AppMedia::Progress(const smf_progress_t*&progress)const {
	returnIfErrC(false, !(_flags & ePlayer));
	returnIfErrC(false, !_meta);
	returnIfErrC(false, !_meta->timepoint);
	progress = _meta->timepoint;
	return true;
}
bool AppMedia::Meta(const smf_meta_info_t*&meta)const {
	returnIfErrC(false, !(_flags & ePlayer));
	returnIfErrC(false, !_meta);
	meta = _meta;
	return true;
}
bool AppMedia::Volume(uint32_t volume, int idx) {
	returnIfErrC(false, !(_flags & eAudio));
	if (!idx)_volume = volume;
	return smf_stream_set_volume(_ids[idx], volume);
}
bool AppMedia::VolumeReduce(bool reduce, int idx) {
	returnIfErrC(false, !(_flags & eAudio));
	return smf_stream_set_volume_reduce(_ids[idx], reduce);
}
bool AppMedia::Mute(bool mute, int idx) {
	returnIfErrC(false, !(_flags & eAudio));
	if (!idx)_mute = mute;
	return smf_stream_set_mute(_ids[idx], mute);
}
bool AppMedia::MuteForce(bool force, int idx) {
	returnIfErrC(false, !(_flags & eAudio));
	return smf_stream_set_mute_force(_ids[idx], force);
}
