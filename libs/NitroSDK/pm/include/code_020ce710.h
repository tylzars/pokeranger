#pragma once

#include "types.h"
#include "power_management_commands.h"

typedef struct PMiWork {
    // Nonzero while a command is in flight.
    /* 00 */ volatile s32 mLock;
    // Called once with the reply result when the command finishes; 0 when there is none.
    /* 04 */ PMCallback mCallback;
    // Second argument of mCallback.
    /* 08 */ void *mCallbackArg;
    // Where the reply byte of the get-LED-pattern command (0x67) is stored.
    /* 0c */ u32 *mWork;
} PMiWork;

#ifdef __cplusplus
extern "C" {
#endif

u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg);

#ifdef __cplusplus
}
#endif
