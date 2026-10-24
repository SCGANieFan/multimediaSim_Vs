#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class AudioVad : public AppMedia {
			public:
				AudioVad();
				//virtual ~AudioVad();
			protected:
				//virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(struct smf_media_prepare_t*)override;
				//virtual bool start()override;
				//virtual bool stop()override;
				virtual bool processMessage(message_t* msg)override;
			};
		}
	}
}