#include "MediaManager.h"
#include "SmfLayout.h"
#include "SmfDef.gbl.h"
#include "SmfICS.mmgr.h"
#include "smf_stream_api.h"
#include "smf_debug_ext.h"

using namespace smf;
using namespace smf::mmgr;
using namespace smf::msg;

static void ProcessMessage(smf_stream_message_t* msg) {
	//dbgMmgrPXL("[%02x]%02x", msg->msgid, msg->stream);
	returnIfErrC0(!msg);
	auto mmgr = (MediaManager*)msg->priv;
	returnIfErrC0(!mmgr);
	auto app = mmgr->Find(msg->stream, msg->seqno);
	//returnIfWarnCS0(!app, "[%02x]%02x,%02x", msg->msgid, msg->stream, msg->seqno);
	if (app) {
		app->SendMessage(msg->msgid, msg->stream, msg->data_size, msg->data);
	}
}

bool MediaManager::init(IMsgService* svc, bool enable) {
	if (enable) {
		return smf_stream_register(SMF_STREAM_MESSAGE_CALLBACK_3, &ProcessMessage, this);
	}
	else {
		return smf_stream_register(SMF_STREAM_MESSAGE_CALLBACK_3, 0, 0);
	}
}

bool MediaManager::Send(SmfMsg_t* msg) const {
	msg->seqno = svc()->SeqNO();
	return svc()->Process(msg) == Result::True;
}

Result MediaManager::Process(smf_msg_t* msg) {
	switch ((eMsg)msg->cmd) {
	case eMsg::focus:return (Result)MsgFocus(msg);
	case eMsg::focusResponse:return Result::True;
	case eMsg::policy:return (Result)MsgPolicy(msg);
	case eMsg::policyResponse:return Result::True;
	default:return Result::Other;
	}
}

bool MediaManager::MsgFocus(smf_msg_t*msg) {
	auto scene = (eScene)msg->svcid;
	auto request = msg->flags;
	return request ? _focus.Request(scene) : _focus.Release(scene);
}

bool MediaManager::MsgFocus(AppMedia*app, bool request) {
	smf_msg_t msg;
	memset(&msg, 0, sizeof(msg));
	msg.cmd = (uint16_t)eMsg::focus;
	msg.size = sizeof(msg);
	msg.svcid = (uint8_t)app->_scene;
	msg.flags = request;
	auto cpuid = CpuID();
	auto ids = _mmgr->cpuids;
	for (auto id = 1; id < 8; id++) {
		if ((ids & (1u << id)) && (id != cpuid)) {
			msg.cpudst = id;
			Send(&msg);
		}
	}
	return true;
}

bool MediaManager::MsgPolicy(smf_msg_t* msg) {
	auto dev = msg->svcid >> 4;
	auto index = msg->svcid & 0x0f;
	auto start = msg->flags;
	auto& device = _policy._devices[dev - 1];
	auto& item = device.items[index];
	return start
		? _policy.startStream(device, item, (eDevice)dev)
		: _policy.stopStream(device, item, (eDevice)dev);
}

bool MediaManager::MsgPolicy(uint8_t cpuid, eDevice dev, uint8_t index, bool start) {
	smf_msg_t msg;
	memset(&msg, 0, sizeof(msg));
	msg.cmd = (uint16_t)eMsg::policy;
	msg.size = sizeof(msg);
	msg.svcid = ((uint8_t)dev << 4) | index;
	msg.flags = start;
	msg.cpudst = cpuid;
	return Send(&msg);
}
