#include "MediaManager.h"
#include "AppAudio.player.h"
#include "AppAudio.record.h"
#include "AppAudio.sco.h"
#include "AppAudio.a2dp.h"
#include "AppAudio.vad.h"
//#include "AppAudio.wakeup.h"
#include "AppVideo.player.h"
#include "AppVideo.record.h"
#include "AppAV.player.h"
#include "AppAV.record.h"
#include "SmfDef.gbl.h"
#include "SmfHash.h"
#include "mutex.h"
#include "smf_debug_ext.h"
#include "smf_mmgr_api.h"
#include <memory>

using namespace smf;
using namespace smf::mmgr;

static inline uint32_t TypeHash(const char* s) {
	return HashX(s, '_') ^ HashX(s, '_');
}
bool MediaManager::Init() {
	_news.Append(TypeHash("audio_player"), AppMedia::Create<app::AudioPlayer>);
	_news.Append(TypeHash("audio_record"), AppMedia::Create<app::AudioRecord>);
	// _news.Append(TypeHash("audio_a2dp"), AppMedia::Create<app::AudioA2dp>);
	_news.Append(TypeHash("audio_sco"), AppMedia::Create<app::AudioSco>);
	_news.Append(TypeHash("audio_vad"), AppMedia::Create<app::AudioVad>);
	_news.Append(TypeHash("video_player"), AppMedia::Create<app::VideoPlayer>);
	_news.Append(TypeHash("video_record"), AppMedia::Create<app::VideoRecord>);
	_news.Append(TypeHash("av_player"), AppMedia::Create<app::AVPlayer>);
	_news.Append(TypeHash("av_record"), AppMedia::Create<app::AVRecord>);
	_news.Append(TypeHash("app_media"), AppMedia::Create<AppMedia>);
	_news.Append(TypeHash("app_other"), AppMedia::Create<AppMedia>);
	return true;
}
bool MediaManager::Register(const char* type, new_cb cb) {
	auto mmgr = Global<MediaManager>(eGlobal::mmgr);
	return mmgr ? mmgr->_news.Append(TypeHash(type), cb) : false;
}
AppMedia* MediaManager::Create(open_t* param) {
	returnIfErrC(0, !param);
	returnIfErrC(0, !param->scene);
	returnIfErrC(0, !param->app);
	//returnIfErrC(0, !param->cbmsg);
	//returnIfErrC(0, !param->cbmsgpriv);
	dbgMmgrPXL("%s,%s", param->scene, param->app);
	if (!param->cbmsg) {
		dbgWarnPXL("no msg callback:%s", param->app);
	}
	//
	auto type = TypeHash(param->app);
	auto item = ItemGet(param->app);
	returnIfErrC(0, !item);
	//
	AppMedia* app = 0;
	{
		unique_lock<mutex> lck(_mtx);
		for (auto& mm : _apps) {
			if (!mm) {
				new_cb cb = 0;
				_news.Get(type, cb);
				dbgMmgrPPL(cb);
				if (!cb)cb = &AppMedia::Create<AppMedia>;
				app = mm = cb();
				app->_papp = &mm;
				break;
			}
		}
	}
	dbgMmgrPPL(app);
	returnIfErrCS(0, !app, param->app);
	//
	app->_svc = this;
	app->_item = item;
	app->_message = (message_cb)param->cbmsg;
	app->_messagePriv = param->cbmsgpriv;
	app->_scene = _focus.Convert(param->scene);
	if (param->timeout) {
		app->_timeout_start = param->timeout;
		app->_timeout_get = param->timeout;
	}
	strcpy(app->_type, param->app);
	app->_typeHash = type;
	app->_hash = Hash(param->app);
	//
	app->init();
	return app;
}

bool MediaManager::Destroy(AppMedia*app) {
	delete app;
	return true;
}

bool MediaManager::SendMessage(message_t* msg) {
	for (auto app : _apps) {
		if (app && (app->_flags & eReceiveMessage)) {
			app->SendMessage(msg);
		}
	}
	msg->priv = _cbmsgpriv;
	if (_cbmsg) {
		return _cbmsg(msg);
	}
	return false;
}

bool MediaManager::SendMessage(uint8_t msgid) {
	message_t msg;
	memset(&msg, 0, sizeof(msg));
	msg.msgid = msgid;
	return SendMessage(&msg);
}

bool MediaManager::Foreach(process_cb cb, void* priv) {
	returnIfErrC(false, !cb);
	for (auto app : _apps) {
		if (app) {
			cb(app, priv);
		}
	}
	return true;
}

bool MediaManager::ForeachScene(const char* scene_, process_cb cb, void* priv) {
	auto scene = _focus.Convert(scene_);
	returnIfErrC(false, !cb);
	returnIfErrC(false, scene==eScene::Unknown);
	for (auto app : _apps) {
		if (app && app->_scene == scene) {
			cb(app, priv);
		}
	}
	return true;
}

bool MediaManager::ForeachType(const char* type_, process_cb cb, void* priv) {
	auto type = TypeHash(type_);
	returnIfErrC(false, !cb);
	returnIfErrC(false, !type);
	for (auto app : _apps) {
		if (app && app->_typeHash == type) {
			cb(app, priv);
		}
	}
	return true;
}
