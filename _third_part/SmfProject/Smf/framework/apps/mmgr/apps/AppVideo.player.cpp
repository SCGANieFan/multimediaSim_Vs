#include "AppVideo.player.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

VideoPlayer::VideoPlayer() {
	_devices[0] = eDevice::VideoOutput;
	_flags |= eVideo | eDownStream | ePlayer;
}
bool VideoPlayer::init() {
	switch (_hash) {
	case Hash("video_player_url"): _flags |= eMeta; break;
	default:break;
	}
	return true;
}
//bool VideoPlayer::prepare(const char* params) {
//	switch (_hash) {
//	case Hash("video_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool VideoPlayer::prepare(prepare_t* params) {
//	switch (_hash) {
//	case Hash("video_player_url"):return prepareParams(params, "player=[meta=@%p]", &_meta);
//	default:return prepareParams(params);
//	}
//}
//bool VideoPlayer::start() {
//	if(_item->streams[0]){
//		returnIfErrC(false, !ids_start(_item->streams[0], 0));
//	}
//	if(_item->streams[1]){
//		returnIfErrC(false, !ids_start(_item->streams[1], 0));
//	}
//	if(_item->streams[2]){
//		returnIfErrC(false, !ids_start(_item->streams[2], 0));
//	}
//	if(_item->streams[3]){
//		returnIfErrC(false, !ids_start(_item->streams[3], 0));
//	}
//	return AppVideo::start();
//}
