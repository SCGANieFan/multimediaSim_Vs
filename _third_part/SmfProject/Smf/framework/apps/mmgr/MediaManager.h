#pragma once
#include "IMsgClient.h"
#include "SimpleTable.h"
#include "AppMedia.h"
#include "MediaDefine.h"
#include "MediaFocus.h"
#include "MediaPolicy.h"
#include "smf_frame.h"
#include "mutex.h"

namespace smf {
	namespace mmgr {
		class MediaManager 
			:public msg::IMsgClient
		{
		protected:
			friend class MediaFocus;
			friend class MediaPolicy;
			friend class AppMedia;
			friend class Locker;
		protected:
			using Base = Object;
			using item_t = ics_manager_t;
		public:
			MediaManager();
			virtual ~MediaManager();
		protected:
			mutex _mtx;
			AppMedia* _apps[16];
			MediaPolicy _policy{ this };
			MediaFocus _focus{ this };
			item_t* _items = 0;
			uint8_t _itemC = 0;
			uint8_t _itemM = 0;
			//SimpleTableC<item_t,16> _items;
			SimpleTableC<new_cb,16> _news;
			message_cb _cbmsg = 0;
			void* _cbmsgpriv = 0;
			ics_mmgr_t *_mmgr = 0;
		protected:
			item_t* ItemGet(const char* hash);
			item_t* ItemLast();
			bool ItemAppend();
		public:
			AppMedia* Find(uint8_t id, uint8_t seqNO = 0xff)const;
			bool Foreach(process_cb cb, void* priv);
			bool ForeachScene(const char* scene, process_cb cb, void* priv);
			bool ForeachType(const char* type, process_cb cb, void* priv);
			bool SendMessage(message_t* msg);
			bool SendMessage(uint8_t msg);
		protected:
			virtual char* print(char* ptr, char* end) const override;
			virtual bool set(uint32_t, void*)override;
			virtual bool init(msg::IMsgService* svc, bool enable) override;
			virtual bool Send(SmfMsg_t* msg) const override;
			virtual Result Process(smf_msg_t*) override;
		protected:
			bool Request(AppMedia*);
			bool Release(AppMedia*);
			bool MsgFocus(smf_msg_t*);
			bool MsgFocus(AppMedia*, bool request);
			bool MsgPolicy(smf_msg_t*);
			bool MsgPolicy(uint8_t cpuid, eDevice, uint8_t index, bool start);
		protected:
			bool ConfigItems(const char* script);
			bool Init();
		public:
			bool Register(message_cb,void*);
			AppMedia* Create(open_t* param);
			bool Destroy(AppMedia*);
			AppMedia* operator[](int idx) const { return _apps[idx]; }
			AppMedia*& operator[](int idx) { return _apps[idx]; }
		public:
			MediaPolicy& Policy() { return _policy; }
			MediaFocus& Focus() { return _focus; }
		public:
			static bool Register(const char* type, new_cb cb);
			template<class T>
			static bool Register(const char* type) {
				return Register(type, AppMedia::Create<T>);
			}
		};
	}
}