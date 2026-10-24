#if 0
#pragma once
#include "AppMedia.h"
#include "kfifo.h"
// #include "ShmFifo.h"
namespace smf {
	namespace mmgr {
		namespace app {
			class AudioA2dp : public AppMedia {
			public:
				AudioA2dp();
				virtual ~AudioA2dp();
			protected:
				const char* _media = 0;
				const char* _fifo = 0;
				// ShmFifo* _shm = 0;
				struct kfifo* _kfifo = 0;
				void* _kfifo_buffer = 0;
			protected:
				virtual bool init()override;
				virtual bool prepare(const char*)override;
				virtual bool prepare(prepare_t*)override;
				//virtual bool start()override;
				//virtual bool stop()override;
				virtual bool processMessage(message_t* msg)override;
			public:
				virtual bool Push(smf_frame_t* frame)override;
				virtual bool Pull(smf_frame_t* frame)override;
				void* GetFifo()const { return (void*)_kfifo; }
				void SetFifo(void* fifo){ _kfifo = (struct kfifo*)fifo; }
			protected:
				bool createShm();
			protected:
				bool smf_media_kfifo_init(void);
				bool smf_media_kfifo_deinit(void);
				bool smf_media_kfifo_data_pull(void* buffer, uint32_t len);
				bool smf_media_kfifo_data_push(void* buffer, uint32_t len);
				uint32_t smf_media_kfifo_data_peek(void* buffer, uint32_t len);
				uint32_t smf_media_kfifo_data_size(void);
				uint32_t smf_media_kfifo_data_free_size(void);
			};
		}
	}
}
#endif