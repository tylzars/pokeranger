#include "code_020ce790.h"
#include "code_020ce7cc.h"
#include "code_020ceb20.h"

u32 ReadRegister(u16 registerAddr, u16 *buffer) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_ReadRegisterAsync(registerAddr, buffer, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}
