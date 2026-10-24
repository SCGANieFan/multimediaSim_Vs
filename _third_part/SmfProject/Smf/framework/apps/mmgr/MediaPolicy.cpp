#include "MediaPolicy.h"
#include "MediaManager.h"
#include "SmfDef.h"
#include "smf_stream_api.h"
#include "smf_debug_ext.h"
#include "SmfLayout.h"

using namespace smf;
using namespace smf::mmgr;

MediaPolicy::MediaPolicy(MediaManager*svc):_svc(svc) {
	//memset(_devices, 0, sizeof(_devices));
	auto mmgr = getics();
	returnIfErrC0(!mmgr);
	_devices = (device_t*)mmgr->policy;
	memset(_item_cnts, 0, sizeof(_item_cnts));
	memset(_apps, 0, sizeof(_apps));
}

bool MediaPolicy::Request(eDevice dev) {
	returnIf(false, dev == eDevice::null);
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	bool rst = false;
	for (auto& item : device.items) {
		if (item.enable) {
			rst = true;
			if (!item.start) {
				item.start = startStream(device, item, dev);
			}
		}
	}
	if (rst) {
		device.refs++;
	}
	return rst;
}

bool MediaPolicy::Request(eDevice* dev, int c) {
	returnIfErrC(false, !dev);
	for (int i = 0; i < c; i++) {
		Request(*dev++);
	}
	return true;
}

bool MediaPolicy::Request(AppMedia* app) {
	return Request(app->_devices, sizeof(app->_devices) / sizeof(eDevice));
}

bool MediaPolicy::Release(eDevice dev) {
	returnIf(false, dev == eDevice::null);
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	bool rst = false;
	for (auto& item : device.items) {
		if (item.start) {
			rst = true;
			if (device.refs == 1) {
				stopStream(device, item, dev);
				item.start = false;
			}
		}
	}
	if (rst) {
		device.refs--;
	}
	return true;
}

bool MediaPolicy::Release(eDevice* dev, int c) {
	returnIfErrC(false, !dev);
	for (int i = 0; i < c; i++) {
		Release(*dev++);
	}
	return true;
}
//
bool MediaPolicy::Release(AppMedia* app) {
	return Release(app->_devices, sizeof(app->_devices) / sizeof(eDevice));
}
//
uint64_t MediaPolicy::getName64(uint8_t stream) {
	return smf_stream_get_name64(stream);
}

bool MediaPolicy::Enable(eDevice dev, const char* name_, bool only) {
	dbgMmgrPXL("%u,%s,%u", (int)dev, name_, only);
	auto name = fcc64(name_);
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	if (!device.refs) {//enable
		dbgMmgrPL();
		//check start
		for (auto& item : device.items) {
			returnIfErrC(false, item.start);
		}

		if (only) {//enable and disable others
			dbgMmgrPL();
			for (auto& item : device.items) {
				item.enable = item.stream ? (name == getName64(item.stream)) : false;
				//dbgMmgrPXL("%llx,%u,%llx,%u", name, item.stream, getName64(item.stream), item.enable);
			}
		}
		else {//enable
			dbgMmgrPL();
			for (auto& item : device.items) {
				if (item.stream && (name == getName64(item.stream))) {
				//if (item.device == name) {
					item.enable = true;
					return true;
				}
			}
		}
	}
	else {
		dbgMmgrPL();
		if (only) {//enable/start and disable/stop others
			dbgMmgrPL();
			device_t::item_t *itemEnable = 0;
			for (auto& item : device.items) {
				if (item.stream) {
					if (name == getName64(item.stream)) {//enable/start
						itemEnable = &item;
					}
					else {//disable/stop others
						item.enable = false;
						if (item.start) {
							item.start = false;
							stopStream(device, item, dev);
						}
					}
				}
			}
			if(itemEnable){
				itemEnable->enable = true;
				if (!itemEnable->start) {
					dbgMmgrPL();
					itemEnable->start = startStream(device, *itemEnable, dev);
				}
			}
		}
		else {//enable/start
			for (auto& item : device.items) {
				//if (item.device == name) {
				if (item.stream && (name == getName64(item.stream))) {
					item.enable = true;
					if (!item.start) {
						dbgMmgrPL();
						return item.start = startStream(device, item, dev);
					}
				}
			}
		}
	}
	dbgMmgrPL();
	return true;
}

bool MediaPolicy::Disable(eDevice dev, const char* name_) {
	auto name = fcc64(name_);
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	if (!device.refs) {//disable
		//check start
		for (auto& item : device.items) {
			returnIfErrC(false, item.start);
		}
		for (auto& item : device.items) {
			//if (item.device == name) {
			if (item.stream && (name == getName64(item.stream))) {
				item.enable = false;
				break;
			}
		}
	}
	else {//stop and disable
		for (auto& item : device.items) {
			//if (item.device == name) {
			if (item.stream && (name == getName64(item.stream))) {
				item.enable = false;
				if (item.start) {
					item.start = false;
					stopStream(device, item, dev);
				}
				break;
			}
		}
	}
	return true;
}

