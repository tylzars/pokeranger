#include "code_020ce564.h"
#include "code_020ce5a0.h"
#include "code_020ceb20.h"

u32 SetBackLight(u32 target, u32 powerSwitch) {
    u32 result;
    u32 sendResult;

    sendResult = PM_SetBackLightAsync(target, powerSwitch, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}
