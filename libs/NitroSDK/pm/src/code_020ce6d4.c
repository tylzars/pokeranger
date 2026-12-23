#include "code_020ce6d4.h"
#include "code_020ce710.h"
#include "code_020ceb20.h"

u32 WriteRegister(u16 registerAddr, u16 data) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_WriteRegisterAsync(registerAddr, data, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}
