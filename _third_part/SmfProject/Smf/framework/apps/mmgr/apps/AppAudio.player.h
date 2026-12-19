#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class AudioPlayer : public AppMedia {
			public:
				AudioPlayer();
			protected:
				virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(prepare_t*)override;
			};
		}
	}
}
