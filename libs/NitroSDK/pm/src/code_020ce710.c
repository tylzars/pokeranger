#include "code_020ce710.h"
#include "power_management_commands.h"
#include "code_020ceb20.h"

extern PMiWork PMi_Work;

u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_SendPxiData((registerAddr & 0xff) | 0x02006400);
    PMi_SendPxiData((data & 0xffff) | 0x01010000);
    return 0;
}
