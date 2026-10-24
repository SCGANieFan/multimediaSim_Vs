#pragma once
#include "AppMedia.h"
namespace smf {
	namespace mmgr {
		namespace app {
			class AudioA2dpShm : public AppMedia {
			public:
				AudioA2dpShm();
				virtual ~AudioA2dpShm();
			protected:
				void* _shm = 0;
				bool _started = false;
			protected:
				virtual bool init()override;
				//virtual bool prepare(const char*)override;
				//virtual bool prepare(prepare_t*)override;
				//virtual bool start()override;
				virtual bool stop()override;
				virtual bool processMessage(message_t* msg)override;
			public:
				virtual bool Push(smf_frame_t* frame)override;
				virtual bool Pull(smf_frame_t* frame)override;
			};
		}
	}
}