bool MediaPolicy::startStream(device_t& device, device_t::item_t& item, eDevice dev) {
	if (auto app = _apps[(uint8_t)dev - 1][item.index]) {
		return app->SendMessage((uint8_t)eRecover | (uint8_t)eOperator::Stop);
	}
	else if (auto cpuid = item.cpuid) {
		returnIfErrC(false, cpuid == get_cpu_idx());
		return _svc->MsgPolicy(cpuid, dev, item.index, true);
	}
	char buff[64];
	if (dev == eDevice::AudioInput || dev==eDevice::AudioOutput) {
		snprintf(buff, sizeof(buff), "apolicy=[volume=#%u,mute=#%u]", device.audio.volume, device.audio.mute);
	}
	else if (dev == eDevice::VideoInput || dev == eDevice::VideoOutput) {
		snprintf(buff, sizeof(buff), "vpolicy=[fr=#%u]", device.video.framerate);
	}
	else {
		return false;
	}
	dbgMmgrPXL("%u,%s", item.stream, buff);
	auto rst = smf_stream_start_string(item.stream, buff);
	return rst;
}

bool MediaPolicy::stopStream(device_t& device, device_t::item_t& item, eDevice dev) {
	if (auto app = _apps[(uint8_t)dev - 1][item.index]) {
		return app->SendMessage((uint8_t)eExecute | (uint8_t)eOperator::Stop);
	}
	else if (auto cpuid = item.cpuid) {
		returnIfErrC(false, cpuid == get_cpu_idx());
		return _svc->MsgPolicy(cpuid, dev, item.index, false);
	}
	auto rst = smf_stream_stop(item.stream);
	return rst;
}

bool MediaPolicy::SetVolume(eDevice dev, uint32_t volume) {
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	//
	if (device.refs && device.audio.volume != volume) {
		for (auto& item : device.items) {
			if (item.start) {
				smf_stream_set_volume(item.stream, volume);
			}
		}
	}
	device.audio.volume = volume;
	return true;
}

bool MediaPolicy::SetMute(eDevice dev, bool mute) {
	unique_lock<mutex> lck(_svc->_mtx);
	Locker lk(100);
	auto& device = _devices[(uint8_t)dev - 1];
	//
	if (device.refs && device.audio.mute != mute) {
		for (auto& item : device.items) {
			if (item.start) {
				smf_stream_set_mute(item.stream, mute);
			}
		}
	}
	device.audio.mute = mute;
	return true;
}

bool MediaPolicy::Config(const char* script) {
	dbgMmgrPXL(script);
	//type,stream,<enable>
	void* paras[8];
	Layout layout((const char*)script, false, true, false);
	int cnt = layout.Parse(paras, ',');
	returnIfWarnCS(false,cnt < 2, "[%u]%s", cnt, script);
	auto idx = strtoul((char*)paras[0],0,0);
	returnIfWarnC(false, idx == 0);
	returnIfWarnC(false, idx >= (uint8_t)eDevice::max);
	auto& device = _devices[idx - 1];
	auto& item_cnt = _item_cnts[idx - 1];
	returnIfWarnC(false, item_cnt >= sizeof(device_t::items)/sizeof(device_t::item_t));
	auto& item = device.items[item_cnt++];
	item.index = item_cnt - 1;
	item.stream = strtoul((char*)paras[1], 0, 0);
	if (cnt >= 3) {
		item.enable = strtoul((char*)paras[2], 0, 0);
	}
	if (cnt >= 4) {
		switch ((eDevice)idx) {
		case eDevice::AudioInput:
		case eDevice::AudioOutput:
			device.audio.volume = strtoul((char*)paras[3], 0, 0);
			if (cnt >= 5) {
				device.audio.mute = strtoul((char*)paras[4], 0, 0);
			}
			break;
		case eDevice::VideoInput:
		case eDevice::VideoOutput:
			device.video.framerate = strtoul((char*)paras[3], 0, 0);
			break;
		default:
			break;
		}
	}
	dbgMmgrPXL("%u,%02x", idx, item.stream);
	return true;
}

bool MediaPolicy::add(AppMedia* app_, eDevice dev_) {
	returnIfErrC(false, !app_->_item->streams[0]);
	returnIf(true, app_->_policy);
	auto dev = (uint8_t)dev_ - 1;
	auto& device = _devices[dev];
	auto apps = _apps[dev];
	for (auto& item : device.items) {
		auto stream = item.stream;
		if (!stream) return false;
		if (stream == app_->_item->streams[0]) {
			app_->_policy = &item;
			item.cpuid = get_cpu_idx();
			apps[item.index] = app_;
			return true;
		}
	}
	return false;
}

bool MediaPolicy::remove(AppMedia* app_, eDevice dev) {
	auto& item = (device_t::item_t*&)app_->_policy;
	returnIf(true, !item);
	_apps[(uint8_t)dev - 1][item->index] = 0;
	item->cpuid = 0;
	item = 0;
	return false;
}
