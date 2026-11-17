// cFE headers have no C++ linkage guards.
extern "C" {
#include "cfe.h"
}

#include <numeric>

#include "etl/vector.h"

namespace {

enum EventId : uint16 {
    kStartupEid = 1,
    kHeartbeatEid = 2,
};

constexpr uint32 kHeartbeatPeriodSeconds = 10;

}  // namespace

// ES looks up the entry point by its unmangled name from the startup script.
extern "C" void MINIMAL_APP_Main(void)
{
    uint32 run_status = CFE_ES_RunStatus_APP_RUN;

    CFE_EVS_Register(nullptr, 0, CFE_EVS_EventFilter_BINARY);

    // Fixed capacity, storage is inside the object. No heap involved.
    etl::vector<int, 8> values{1, 2, 3, 4};
    values.push_back(5);
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    CFE_EVS_SendEvent(kStartupEid, CFE_EVS_EventType_INFORMATION,
                      "MINIMAL_APP started (C++), %u of %u values used, sum: %d",
                      static_cast<unsigned>(values.size()), static_cast<unsigned>(values.capacity()), sum);

    uint32 seconds = 0;
    while (CFE_ES_RunLoop(&run_status)) {
        OS_TaskDelay(1000);
        ++seconds;
        if (seconds % kHeartbeatPeriodSeconds == 0) {
            CFE_EVS_SendEvent(kHeartbeatEid, CFE_EVS_EventType_INFORMATION,
                              "MINIMAL_APP alive for %lu s", static_cast<unsigned long>(seconds));
        }
    }

    CFE_ES_ExitApp(run_status);
}
