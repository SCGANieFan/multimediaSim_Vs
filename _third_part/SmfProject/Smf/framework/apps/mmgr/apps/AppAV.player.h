#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class AVPlayer : public AppMedia {
			public:
				AVPlayer();
				//virtual ~AVPlayer();				
			protected:
				virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(struct smf_media_prepare_t*)override;
				//virtual bool start()override;
			};
		}
	}
}