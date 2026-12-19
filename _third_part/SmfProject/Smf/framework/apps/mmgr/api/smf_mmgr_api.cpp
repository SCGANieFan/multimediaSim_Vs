#include "AppMedia.h"
#include "MediaManager.h"
#include "SmfDef.gbl.h"
#include "smf_stream_api.h"
#include "smf_mmgr_api.h"
using namespace smf;
using namespace smf::mmgr;

static inline MediaManager* svcget() {
	return Global<MediaManager>(eGlobal::mmgr);
}
EXTERNC bool smf_media_init(struct smf_media_init_t* param) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Register(param->cbmsg, param->cbmsgpriv);
}
EXTERNC bool smf_media_deinit() {
	return true;
}
EXTERNC smf_error_t* smf_media_error() {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return &svc->Error();
}


//handle
EXTERNC void* smf_media_create(struct smf_media_open_t* param) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Create(param);
}
EXTERNC bool smf_media_destroy(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Destroy(app);
}
EXTERNC bool smf_media_prepare(void* handle, struct smf_media_prepare_t* param) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Prepare(param);
}
EXTERNC bool smf_media_prepare_string(void* handle, const char* param) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Prepare(param);
}
EXTERNC bool smf_media_prepare_append(void* handle, const char* param) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->PrepareAppend(param);
}
EXTERNC bool smf_media_start(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Start();
}

EXTERNC bool smf_media_stop(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Stop();
}

//
EXTERNC bool smf_media_pause(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Pause();
}
EXTERNC bool smf_media_resume(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Resume();
}
EXTERNC bool smf_media_push(void* handle, smf_frame_t* frame) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Push(frame);
}
EXTERNC bool smf_media_pull(void* handle, smf_frame_t* frame) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Pull(frame);
}
EXTERNC bool smf_media_set_param(void* handle, uint32_t setid, const void* params, uint32_t size) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Set(setid, params, size);
}
EXTERNC bool smf_media_get_param(void* handle, uint32_t getid, void* params, uint32_t* size, uint32_t timeout) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Get(getid,params,*size);
}
EXTERNC bool smf_media_get_status(void* handle, uint32_t* status) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Status((eStatus&)*(eStatus*)status);
}
EXTERNC const char* smf_media_get_type(void* handle) {
	returnIfErrC(0, !handle);
	auto app = (AppMedia*)handle;
	return app->Type();
}
EXTERNC smf_error_t* smf_media_get_error(void* handle) {
	returnIfErrC(0, !handle);
	auto app = (AppMedia*)handle;
	return &app->Error();
}

//audio
EXTERNC bool smf_media_set_volume(void* handle, uint32_t volume) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Volume(volume);
}
EXTERNC bool smf_media_reduce_volume(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->VolumeReduce(true);
}
EXTERNC bool smf_media_recover_volume(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->VolumeReduce(false);
}
EXTERNC bool smf_media_set_mute(void* handle, bool mute) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Mute(mute);
}
EXTERNC bool smf_media_force_mute(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->MuteForce(true);
}
EXTERNC bool smf_media_recover_mute(void* handle) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->MuteForce(false);
}
EXTERNC bool smf_media_get_volume(void* handle, uint32_t* volume) {
	returnIfErrC(false, !handle);
	returnIfErrC(false, !volume);
	auto app = (AppMedia*)handle;
	*volume = app->Volume();
	return true;
}
EXTERNC bool smf_media_get_mute(void* handle, bool* mute) {
	returnIfErrC(false, !handle);
	returnIfErrC(false, !mute);
	auto app = (AppMedia*)handle;
	*mute = app->Mute();
	return true;
}
EXTERNC bool smf_media_set_scoup_volume(void* handle, uint32_t volume) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Volume(volume,1);
}
EXTERNC bool smf_media_set_scoup_mute(void* handle, bool mute) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Mute(mute,1);
}

//player
EXTERNC bool smf_media_seek(void* handle, uint32_t timepoint) {
	returnIfErrC(false, !handle);
	auto app = (AppMedia*)handle;
	return app->Seek(timepoint);
}
EXTERNC bool smf_media_get_position(void* handle, uint32_t* timepoint) {
	returnIfErrC(false, !handle);
	returnIfErrC(false, !timepoint);
	auto app = (AppMedia*)handle;	
	return app->Position(*timepoint);
}
EXTERNC bool smf_media_get_progress(void* handle, smf_progress_t** progress) {
	returnIfErrC(false, !handle);
	returnIfErrC(false, !progress);
	auto app = (AppMedia*)handle;
	return app->Progress((const smf_progress_t*&)*progress);
}
EXTERNC bool smf_media_get_meta_info(void* handle, smf_meta_info_t** meta) {
	returnIfErrC(false, !handle);
	returnIfErrC(false, !meta);
	auto app = (AppMedia*)handle;
	return app->Meta((const smf_meta_info_t*&)*meta);
}

//audio output
EXTERNC bool smf_media_device_switch(smf_media_device_type_e type, const char* device) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Policy().Enable((eDevice)type, device, true);
}
EXTERNC bool smf_media_device_start(smf_media_device_type_e type, const char* device) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Policy().Enable((eDevice)type, device, false);
}
EXTERNC bool smf_media_device_stop(smf_media_device_type_e type, const char* device) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Policy().Disable((eDevice)type, device);
}
EXTERNC bool smf_media_device_set_volume(smf_media_device_type_e type, uint32_t volume) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Policy().SetVolume((eDevice)type, volume);
}
EXTERNC bool smf_media_device_set_mute(smf_media_device_type_e type, bool mute) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->Policy().SetMute((eDevice)type, mute);
}

//scene
EXTERNC bool smf_media_scene_set_volume(const char* scene, uint32_t volume) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->ForeachScene(scene, [](AppMedia* app, void* priv) { app->Volume((uint32_t)priv); }, (void*)volume);
}

EXTERNC bool smf_media_scene_set_mute(const char* scene, bool mute) {
	auto svc = svcget();
	returnIfErrC(0, !svc);
	return svc->ForeachScene(scene, [](AppMedia* app, void* priv) { app->Mute((bool)priv); }, (void*)mute);
}

EXTERNC bool smf_media_meta_parse(const char* url, smf_meta_info_t* pmeta, void* tempbuff, uint32_t tempsize) {
	return smf_stream_meta_parse(url, pmeta, tempbuff, tempsize);
}

//hook
EXTERNC bool smf_media_hook2_register(smf_hook_cb callback, void* priv) {
	return smf_stream_hook_register(callback, priv);
}
EXTERNC bool smf_media_hook2_start(uint32_t id) {
	return smf_stream_hook_start(id);
}
EXTERNC bool smf_media_hook2_stop(uint32_t id) {
	return smf_stream_hook_stop(id);
}
