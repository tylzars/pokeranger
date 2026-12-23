#include "code_020ce6d4.h"
#include "code_020ce710.h"
#include "code_020ceb20.h"

u32 WriteRegister(u16 a, u16 b) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_WriteRegisterAsync(a, b, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}
