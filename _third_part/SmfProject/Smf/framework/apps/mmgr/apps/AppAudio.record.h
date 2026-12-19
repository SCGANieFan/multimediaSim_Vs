#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class AudioRecord : public AppMedia {
			public:
				AudioRecord();
			//protected:
				//virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(prepare_t*)override;
			};
		}
	}
}