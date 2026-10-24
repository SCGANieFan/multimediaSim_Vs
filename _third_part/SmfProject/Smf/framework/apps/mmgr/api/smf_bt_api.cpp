#include "smf_debug_ext.h"
#include "smf_bt_api.h"
#include "smf_mmgr_api.h"
#include "smf_mmgr_api_def.h"

//handle
EXTERNC void* smf_bt_create(struct smf_bt_create_t* param) {
	smf_media_open_t para;
	para.cbmsg = (smf_media_message_cb)param->cbmsg;
	para.cbmsgpriv = param->cbmsgpriv;
	para.timeout = 100;
	para.scene = "unknown";
	para.app = param->type;
	return smf_media_create(&para);
}

EXTERNC bool smf_bt_destroy(void* handle) {
	return smf_media_destroy(handle);
}

EXTERNC bool smf_bt_prepare(void* handle, struct smf_bt_prepare_t* param) {
	return smf_media_prepare(handle, (smf_media_prepare_t*)param);
}

EXTERNC bool smf_bt_prepare_string(void* handle, const char* param) {
	return smf_media_prepare_string(handle, param);
}

EXTERNC bool smf_bt_prepare_append(void* handle, const char* param) {
	return smf_media_prepare_append(handle, param);
}

EXTERNC bool smf_bt_start_a2dpup(void* handle) {
	return smf_media_device_switch(SMF_MEDIA_DEVICE_AudioOutput, "a2dpup");
}

EXTERNC bool smf_bt_stop_a2dpup(void* handle) {
	return smf_media_device_stop(SMF_MEDIA_DEVICE_AudioOutput, "a2dpup");
}

EXTERNC bool smf_bt_start(void* handle) {
	return smf_media_start(handle);
}

EXTERNC bool smf_bt_stop(void* handle) {
	return smf_media_stop(handle);
}

EXTERNC bool smf_bt_pause(void* handle) {
	return smf_media_pause(handle);
}

EXTERNC bool smf_bt_resume(void* handle) {
	return smf_media_resume(handle);
}

EXTERNC bool smf_bt_push(void* handle, smf_frame_t* frame) {
	return smf_media_push(handle, frame);
}
EXTERNC bool smf_bt_pull(void* handle, smf_frame_t* frame) {
	return smf_media_pull(handle, frame);
}
EXTERNC const char* smf_bt_get_type(void* handle) {
	return smf_media_get_type(handle);
}
EXTERNC smf_error_t* smf_bt_get_error(void* handle) {
	return smf_media_get_error(handle);
}
//volume
EXTERNC bool smf_bt_set_volume(void* handle, uint32_t volume) {
	return smf_media_set_volume(handle, volume);
}
EXTERNC bool smf_bt_reduce_volume(void* handle) {
	return smf_media_reduce_volume(handle);
}
EXTERNC bool smf_bt_recover_volume(void* handle) {
	return smf_media_recover_volume(handle);
}
EXTERNC bool smf_bt_set_mute(void* handle, bool mute) {
	return smf_media_set_mute(handle, mute);
}
EXTERNC bool smf_bt_force_mute(void* handle) {
	return smf_media_force_mute(handle);
}
EXTERNC bool smf_bt_recover_mute(void* handle) {
	return smf_media_recover_mute(handle);
}
EXTERNC bool smf_bt_get_volume(void* handle, uint32_t* volume) {
	return smf_media_get_volume(handle, volume);
}
EXTERNC bool smf_bt_get_mute(void* handle, bool* mute) {
	return smf_media_get_mute(handle, mute);
}

//sco
EXTERNC bool smf_bt_set_scoup_volume(void* handle, uint32_t volume) {
	return smf_media_set_scoup_volume(handle, volume);
}
EXTERNC bool smf_bt_set_scoup_mute(void* handle, bool mute) {
	return smf_media_set_scoup_mute(handle, mute);
}

