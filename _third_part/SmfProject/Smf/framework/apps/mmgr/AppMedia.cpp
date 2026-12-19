#include "AppMedia.h"
#include "SmfDef.h"
#include "MediaManager.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api.h"
#include "smf_debug_ext.h"
#include "stdarg.h"

using namespace smf;
using namespace smf::mmgr;

AppMedia::AppMedia() {
	memset(_ids, 0, sizeof(_ids));
	memset(_devices, 0, sizeof(_devices));
	_status = eStatus::null;
	_params[0] = 0;
}
AppMedia::~AppMedia() {
	Stop();
	if (_papp) {
		*_papp = 0;
	}
}

///
bool AppMedia::request() {
	return _svc->Request(this);
}
bool AppMedia::release() {
	return _svc->Release(this);
}

//bool AppMedia::prepareParams(const char* param, ...) {
//	returnIfErrC(false, !param);
//	auto buff = _params;
//	int c = sizeof(_params);
//	auto n = strlen(_params);
//	auto len = strlen(param);
//	returnIfErrC(false, !len);
//	returnIfErrCS(false, n + len + 2 > c, "%u+%u+2>%u", n, len, c);
//	buff[n] = ',';
//	va_list va;
//	va_start(va, param);
//	int x = vsnprintf(buff + n + 1, c - n - 2, param, va);
//	va_end(va);
//	returnIfErrCS(false, n + x + 2 > c, "%u+%u+2>%u", n, x, c);
//	return true;
//}

bool AppMedia::prepareParams(prepare_t* param) {
	returnIfErrC(false, !param);
	va_list va = *(va_list*)&param;
	auto item = _item;
	returnIfErrC(false, !item);
	auto pattern = item->pattern;
	returnIfErrC(false, !pattern);
	auto buff = _params;
	int c = sizeof(_params);
	dbgMmgrPXL("%u,%p,%s", c, va, pattern);
	int n = vsnprintf(buff, c, pattern, va);
	dbgMmgrPXL("%u/%u,%s", n, c, buff);
	returnIfErrC(false, n >= c);
	return true;
}

bool AppMedia::prepareParams(prepare_t* param, const char* fmt, ...) {
	dbgTestPL();
	returnIfErrC(false, !prepareParams(param));
	auto len = strlen(_params);
	va_list ap;
	va_start(ap, fmt);
	auto size = vsnprintf(_params + len, sizeof(_params) - len, fmt, ap);
	va_end(ap);
	return size > 0;
}

bool AppMedia::prepareAppend(const char* param) {
	auto size = strlen(_params);
	auto len = strlen(param) + 1;
	returnIfErrC(false, size+len > sizeof(_params));
	return memcpy(_params + size, param, len);
}

bool AppMedia::prepareParams(const char* param) {
	auto len = strlen(param) + 1;
	returnIfErrC(false, len > sizeof(_params));
	return memcpy(_params, param, len);
}

bool AppMedia::prepareParams(const char* param, const char* fmt, ...) {
	auto len = strlen(param);
	returnIfErrC(false, len > sizeof(_params));
	memcpy(_params, param, len);
	va_list ap;
	va_start(ap, fmt);
	auto size = vsnprintf(_params + len, sizeof(_params) - len, fmt, ap);
	va_end(ap);
	return size > 0;
}

bool AppMedia::prepare(const char* param) {
	if (_flags & eMeta) {
		return prepareParams(param, ",meta=[meta=@%p]", &_meta);
	}
	return prepareParams(param);
}
bool AppMedia::prepare(prepare_t* param) {
	if (_flags & eMeta) {
		return prepareParams(param, ",meta=[meta=@%p]", &_meta);
	}
	return prepareParams(param);
}

bool AppMedia::start() {
	returnIfErrC(false, !request());
	ids_clear();
	auto item = _item;
	returnIfErrC(false, !item);
	dbgMmgrPXL("%08x,%u,%u,%u,%u,%s", _flags, item->streams[0], item->streams[1], item->streams[2], item->streams[3], _params);
	if (_flags & eStartSelect) {
		return ids_start(item->streams[0], item->streams[1], _params, true);
	}
	else {//start all
		bool first = true;
		for (auto id : item->streams) {
			if (id) {
				returnIfErrC(false, !ids_start(id, id, _params, first));
				first = false;
			}
		}
		return true;
	}
}

bool AppMedia::stop() {
	ids_stop();
	release();	
	return true;
}

bool AppMedia::processMessage(message_t* msg) {
	dbgMmgrPXL("[%02x]%02x", msg->msgid, msg->stream);
	switch (msg->msgid) {
	//case SMF_MEDIA_MESSAGE_EXECUTE_Pause:return Pause();
	//case SMF_MEDIA_MESSAGE_EXECUTE_Stop:return Stop();
	//case SMF_MEDIA_MESSAGE_RECOVER_Pause:return Resume();
	//case SMF_MEDIA_MESSAGE_RECOVER_Stop:return Start();
	default:return true;
	}
}

