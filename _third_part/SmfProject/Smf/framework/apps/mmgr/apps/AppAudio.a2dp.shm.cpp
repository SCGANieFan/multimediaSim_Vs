#include "AppAudio.a2dp.shm.h"
#include "MediaManager.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api_def.h"
#include "smf_api_shm.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioA2dpShm::AudioA2dpShm() {
	_flags |= eAudio | eA2dp | eStartSelect;
}

AudioA2dpShm::~AudioA2dpShm() {	
	if (_hash == Hash("audio_a2dp_sink")) {
		_svc->Policy().remove(this, eDevice::AudioOutput);
		_svc->FlagsExt().Set(EF_A2dpSink, false);
		_svc->SendMessage(SMF_MEDIA_MESSAGE_A2DP_Unready);
	}
}

bool AudioA2dpShm::init() {
	switch (_hash) {
	case Hash("audio_a2dp_source"):
		_scene = eScene::Music;
		_devices[0] = eDevice::AudioOutput;
		_flags |= eDownStream;
		break;
	case Hash("audio_a2dp_sink"):
		_svc->FlagsExt().Set(EF_A2dpSink, true);
		_svc->SendMessage(SMF_MEDIA_MESSAGE_A2DP_Ready);
		_scene = eScene::Unknown;
		_svc->Policy().add(this, eDevice::AudioOutput);
		_flags |= eUpStream;
		break;
	default:
		break;
	}
	return true;
}

bool AudioA2dpShm::processMessage(message_t* msg) {
	switch (msg->msgid) {
	case SMF_MEDIA_MESSAGE_EXECUTE_VolumeDown:
	case SMF_MEDIA_MESSAGE_EXECUTE_Mute:
	case SMF_MEDIA_MESSAGE_EXECUTE_Pause:
	case SMF_MEDIA_MESSAGE_EXECUTE_Stop:
	case SMF_MEDIA_MESSAGE_RECOVER_VolumeDown:
	case SMF_MEDIA_MESSAGE_RECOVER_Mute:
	case SMF_MEDIA_MESSAGE_RECOVER_Pause:
	case SMF_MEDIA_MESSAGE_RECOVER_Stop:
		return true;
	case SMF_MEDIA_MESSAGE_start_sucess:
		_started = true;
		return false;
	default:
		return false;
	}
}
bool AudioA2dpShm::stop() {
	if (_shm) {
		smf_shm_close(_shm);
		_shm = 0;
	}
	_started = false;
	return AppMedia::stop();
}

bool AudioA2dpShm::Push(smf_frame_t* frame) {
	returnIfErrC(false, !frame);
	returnIfErrC(false, _hash != Hash("audio_a2dp_sink"));
	returnIfErrC(false, _status != eStatus::play);
	if (!_shm) {
		while (!_started && _status >= eStatus::play)sleep_for(5);
		returnIfErrC(false, _status < eStatus::play);
		_shm = smf_shm_open_slave("a2dpdn", 1000);
		returnIfErrC(false, !_shm);
		smf_shm_write_init(_shm, 0, false, false);
	}
	return smf_shm_write(_shm, frame);
}

bool AudioA2dpShm::Pull(smf_frame_t* frame) {
	returnIfErrC(false, !frame);
	returnIfErrC(false, _hash != Hash("audio_a2dp_source"));
	returnIfErrC(false, _status != eStatus::play);
	if (!_shm) {
		while (!_started && _status >= eStatus::play)sleep_for(5);
		returnIfErrC(false, _status < eStatus::play);
		_shm = smf_shm_open_slave("a2dpdn", 1000);
		returnIfErrC(false, !_shm);
		smf_shm_read_init(_shm, true, false);
	}
	return smf_shm_read(_shm, frame);
}


