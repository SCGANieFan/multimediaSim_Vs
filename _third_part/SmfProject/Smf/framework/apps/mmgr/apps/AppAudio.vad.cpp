#include "AppAudio.vad.h"
#include "SmfHash.h"
#include "SmfPorting.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api.h"
#include "smf_mmgr_api_def.h"
#include "smf_debug_ext.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioVad::AudioVad() {
	_flags |= eAudio | eUpStream | eStartSelect;
}
bool AudioVad::processMessage(message_t* msg) {
	dbgMmgrPXL("%02x", msg->msgid);
	switch (msg->msgid) {
	case SMF_STREAM_MESSAGE_vad: {
		uint8_t ids[8];
		ids_copy(ids);
		returnIfErrC(false, !ids_start(_item->streams[2], _item->streams[3], _params, true));
		sleep_for(20);
		ids_stop(ids, eIDMax);
		return true;
	}
	//case SMF_MEDIA_MESSAGE_EXECUTE_VolumeDown:return Volume(_volume * 50 / 100);
	//case SMF_MEDIA_MESSAGE_EXECUTE_Mute:		return Mute(true);
	//case SMF_MEDIA_MESSAGE_RECOVER_VolumeDown:return VolumeRecover();
	//case SMF_MEDIA_MESSAGE_RECOVER_Mute:		return MuteRecover();
	default: return AppMedia::processMessage(msg);
	}
}
//bool AudioVad::prepare(struct smf_media_prepare_t* param) {
//	//switch (_hash) {
//	//case Hash("audio_vad_url"):break;
//	//case Hash("audio_vad_pull"):break;
//	//case Hash("audio_vad_callback"):break;
//	//}
//	return AppAudio::prepare(param);
//}