//
bool AppMedia::SendMessage(message_t* msg) {
	returnIfErrC(false, !msg);
	dbgMmgrPXL("[%02x]%02x,%p", msg->msgid, msg->stream, this);
	msg->priv = _messagePriv;
	msg->handle = this;
	auto rst = processMessage(msg);
	returnIfWarnC(false, !_message);
	if(rst && _message)_message(msg);
	return true;
}

bool AppMedia::SendMessage(uint8_t id, uint8_t stream, uint8_t size, void* data) {
	dbgMmgrPXL("[%02x]%02x,%p", id, stream, this);
	auto msgid = id;
	switch (id) {
	case SMF_STREAM_MESSAGE_start_sucess:
		_startResponseIndex++;
		if (!_idc || _startResponseIndex < _idc) {
			return true;
		}
		break;
	case SMF_STREAM_MESSAGE_start_fail:
		_startResponseIndex++;
		if (!_idc) {
			return true;
		}
		_idc = 0;
		break;
	case SMF_STREAM_MESSAGE_stop_sucess:
		_stopResponseIndex++;
		if (!_idc || _stopResponseIndex < _idc) {
			return true;
		}
		break;
	case SMF_STREAM_MESSAGE_stop_fail:
		_stopResponseIndex++;
		if (!_idc) {
			return true;
		}
		_idc = 0;
		break;
	case SMF_STREAM_MESSAGE_eos:
		if (_eos) {
			return true;
		}
		_eos = true;
		break;
	case SMF_STREAM_MESSAGE_error:
		//if (_error.err) {
		//	return true;
		//}
		//_error = true;
		_error = *(smf_error_t*)data;
		break;
	//case SMF_STREAM_MESSAGE_status:break;
	//case SMF_STREAM_MESSAGE_progress:break;
	//case SMF_STREAM_MESSAGE_meta:
	case SMF_STREAM_MESSAGE_media://dbgMmgrPXL("media:%p,%p,%p,%p", ((uint32_t*)data)[0], ((uint32_t*)data)[1], ((uint32_t*)data)[2], ((uint32_t*)data)[3]);
		returnIfErrC(false, !data);
		returnIfErrC(false, size!=16);
		//if (((uint32_t*)data)[0]) {
		//	auto media = (IMedia*)((uint32_t*)data)[0];
		//	dbgMmgrPXL("media:%p,%s", media, media->CodecString());
		//}
		//if (((uint32_t*)data)[1]) {
			//auto sinfo = (smf_shared_info_t*)((uint32_t*)data)[1];
			//dbgMmgrPXL("sinfo:%p", sinfo);
			//if (sinfo->forward.is_audio) {
			//	_volume = sinfo->forward.audio.volume;
			//	_mute = sinfo->forward.audio.mute;
			//}
		//}
		if (((uint32_t*)data)[2]) {
			auto meta = (smf_meta_info_t*)(((uint32_t*)data)[2]);
			//dbgMmgrPXL("meta:%p", meta);
			//dbgMmgrPSL(meta->url);
			//dbgMmgrPXL("title:%p,%u,%s",meta->title.data, meta->title.size, meta->title.data);
			//dbgMmgrPXL("artist:%p,%u,%s",meta->artist.data, meta->artist.size, meta->artist.data);
			//dbgMmgrPXL("album:%p,%u,%s",meta->album.data, meta->album.size, meta->album.data);
			//dbgMmgrPPL(meta->media);
			//dbgMmgrPPL(meta->timepoint);
			//dbgMmgrPPL(meta->frameindex);
			_meta = meta;
		}
		if (((uint32_t*)data)[3]) {
			auto ext = ((uint32_t*)data)[3];
			if (ext & 0x80000000) {
				_mute = ext & 0x00010000;
				_volume = ext & 0x0000ffff;
			}
		}
		break;
	default:
		break;
	}
	//
	message_t msg;
	memset(&msg, 0, sizeof(msg));
	msg.msgid = msgid;
	msg.stream = stream;
	msg.data_size = size;
	msg.data = data;
	return SendMessage(&msg);
}

void AppMedia::dbgErrProcess(const char* file, unsigned line, unsigned error)const {
	ErrorProcess((smf_error_t&)_error, file, line, error); 
}

char* AppMedia::print(char* ptr, char* end) const {
	ptr = snprintf(ptr, end, "{%s,%u(%u:%02x)%u(%u,%u)}"
		,_type
		,(uint8_t)_scene, _idc, _id, (uint8_t)_status
		,(uint8_t)_devices[0], (uint8_t)_devices[1]
	);
	return ptr;
}
