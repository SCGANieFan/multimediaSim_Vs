#include "AppAudio.wakeup.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioWakeup::AudioWakeup() {
	_devices[0] = eDevice::AudioOutput;
	_flags |= eAudio | eUpStream | eStartSelect;
}

//bool AudioWakeup::prepare(const char*params) {
//	switch (_hash) {
//	case Hash("audio_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool AudioWakeup::prepare(prepare_t* params) {
//	switch (_hash) {
//	case Hash("audio_player_url"):
//		params->audio.player.url.rev = &_meta;
//		break;
//	default:break;
//	}
//	return prepareParams(params);
//}
