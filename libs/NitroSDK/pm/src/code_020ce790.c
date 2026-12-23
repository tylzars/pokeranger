#include "code_020ce790.h"
#include "code_020ce7cc.h"
#include "code_020ceb20.h"

u32 ReadRegister(u16 a, u16 *b) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_ReadRegisterAsync(a, b, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}
