#if 0
#include "AppAudio.a2dp.h"
#include "MediaManager.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api_def.h"
#include "smf_pool.h"

#define SMF_MMGR_KFIFO_SIZE    (16*1024)

using namespace smf;
using namespace smf::mmgr;
using namespace smf::mmgr::app;
EXTERNC void smf_mmgr_audio_a2dp_register() {
	MediaManager::Register<AudioA2dp>("audio_a2dp");
}
AudioA2dp::AudioA2dp() {
	_flags |= eAudio | eA2dp | eStartSelect;
}

AudioA2dp::~AudioA2dp() {	
	if (_hash == Hash("audio_a2dp_sink")) {
		_svc->Policy().remove(this, eDevice::AudioOutput);
		_svc->FlagsExt().Set(EF_A2dpSink, false);
		_svc->SendMessage(SMF_MEDIA_MESSAGE_A2DP_Unready);
	}
	smf_media_kfifo_deinit();
}

bool AudioA2dp::init() {
	switch (_hash) {
	case Hash("audio_a2dp_dn"):
	case Hash("audio_a2dp_down"):
	case Hash("audio_a2dp_source"):
		_scene = eScene::Music;
		_devices[0] = eDevice::AudioOutput;
		_flags |= eDownStream;
		break;
	case Hash("audio_a2dp_up"):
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
bool AudioA2dp::prepare(const char* params) {
	dbgMmgrPL();
	returnIfErrC(false, !smf_media_kfifo_init());
	returnIfErrC(false, !_kfifo);
	return prepareParams(params, ",a2dp=[kfifo=#%p]", _kfifo);
}
bool AudioA2dp::prepare(prepare_t* params) {
	dbgMmgrPL();
	returnIfErrC(false, !smf_media_kfifo_init());
	returnIfErrC(false, !_kfifo);

	//char a2dp[32] = {0};
	//sprintf(a2dp, "kfifo=#%p", _kfifo);
	//switch (_hash) {
	//case Hash("audio_a2dp_sink"):		
	//	params->audio.a2dp.sink.a2dp = a2dp;
	//	break;
	//case Hash("audio_a2dp_source"):
	//	params->audio.a2dp.source.a2dp = a2dp;
	//	break;
	//default:
	//	break;
	//}
	//dbgMmgrPSL(params->audio.a2dp.source.media);
	//dbgMmgrPSL(params->audio.a2dp.source.a2dp);
	return prepareParams(params, ",a2dp=[kfifo=#%p]", _kfifo);
}
bool AudioA2dp::processMessage(message_t* msg) {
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
	default:
		return false;
	}
}
//bool AudioA2dp::stop() {
//	if (_shm) {
//		ShmFifo::Close(_shm);
//		_shm = 0;
//	}
//	return AppAudio::stop();
//}

bool AudioA2dp::Push(smf_frame_t* frame) {
	return smf_media_kfifo_data_push(frame->buff, frame->size);
#if 0
	returnIfErrC(false, !frame);
	returnIfErrC(false, _hash != Hash("audio_a2dp_sink"));
	if (!_shm) {
		returnIfErrC(false, !createShm());
	}
	return _shm->Write((Frame&)*frame);
#endif
}

bool AudioA2dp::Pull(smf_frame_t* frame) {
	return smf_media_kfifo_data_pull(frame->buff, frame->max);
#if 0
	returnIfErrC(false, !frame);
	returnIfErrC(false, _hash != Hash("audio_a2dp_source"));
	if (!_shm) {
		returnIfErrC(false, !createShm());
	}
	return _shm->Read((Frame&)*frame);
#endif
}

bool AudioA2dp::createShm() {
	// auto name = smf_stream_get_name(_id);
	// returnIfErrC(false, !name);
	// auto shm = ShmFifo::Open(name, 1000);
	// returnIfErrC(false, !shm);
	// switch (_hash) {
	// case Hash("audio_a2dp_sink"):
	// 	shm->InitWrite(true);
	// 	break;
	// case Hash("audio_a2dp_source"):
	// 	shm->InitRead(true, true);
	// 	break;
	// default:
	// 	return false;
	// }
	return true;
}

bool AudioA2dp::smf_media_kfifo_init(void){
	dbgMmgrPL();
	if (_kfifo)return true;
	//_kfifo = (struct kfifo*)IPool::Shared(1).Alloc(sizeof(struct kfifo) + SMF_MMGR_KFIFO_SIZE);
	//_kfifo = (struct kfifo*)smf_find_pool_alloc("psramnc", sizeof(struct kfifo));
	_kfifo = (struct kfifo*)IPool::AllocS("kfifo", sizeof(struct kfifo) + SMF_MMGR_KFIFO_SIZE);
	returnIfErrC(false, !_kfifo);
	auto buffer = _kfifo + 1;//smf_find_pool_alloc("psramnc", SMF_MMGR_KFIFO_SIZE);
	//returnIfErrC(false, !_kfifo_buffer);
    memset(buffer, 0, SMF_MMGR_KFIFO_SIZE);
    kfifo_init(_kfifo, (unsigned char *)buffer, SMF_MMGR_KFIFO_SIZE);
	dbgMmgrPXL("kfifo %p", _kfifo);
	_kfifo_buffer = _kfifo;
    return true;
}
bool AudioA2dp::smf_media_kfifo_deinit(void){
	dbgMmgrPL();
	//if(_kfifo_buffer)smf_find_pool_free("psramnc", _kfifo_buffer);
    //if(_kfifo_buffer)IPool::Shared(1).Free(_kfifo_buffer);//smf_find_pool_free("psramnc", _kfifo);
    if(_kfifo_buffer)IPool::FreeS("kfifo", _kfifo_buffer);
    _kfifo_buffer = NULL;
    _kfifo = NULL;
	return true;
}
bool AudioA2dp::smf_media_kfifo_data_pull(void* buffer, uint32_t len){
	returnIfErrC(false, !_kfifo);
	uint32_t data_size = kfifo_len(_kfifo);
	if(data_size >= len){
		uint32_t get_size = kfifo_get(_kfifo, (uint8_t*)buffer, len);
		//dbgMmgrPXL("%p,%u/%u",_kfifo,get_size,len);
		returnIfErrCS(false, get_size != len, "%d != %d", get_size, len);
		return true;
	}else{
		dbgWarnPXL("data size < len: %p, %d %d",_kfifo, data_size, len);
		return false;
	}
}
bool AudioA2dp::smf_media_kfifo_data_push(void* buffer, uint32_t len){
	returnIfErrC(false, !_kfifo);
	uint32_t free_size = kfifo_get_free_space(_kfifo);
    if (len <= free_size) {
        int push_size = kfifo_put(_kfifo, (uint8_t*)buffer, len);
		returnIfErrCS(false, push_size != len, "%d != %d", push_size, len);
		return true;
    }
    else {
        dbgWarnPXL("kfifo push failed: %u<%u", free_size, len);
		return false;
    }
}
uint32_t AudioA2dp::smf_media_kfifo_data_peek(void* buffer, uint32_t len){
	returnIfErrC(0, !_kfifo);
	return kfifo_peek_to_buf(_kfifo, (uint8_t*)buffer, len);
}
uint32_t AudioA2dp::smf_media_kfifo_data_size(void){
	returnIfErrC(0, !_kfifo);
	return kfifo_len(_kfifo);
}
uint32_t AudioA2dp::smf_media_kfifo_data_free_size(void){
	returnIfErrC(0, !_kfifo);
	return kfifo_get_free_space(_kfifo);
}
#endif