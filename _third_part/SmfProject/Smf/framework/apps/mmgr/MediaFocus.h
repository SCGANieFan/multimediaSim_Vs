#pragma once
#include "SmfBase.h"
#include "MediaDefine.h"

namespace smf {
	namespace mmgr {
		class MediaManager;
		class AppMedia;
		class MediaFocus{
		protected:
			friend class AppMedia;
			friend class MediaManager;
			using config_t = ics_focus_t;
		public:
			MediaFocus(MediaManager*svc);
		protected:
			MediaManager* _svc = 0;
			config_t* _cfg;
			uint8_t (*_ops)[10];
			uint8_t _idx = 0;
		protected:
			bool Request(AppMedia*);
			bool Request(eScene);
			bool Release(AppMedia*);
			bool Release(eScene);
		public:
			bool Config(const char* script);
			bool SetTypeVolume(eScene, uint32_t);
		public:
			eScene Convert(const char*)const;
		};
	}
}