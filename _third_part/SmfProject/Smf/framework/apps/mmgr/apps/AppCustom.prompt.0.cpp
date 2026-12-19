#include "AppCustom.prompt.0.h"
#include "MediaManager.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

CustomPrompt0::CustomPrompt0() {
	_devices[0] = eDevice::AudioOutput;
	_flags |= eAudio | eDownStream | ePlayer | eReceiveMessage;
}

bool CustomPrompt0::start() {
	ids_clear();
	auto item = _item;
	returnIfErrC(false, !item);
	dbgMmgrPXL("%08x,%u,%u,%u,%u,%s", _flags, item->streams[0], item->streams[1], item->streams[2], item->streams[3], _params);
	returnIfErrC(false, !ids_start(item->streams[eSrc], _params, true));
	_idx = _svc->FlagsExt().Check(EF_A2dpSink) ? eSpeaker : eMixer;
	if (_idx == eMixer) {
		_svc->Policy().Request(this);
	}
	returnIfErrC(false, !ids_start(item->streams[_idx], _params, false));
	return true;
}
bool CustomPrompt0::stop() {
	ids_stop();
	if (_idx == eMixer) {
		_svc->Policy().Release(this);
	}
	return true;
}
bool CustomPrompt0::processMessage(message_t* msg) {
	switch (msg->msgid) {
	case SMF_MEDIA_MESSAGE_A2DP_Ready:
		ids_stop(_item->streams[eMixer]);
		_idx = eSpeaker;
		_svc->Policy().Release(this);
		ids_start(_item->streams[eSpeaker], _params, false);
		_idx = eSpeaker;
		return true;
	case SMF_MEDIA_MESSAGE_A2DP_Unready: {
		ids_stop(_item->streams[eSpeaker]);
		_idx = eMixer;
		_svc->Policy().Request(this);
		ids_start(_item->streams[eMixer], _params, false);
		return true;
	}
	default:
		return false;
	}
}