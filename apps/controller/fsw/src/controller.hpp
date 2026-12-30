#pragma once

// cFE headers have no C++ linkage guards.
extern "C" {
#include "cfe.h"
}

namespace controller {

constexpr CFE_MSG_FcnCode_t PING_FCN_CODE = 0;

// The messages are sent as raw bytes, so they have to stay plain structs.

struct PingCmd {
    CFE_MSG_CommandHeader_t header;
};

struct PongTlm {
    CFE_MSG_TelemetryHeader_t header;
    // Telecommand which caused this reply.
    uint32 tcId;
};

// System controller.
class Controller {
public:
    CFE_Status_t init();
    // Returns when cFE requests the application to exit.
    void run(uint32& runStatus);

private:
    void handleCommand(const CFE_MSG_Message_t& message);
    void handlePing(const CFE_MSG_Message_t& message);

    CFE_SB_PipeId_t pipe_{};
    PongTlm pong_{};
};

}  // namespace controller
