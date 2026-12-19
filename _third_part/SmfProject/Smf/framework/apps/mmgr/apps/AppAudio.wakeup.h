#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class AudioWakeup : public AppMedia {
			public:
				AudioWakeup();
			//protected:
				//virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(struct smf_media_start_t*)override;
			};
		}
	}
}