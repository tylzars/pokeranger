#pragma once

#include "types.h"
#include "power_management_commands.h"
#include "code_020ce710.h"

// One per register number 0 to 3: where a register read puts the reply byte.
typedef struct PMData16 {
    // Cleared when a read is requested and set to 1 when its reply arrives; nothing reads it.
    /* 00 */ u16 mFlag;
    /* 02 */ u8 mUnk_02[2];
    // Where the reply byte is stored; 0 when the caller gave none.
    /* 04 */ u16 *mBuffer;
} PMData16;

#ifdef __cplusplus
extern "C" {
#endif

u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg);
u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg);
s32 PMi_SendSleepStart(u32 trigger, u16 keyIntrData);

#ifdef __cplusplus
}
#endif
