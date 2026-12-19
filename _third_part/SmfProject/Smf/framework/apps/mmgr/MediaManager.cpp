#include "MediaManager.h"
#include "SmfLayout.h"
#include "SmfDef.gbl.h"
#include "mutex.h"
#include "smf_debug_ext.h"

using namespace smf;
using namespace smf::mmgr;

EXTERNC void  smf_media_manager_register() {
	Object::Register<MediaManager>("mclient-media-manager");
}

MediaManager::MediaManager() {
	Name("mmgr");
	memset(_apps, 0, sizeof(_apps));
	Init();
	Global<MediaManager>(eGlobal::mmgr, this);

	auto mmgr = getics();
	returnIfErrC0(!mmgr);
	_mmgr = mmgr;
	_items = (item_t*)mmgr->manager;
	_itemC = 0;
	_itemM = sizeof(mmgr->manager) / sizeof(item_t);

	Locker lck(100);
	mmgr->cpuids |= 1u << CpuID();
}

MediaManager::~MediaManager() {
	Global<MediaManager>(eGlobal::mmgr, 0);

	Locker lck(100);
	_mmgr->cpuids &= ~(1u << CpuID());
}
bool MediaManager::Register(message_cb cb, void* priv) {
	_cbmsg = cb;
	_cbmsgpriv = priv;
	return true;
}
AppMedia* MediaManager::Find(uint8_t stream, uint8_t seqNO) const {
	for (auto app : _apps) {
		if (app) {
			if (app->Has(stream, seqNO)) {
				return app;
			}
		}
	}
	return 0;
}

bool MediaManager::Request(AppMedia*app) {
	returnIfErrC(false, !_policy.Request(app));
	returnIfErrC(false, !_focus.Request(app));
	return true;
}
bool MediaManager::Release(AppMedia*mm) {
	_policy.Release(mm);
	_focus.Release(mm);
	return true;
}

bool MediaManager::ConfigItems(const char* script) {
	dbgMmgrPXL("%p",script);
	dbgMmgrPXL("%s",script);
	void* paras[8];
	Layout layout(script, false, true, false);
	int cnt = layout.Parse(paras, ',');
	returnIfWarnCS(false, cnt < 5, "cnt=%u", cnt);
	auto item = ItemLast();
	item->hash = Hash((const char*)paras[4]);
	item->streams[0] = strtoul((char*)paras[0], 0, 0);
	item->streams[1] = strtoul((char*)paras[1], 0, 0);
	item->streams[2] = strtoul((char*)paras[2], 0, 0);
	item->streams[3] = strtoul((char*)paras[3], 0, 0);
	if (cnt >= 5)item->pattern = (const char*)paras[5];
	ItemAppend();
	dbgMmgrPXL("%02x,%02x,%02x,%02x,%s,%s"
		, item->streams[0], item->streams[1], item->streams[2], item->streams[3]
		, paras[4], item->pattern ? item->pattern : ""
	);
	return true;
}

MediaManager::item_t* MediaManager::ItemLast() { 
	return _items + _itemC; 
}
bool MediaManager::ItemAppend() {
	return (_itemC < _itemM) && ++_itemC;
}
MediaManager::item_t* MediaManager::ItemGet(const char* name) {
	auto item = _items;
	auto end = _items + _itemM;
	auto hash = Hash(name);
	while (item < end && item->hash) {
		if (item->hash == hash) {
			return item;
		}
		item++;
	}
	return 0;
}

bool MediaManager::set(uint32_t keys, void* vals) {
	switch (keys) {
	case Hash("items"):return ConfigItems((const char*)vals);
	case Hash("policy"):return _policy.Config((const char*)vals);
	case Hash("focus"):return _focus.Config((const char*)vals);
	default:return Base::set(keys, vals);
	}
}

char* MediaManager::print(char* ptr, char* end) const {
	ptr = Base::print(ptr, end);
	auto pcnt = ptr;
	ptr += 5;
	auto i = 0;
	for (auto app : _apps) {
		if (app) {
			i++;
			ptr = snprintf(ptr, end, "%d", i);
			ptr = app->print(ptr, end);
		}
	}
	ptr = snprintf(ptr, end, "}");
	sprintf(pcnt, "{%03x", i);
	pcnt[4]=':';
	return ptr;
}
