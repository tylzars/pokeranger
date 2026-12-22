#include "code_020c7ce8.h"
#include "code_020c6014.h"
#include "code_020c6950.h"

void (*data_020f6c0c)(struct Unk020b4998 *a);
struct Unk020f6c14 *data_020f6c14;
s32 OSi_UserExceptionHandlerArg;
UnkExContext OSi_ExContext;

typedef struct Unk027c3000 {
    /* 000 */ u8 pad_000[0xfdc];
    /* fdc */ u32 mUnk_fdc;
} Unk027c3000;

typedef struct Unk020f6c14 Unk020f6c14;
void OSi_ExceptionHandler(void);

void func_020c7d04(void) {
    u32 v = *HW_EXCP_VECTOR_MAIN;
    Unk027c3000 *p = (Unk027c3000 *) 0x027c3000;

    if (v >= 0x2600000 && v < 0x2800000) {
        data_020f6c14 = (Unk020f6c14 *) v;
    } else {
        data_020f6c14 = 0;
    }
    if (data_020f6c14 == 0 || (OS_GetConsoleType() & 0x40000000) == 0) {
        *HW_EXCP_VECTOR_MAIN = (u32) OSi_ExceptionHandler;
        p->mUnk_fdc = (u32) OSi_ExceptionHandler;
    }
    data_020f6c0c = 0;
}

void func_020c7ce8(void (*a)(struct Unk020b4998 *), s32 b) {
    data_020f6c0c = a;
    OSi_UserExceptionHandlerArg = b;
}
