#include "AppAudio.sco.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioSco::AudioSco() {
	_scene = eScene::SCO;
	_flags |= eAudio | eSco | eUpStream | eDownStream;
}

bool AudioSco::init() {
	switch (_hash) {
	case Hash("audio_sco_bt"):
		_devices[0] = eDevice::AudioOutput;
		_devices[1] = eDevice::AudioInput;
		break;
	case Hash("audio_sco_ag"):
		_devices[0] = eDevice::null;
		_devices[1] = eDevice::null;
		break;
	default:
		dbgErrPL();
		return false;
	}
	return true;
}
//bool AudioSco::prepare(prepare_t* params) {
//}
//bool AudioSco::prepare(prepare_t* params) {
//	switch (_hash) {
//	case Hash("audio_sco_bt"):
//		//_codecDn = fcc64(params->audio.sco.bt.codec_dn);
//		//_volumeUp = 32768;
//		//_muteUp = params->audio.sco.bt._mute_up;
//		//_up.SetMute(params->audio.sco.bt._mute_up);
//		//_codecUp = fcc64(params->audio.sco.bt.codec_up);
//		_devices[0] = eDevice::AudioOutput;
//		_devices[1] = eDevice::AudioInput;
//		break;
//	case Hash("audio_sco_ag"):
//		//_codecDn = fcc64(params->audio.sco.ag.codec_dn);
//		//_volumeUp = 32768;
//		//_muteUp = false;
//		//_codecUp = fcc64(params->audio.sco.ag.codec_up);
//		_devices[0] = eDevice::null;
//		_devices[1] = eDevice::null;
//		break;
//	default:
//		dbgErrPL();
//		return false;
//	}
//	//
//	return prepareParam(params);
//}

//bool AudioSco::start() {
//	returnIfErrC(false, !request());
//	auto item = _item;
//	returnIfErrC(false, !item);
//	dbgMmgrPXL("%u,%u,%s", item->streams[0], item->streams[1], _params);
//	_id = item->streams[0];
//	_idUp = item->streams[1];
//	return ids_start(_id, _params) && ids_start(_idUp, _params);
//}
