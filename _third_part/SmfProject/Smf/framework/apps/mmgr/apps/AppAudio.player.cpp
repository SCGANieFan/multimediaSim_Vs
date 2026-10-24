#include "AppAudio.player.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioPlayer::AudioPlayer() {
	_devices[0] = eDevice::AudioOutput;
	_flags |= eAudio | eDownStream | ePlayer | eStartSelect;
}

bool AudioPlayer::init() {
	switch (_hash) {
	case Hash("audio_player_url"): _flags |= eMeta; break;
	default:break;
	}
	return true;
}
//bool AudioPlayer::prepare(const char*params) {
//	switch (_hash) {
//	case Hash("audio_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool AudioPlayer::prepare(prepare_t* params) {
//	switch (_hash) {
//	case Hash("audio_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
