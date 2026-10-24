#pragma once
#include "SmfBase.h"
#include "MediaDefine.h"

namespace smf {
	namespace mmgr {
		class MediaPolicy {
		protected:
			friend class AppMedia;
			friend class MediaManager;
			using device_t = ics_policy_t;
		public:
			MediaPolicy(MediaManager*);
		protected:
			MediaManager* _svc = 0;
			device_t* _devices;
			AppMedia* _apps[4][7];
			uint8_t _item_cnts[4];
		protected:
			uint64_t getName64(uint8_t stream);
		public:
			bool add(AppMedia* app, eDevice);
			bool remove(AppMedia* app, eDevice dev);
		protected:
			bool startStream(device_t& , device_t::item_t& item, eDevice dev);
			bool stopStream(device_t& , device_t::item_t& item, eDevice dev);
		public:
			bool Request(AppMedia*);
			bool Request(eDevice);
			bool Request(eDevice*, int c);
			bool Release(AppMedia*);
			bool Release(eDevice);
			bool Release(eDevice*, int c);
		public:
			bool Config(const char* script);
		public:
			bool Enable(eDevice, const char* type, bool only = true);
			bool Disable(eDevice, const char* type);
		public:
			bool SetVolume(eDevice,uint32_t);
			bool SetMute(eDevice,bool);
		};
	}
}