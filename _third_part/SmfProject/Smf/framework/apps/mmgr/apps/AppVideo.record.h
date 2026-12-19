#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class VideoRecord : public AppMedia{
			public:
				VideoRecord();
			protected:
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(prepare_t*)override;
			};
		}
	}
}