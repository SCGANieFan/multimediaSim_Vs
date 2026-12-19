#include "MediaFocus.h"
#include "MediaManager.h"
#include "SmfHash.h"
#include "smf_debug_ext.h"
#include "smf_stream_api.h"

using namespace smf;
using namespace smf::mmgr;

/*
* operator ID:
* 0:Nothing
* 1:VolumeDown,
* 2:Mute,
* 3:Pause,
* 4:Stop,
* 5:Refuse,
* table foreground\background
*			Unknown	record  wakeup	detect	music	notify	prompt	sco   ring		alarm
*Unknown	0		0		0		0		0		0		0		0		0		0
*Record		0		0		4		4		0		0		0		0		0		0
*Wakeup		0		5		5		5		5		5		5		5		5		5
*Detect		0		5		5		5		5		5		5		5		5		5
*Music		0		0		4		4		0		0		0		0		0		5
*Notify		0		0		4		4		1		0		0		0		1		0
*Prompt		0		0		4		4		1		0		0		0		1		0
*SCO		0		4		4		4		3		3		3		5		3		1
*Ring		0		0		4		4		1		1		1		0		5		0
*Alarm		0		0		4		4		0		0		0		0		0		5
*/


MediaFocus::MediaFocus(MediaManager* svc)
	:_svc(svc)
{
	//memset(_ops, 0, sizeof(_ops));
	auto mmgr = getics();
	returnIfErrC0(!mmgr);
	_cfg = (config_t*)mmgr->focus;
	_ops = _cfg->ops;
	//"0123456789"
	//"0000000000", //0:Unknown
	//"0044000000", //1:Record
	//"0555555555", //2:Wakeup
	//"0555555555", //3:Detect
	//"0044000005", //4:Music
	//"0044100010", //5:Notify
	//"0044100010", //6:Prompt
	//"0444333531", //7:SCO
	//"0044111050", //8:Ring
	//"0044000005 " //9:Alarm
}

eScene MediaFocus::Convert(const char*scene)const {
	uint32_t tbls[]{
		Hash("Unknown"),//Unknown
		Hash("Record"),	//Record,
		Hash("Wakeup"),	//Wakeup,
		Hash("Detect"),	//Detect,
		Hash("Music"),	//Music,
		Hash("Notify"),	//Notify,
		Hash("Prompt"),	//Prompt,
		Hash("SCO"),	//SCO,
		Hash("Ring"),	//Ring,
		Hash("Alarm"),	//Alarm,
	};
	auto v = Hash(scene);
	for (int i = 0; i < (int)eScene::max; i++) {
		if (v == tbls[i]) {
			return (eScene)i;
		}
	}
	return eScene::Unknown;
}

bool MediaFocus::Request(AppMedia* app) {
	auto scene = app->_scene;
	returnIfWarnC(true, scene == eScene::Unknown);
	auto ops = _ops[(uint8_t)scene];
	//check refuse
	for (auto ap : _svc->_apps) {
		if (ap && ap->_scene != eScene::Unknown) {
			auto op = (eOperator)ops[(uint8_t)ap->_scene];
			if (op == eOperator::Refuse) {
				dbgWarnPXL("Refuse:%s", ap->_type);
				return false;
			}
		}
	}
	//
	return _svc->MsgFocus(app, true) && Request(app->_scene);
}
bool MediaFocus::Request(eScene scene) {
	returnIfWarnC(true, scene == eScene::Unknown);
	auto ops = _ops[(uint8_t)scene];
	//check others
	for (auto ap : _svc->_apps) {
		if (ap && ap->_scene != eScene::Unknown) {
			auto op = (eOperator)ops[(uint8_t)ap->_scene];
			if (op != eOperator::Nothing) {
				ap->SendMessage(eExecute | (uint8_t)op);
			}
		}
	}
	return true;
}
bool MediaFocus::Release(AppMedia* app) {
	return _svc->MsgFocus(app, false) && Release(app->_scene);
}
bool MediaFocus::Release(eScene scene) {
	returnIfWarnC(true, scene == eScene::Unknown);
	auto ops = _ops[(uint8_t)scene];
	for (auto ap : _svc->_apps) {
		if (ap && ap->_scene != eScene::Unknown) {
			auto op = (eOperator)ops[(uint8_t)ap->_scene];
			if (op != eOperator::Nothing) {
				ap->SendMessage(eRecover | (uint8_t)op);
			}
		}
	}
	return true;
}

bool MediaFocus::Config(const char* script) {
	auto c = (uint8_t)eScene::max;
	returnIfErrC(false, _idx >= c);
	auto v = strtoull(script, 0, 16);
	dbgMmgrPXL("[%u]%s,%llx", _idx, script, v);
	auto ops = _ops[_idx++];
	for (int i = 0; i < c; i++) {
		ops[c - i - 1] = v & 0xf;
		v >>= 4;
	}
	//dbgMmgrDump(&_ops[_idx - 1], c);
	return true;
}
