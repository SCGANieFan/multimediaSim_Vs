#include "AppAV.record.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AVRecord::AVRecord() {
	_devices[0] = eDevice::AudioInput;
	_devices[1] = eDevice::VideoInput;
	_flags |= eVideo;
	_flags |= eAudio;
	_flags |= eUpStream;
	_flags |= eRecord;
	_scene = eScene::Music;
}

//AVRecord::~AVRecord() {
//}

//bool AVRecord::prepare(const char* params) {
//	return prepareParams(params, _volume, _mute, &_meta);
//}

//bool AVRecord::prepare(prepare_t* params) {
//	//
//	return AppAudio::prepare(params);
//}

