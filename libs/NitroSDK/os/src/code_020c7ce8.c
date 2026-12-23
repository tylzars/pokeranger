#include "code_020c7ce8.h"
#include "code_020c6014.h"
#include "code_020c6950.h"

void (*gUserExceptionHandler)(struct ExceptionContext *a);
struct Unk020f6c14 *gDebugExceptionVector;
s32 OSi_UserExceptionHandlerArg;
UnkExContext OSi_ExContext;

typedef struct Unk027c3000 {
    /* 000 */ u8 pad_000[0xfdc];
    /* fdc */ u32 mUnk_fdc;
} Unk027c3000;

typedef struct Unk020f6c14 Unk020f6c14;
void OSi_ExceptionHandler(void);

void InitException(void) {
    u32 v = *HW_EXCP_VECTOR_MAIN;
    Unk027c3000 *p = (Unk027c3000 *) 0x027c3000;

    if (v >= 0x2600000 && v < 0x2800000) {
        gDebugExceptionVector = (Unk020f6c14 *) v;
    } else {
        gDebugExceptionVector = 0;
    }
    if (gDebugExceptionVector == 0 || (OS_GetConsoleType() & 0x40000000) == 0) {
        *HW_EXCP_VECTOR_MAIN = (u32) OSi_ExceptionHandler;
        p->mUnk_fdc = (u32) OSi_ExceptionHandler;
    }
    gUserExceptionHandler = 0;
}

void SetUserExceptionHandler(void (*a)(struct ExceptionContext *), s32 b) {
    gUserExceptionHandler = a;
    OSi_UserExceptionHandlerArg = b;
}
