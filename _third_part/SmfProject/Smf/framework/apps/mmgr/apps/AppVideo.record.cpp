#include "AppVideo.record.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

VideoRecord::VideoRecord() {
	_devices[0] = eDevice::VideoInput;
	_flags |= eVideo | eUpStream | eRecord;
}

//bool VideoRecord::prepare(const char* params) {
//	return prepareParams(params, _volume, _mute, &_meta);
//}

//bool VideoRecord::prepare(prepare_t* params) {
//	//
//	//switch (_hash) {
//	//case Hash("video_record_url"): break;
//	//default:
//	//	break;
//	//}
//	//
//	return AppVideo::prepare(params);
//}

