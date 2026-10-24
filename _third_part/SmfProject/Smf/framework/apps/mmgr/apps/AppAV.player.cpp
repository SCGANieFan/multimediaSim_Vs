#include "AppAV.player.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AVPlayer::AVPlayer() {
	_devices[0] = eDevice::AudioOutput;
	_devices[1] = eDevice::VideoOutput;
	_flags |= eVideo;
	_flags |= eAudio;
	_flags |= eDownStream;
	_flags |= ePlayer;
	_scene = eScene::Music;
}

//AVPlayer::~AVPlayer() {
//}
bool AVPlayer::init() {
	switch (_hash) {
	case Hash("av_player_url"): _flags |= eMeta; break;
	default:break;
	}
	return true;
}
//bool AVPlayer::prepare(const char* params) {
//	switch (_hash) {
//	case Hash("av_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool AVPlayer::prepare(prepare_t* params) {
//	switch (_hash) {
//	case Hash("av_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool AVPlayer::start() {
//	returnIfErrC(false, !request());
//	if(_item->streams[0]){
//		dbgMmgrPDL(_item->streams[0]);
//		returnIfErrC(false, !ids_start(_item->streams[0], _params));
//	}
//	if(_item->streams[1]){
//		dbgMmgrPDL(_item->streams[1]);
//		returnIfErrC(false, !ids_start(_item->streams[1], _params));
//	}
//	if(_item->streams[2]){
//		dbgMmgrPDL(_item->streams[2]);
//		returnIfErrC(false, !ids_start(_item->streams[2], _params));
//	}
//	if(_item->streams[3]){
//		dbgMmgrPDL(_item->streams[3]);
//		returnIfErrC(false, !ids_start(_item->streams[3], _params));
//	}
//	return true;
//}
