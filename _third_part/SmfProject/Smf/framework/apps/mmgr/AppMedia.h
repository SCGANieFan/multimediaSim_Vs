#pragma once
#include "SmfBase.h"
#include "MediaDefine.h"
#include "smf_common.h"
#include "smf_frame.h"
#include "smf_error.h"

namespace smf {
	namespace mmgr {
		class AppMedia :public api::SmfBase {
		public:
			AppMedia();
			virtual ~AppMedia();
		protected:
			friend class MediaPolicy;
			friend class MediaFocus;
			friend class MediaManager;
			using item_t = ics_manager_t;
		protected:
			uint32_t _typeHash = 0;
			uint32_t _hash = 0;
			uint32_t _flags = 0;
			char _type[32];
			mutable smf_error_t _error{ 0 };
		protected:
			MediaManager* _svc = 0;
			AppMedia** _papp = 0;
			item_t* _item = 0;
		protected:
			eDevice _devices[4];
			eStatus _status = eStatus::null;
			eScene _scene = eScene::Unknown;
			//id
			uint8_t _id = 0;
			uint8_t _idc = 0;
			//ids
			uint8_t _ids[eIDMax];
			uint8_t _idsBak[eIDMax];
			uint8_t _idsNO[eIDMax];
			//msg
			uint8_t _startResponseIndex = 0;
			uint8_t _stopResponseIndex = 0;
			bool _eos = false;
			bool _mute = false;
			//
			void* _policy = 0;
			//
			message_cb _message = 0;
			void* _messagePriv = 0;
			//
			uint16_t _timeout_get = 100;
			uint16_t _timeout_start = 0;
			char _params[256];
			//
			smf_meta_info_t* _meta = 0;
			uint32_t _volume = 32768;
		protected:
			//bool ids_add(uint8_t id);
			//bool ids_remove(uint8_t id);
			void ids_copy(uint8_t* ids);
			bool ids_clear();
			bool ids_start_0(uint8_t id, const char* param);
			bool ids_start(uint8_t begin, uint8_t end, const char* param, bool ismain = true);
			bool ids_start(uint8_t stream, const char* param, bool ismain = true);
			bool ids_stop(uint8_t id);
			bool ids_stop(uint8_t* ids, uint8_t c);
			bool ids_stop();
			bool ids_has(const uint8_t* ids, uint8_t id, uint8_t seqno) const;
		protected:
			bool request();
			bool release();
		//protected:
			//virtual bool processMessage(smf_message_t* msg)override;
			//virtual bool set(uint32_t keys, void* vals)override;
		protected:
			virtual bool init() { return true; }
			virtual bool processMessage(message_t* msg);
			virtual bool prepare(prepare_t* param);
			virtual bool prepare(const char* param);
			virtual bool start();
			virtual bool stop();
		protected:
			bool prepareParams(prepare_t* param);
			bool prepareParams(const char* param);
			bool prepareParams(prepare_t* param, const char* fmt, ...);
			bool prepareParams(const char* param, const char* fmt, ...);
			bool prepareAppend(const char* param);
		public:
			void Timeout(uint16_t timeout_get, uint16_t timeout_start) { _timeout_get = timeout_get; _timeout_start = timeout_start;}
			void Register(message_cb cb, void* priv = 0) { _message = cb; _messagePriv = priv; }
			void Scene(eScene scene) { _scene = scene; }
		public:
			bool Has(uint8_t id, uint8_t seqNO = 0xff) const;
			bool PrepareAppend(const char* params);
			bool Prepare(const char* params);
			bool Prepare(prepare_t* params);
			bool Start();
			bool Stop();
			bool Pause();
			bool Resume();
			bool Set(uint32_t set_id, const char* param);
			bool Set(uint32_t set_id, const void* param, uint32_t size);
			bool Get(uint32_t get_id, void* buff, uint32_t max);
			bool Get(uint32_t get_id, smf_cb_data callback, void* priv);
			bool Set32(uint32_t set_id, uint32_t param);
			bool Get32(uint32_t get_id, uint32_t& param);
			virtual bool Push(smf_frame_t* frame);
			virtual bool Pull(smf_frame_t* frame);
			bool Status(eStatus& sts);
			const char* Type()const { return _type; }
			uint32_t Type32()const { return _hash; }
			uint32_t Flags()const { return _flags; }
			bool Check(uint32_t mask)const { return _flags & mask; }
		public:
			bool SendMessage(message_t* msg);
			bool SendMessage(uint8_t msg,uint8_t stream = 0,uint8_t size = 0,void* data = 0);
		public://demuxer
			bool Seek(uint32_t timepoint);
			bool Position(uint32_t&)const;
			bool Progress(const smf_progress_t*&)const;
			bool Meta(const smf_meta_info_t*&)const;
		public://audio
			uint32_t Volume() const { return _volume; }
			bool Volume(uint32_t volume, int idx = 0);
			bool VolumeReduce(bool reduce, int idx = 0);
			bool Mute() const { return _mute; }
			bool Mute(bool mute, int idx = 0);
			bool MuteForce(bool force, int idx = 0);
		public:
			smf_error_t& Error() const { return (smf_error_t&)_error; }
			void dbgErrProcess(const char* file, unsigned line, unsigned error)const;
		public:
			char* print(char* ptr, char* end) const;
		protected:
			template<class T>
			static AppMedia* Create() {
				return (AppMedia*)new T();
			}
		};		
	}
}