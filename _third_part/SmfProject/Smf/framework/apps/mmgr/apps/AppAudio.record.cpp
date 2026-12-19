#include "AppAudio.record.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api_def.h"
using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;

AudioRecord::AudioRecord() {
	_devices[0] = eDevice::AudioInput;
	_flags |= eAudio | eUpStream | eRecord | eStartSelect;
}

//bool AudioRecord::prepare(prepare_t* params) {
//	return AppAudio::prepare(params);
//}
