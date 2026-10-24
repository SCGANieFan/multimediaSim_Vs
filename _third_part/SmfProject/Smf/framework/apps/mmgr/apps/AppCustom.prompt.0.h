#pragma once
#include "AppMedia.h"

namespace smf {
	namespace mmgr {
		namespace app {
			class CustomPrompt0 : public AppMedia {
			public:
				CustomPrompt0();
			//protected:
				//virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(prepare_t*)override;
			protected:
				virtual bool start() override;
				virtual bool stop() override;
				virtual bool processMessage(message_t* msg) override;
			protected:
				enum {
					eSrc = 0,
					eSpeaker = 1,
					eMixer = 2,
				};
				uint8_t _idx = 0;
			};
		}
	}
}
