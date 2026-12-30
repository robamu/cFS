#include "controller.hpp"

#include "controller_msgids.h"

namespace controller {

namespace {

namespace event {
enum Id : uint16 {
    Startup = 1,
    Ping = 2,
    LengthError = 3,
    ChecksumError = 4,
    FcnCodeError = 5,
    TransmitError = 6,
};
}  // namespace event

constexpr uint16 PIPE_DEPTH = 10;

// The packet ID and the sequence control field, which are the first four bytes of the packet.
uint32 readTcId(const CFE_MSG_Message_t& message) {
    const auto* raw = reinterpret_cast<const uint8*>(&message);
    return (uint32{raw[0]} << 24) | (uint32{raw[1]} << 16) | (uint32{raw[2]} << 8) | uint32{raw[3]};
}

}  // namespace

CFE_Status_t Controller::init() {
    CFE_Status_t status = CFE_EVS_Register(nullptr, 0, CFE_EVS_EventFilter_BINARY);
    if (status != CFE_SUCCESS) {
        return status;
    }
    status = CFE_MSG_Init(CFE_MSG_PTR(pong_.header), CFE_SB_ValueToMsgId(CONTROLLER_PONG_MID), sizeof(pong_));
    if (status != CFE_SUCCESS) {
        return status;
    }
    status = CFE_SB_CreatePipe(&pipe_, PIPE_DEPTH, "CONTROLLER_CMD");
    if (status != CFE_SUCCESS) {
        return status;
    }
    status = CFE_SB_Subscribe(CFE_SB_ValueToMsgId(CONTROLLER_CMD_MID), pipe_);
    if (status != CFE_SUCCESS) {
        return status;
    }
    CFE_EVS_SendEvent(event::Startup, CFE_EVS_EventType_INFORMATION, "CONTROLLER started");
    return CFE_SUCCESS;
}

void Controller::run(uint32& runStatus) {
    while (CFE_ES_RunLoop(&runStatus)) {
        CFE_SB_Buffer_t* buffer = nullptr;
        const CFE_Status_t status = CFE_SB_ReceiveBuffer(&buffer, pipe_, CFE_SB_PEND_FOREVER);
        if (status == CFE_SUCCESS) {
            handleCommand(buffer->Msg);
        } else {
            CFE_ES_WriteToSysLog("CONTROLLER: pipe read failed, RC = 0x%08X\n", static_cast<unsigned>(status));
            runStatus = CFE_ES_RunStatus_APP_ERROR;
        }
    }
}

void Controller::handleCommand(const CFE_MSG_Message_t& message) {
    // CI_LAB does not verify the checksum.
    bool checksumValid = false;
    CFE_MSG_ValidateChecksum(&message, &checksumValid);
    if (!checksumValid) {
        CFE_EVS_SendEvent(event::ChecksumError, CFE_EVS_EventType_ERROR, "Invalid checksum, TC ID 0x%08X",
                          static_cast<unsigned>(readTcId(message)));
        return;
    }

    CFE_MSG_FcnCode_t fcnCode = 0;
    CFE_MSG_GetFcnCode(&message, &fcnCode);
    switch (fcnCode) {
        case PING_FCN_CODE:
            handlePing(message);
            break;
        default:
            CFE_EVS_SendEvent(event::FcnCodeError, CFE_EVS_EventType_ERROR, "Invalid function code %u",
                              static_cast<unsigned>(fcnCode));
            break;
    }
}

void Controller::handlePing(const CFE_MSG_Message_t& message) {
    CFE_MSG_Size_t size = 0;
    CFE_MSG_GetSize(&message, &size);
    if (size != sizeof(PingCmd)) {
        CFE_EVS_SendEvent(event::LengthError, CFE_EVS_EventType_ERROR, "Invalid ping length %u",
                          static_cast<unsigned>(size));
        return;
    }

    pong_.tcId = readTcId(message);
    CFE_EVS_SendEvent(event::Ping, CFE_EVS_EventType_INFORMATION, "Received ping with TC ID 0x%08X",
                      static_cast<unsigned>(pong_.tcId));

    CFE_SB_TimeStampMsg(CFE_MSG_PTR(pong_.header));
    const CFE_Status_t status = CFE_SB_TransmitMsg(CFE_MSG_PTR(pong_.header), true);
    if (status != CFE_SUCCESS) {
        CFE_EVS_SendEvent(event::TransmitError, CFE_EVS_EventType_ERROR, "Sending pong failed, RC = 0x%08X",
                          static_cast<unsigned>(status));
    }
}

}  // namespace controller

// ES looks up the entry point by its unmangled name from the startup script.
extern "C" void CONTROLLER_Main(void) {
    uint32 runStatus = CFE_ES_RunStatus_APP_RUN;
    controller::Controller controller;

    const CFE_Status_t status = controller.init();
    if (status == CFE_SUCCESS) {
        controller.run(runStatus);
    } else {
        CFE_ES_WriteToSysLog("CONTROLLER: initialization failed, RC = 0x%08X\n", static_cast<unsigned>(status));
        runStatus = CFE_ES_RunStatus_APP_ERROR;
    }

    CFE_ES_ExitApp(runStatus);
}
