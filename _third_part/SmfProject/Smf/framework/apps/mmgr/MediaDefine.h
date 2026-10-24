#pragma once
#include "smf_common.h"
#include "smf_frame.h"
#include "SmfMsg.def.h"
#include "Locker.h"
struct smf_media_open_t;
struct smf_media_prepare_t;
struct smf_media_message_t;
namespace smf {
	namespace mmgr {
		class MediaManager;
		class MediaFocus;
		class MediaPolicy;
		class AppMedia;
		class AppAudio;
		class AppAudioX;
		class AppVideo;
		class AppVideoX;
		class AppPlayer;
		class AppRecord;
		namespace app {
			class AudioSco;
		}
		enum class eMsg : uint8_t {//no response
			focusResponse = SMF_MSG_MMGR,
			focus,
			policyResponse,
			policy,
		};

		enum eID {
			eIDMax = 4,
		};

		enum class eStatus : uint8_t {
			null = 0,
			ready,
			play,
			pause,
			max
		};
		enum class eScene : uint8_t {
			Unknown = 0,
			Record,
			Wakeup,
			Detect,
			Music,
			Notify,
			Prompt,
			SCO,
			Ring,
			Alarm,
			max
		};
		enum class eOperator : uint8_t {
			Nothing = 0,
			VolumeDown,
			Mute,
			Pause,
			Stop,
			Refuse,
			max
		};
		enum class eDevice : uint8_t {
			null = 0,
			AudioOutput,
			AudioInput,
			VideoOutput,
			VideoInput,
			max
		};
		enum {
			eExecute = 0x40,
			eRecover = 0x50,
		};
		enum {
			eUpStream = 1u<<0,
			eDownStream = 1u<<1,
			eAudio = 1u<<2,
			eVideo = 1u<<3,
			ePolicy = 1u<<4,
			ePlayer = 1u<<5,
			eRecord = 1u<<6,

			eSco = 1u<<15,
			eA2dp = 1u<<16,
			eBle = 1u<<17,

			eStartSelect = 1u<<24,
			eMeta = 1u << 25,
			eReceiveMessage = 1u << 26,
		};
		enum {
			EF_A2dpSink = 1u<<0,
		};

		using open_t = struct smf_media_open_t;
		using prepare_t = struct smf_media_prepare_t;
		using message_t = struct smf_media_message_t;
		typedef bool (*message_cb)(message_t*);
		typedef bool(*frame_cb)(smf_frame_t*);
		typedef AppMedia* (*new_cb)();
		typedef void(*process_cb)(AppMedia* app, void* priv);

		struct ics_manager_t {//12byte
			uint32_t hash;
			uint8_t streams[4];
			const char* pattern;
		};

		struct ics_focus_t {//10*10byte
			uint8_t ops[(uint8_t)eScene::max][(uint8_t)eScene::max];
		};

		struct ics_policy_t {//24byte
			int8_t refs;
			uint8_t rev8;
			struct item_t {
				uint8_t stream;
				bool enable : 1;
				bool start : 1;
				uint8_t index : 3;
				uint8_t cpuid : 3;
			}items[7];

			union {
				uint64_t revs8;
				struct {
					uint16_t volume;
					bool mute : 1;
				}audio;
				struct {
					uint16_t framerate;
				}video;
			};
		};

		typedef struct ics_mmgr_t {
			ics_manager_t manager[32];//12*32
			ics_focus_t focus[1];//10*10
			ics_policy_t policy[4];//24*4
			uint8_t lock;
			uint8_t cpuids;
			uint8_t revs[2];
		}ics_mmgr_t;

		ics_mmgr_t* getics();

		class Locker :smf::Locker {
		public:
			Locker(uint32_t timeout = 0);
		};
	}
}
