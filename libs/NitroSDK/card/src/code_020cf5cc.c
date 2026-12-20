#include "code_020cf5cc.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020c6418(u16 *queue);
extern CARDiCommon gAccessState;
extern s32 data_020f8a24;

void func_020cf658(u32 a) {
    data_020f8a24 = a;
}

// non-matching: size: 4 bytes larger; mov r1, r4 before the first flag load vs no mov; the gAccessState address and the
// +0xdc address: r4 and r6 vs r6 and r4
u32 func_020cf5fc(void) {
    u32 a;
    CARDiCommon *b;

    b = &gAccessState;
    a = OS_DisableInterrupts();
    while ((b->mFlag & 4) != 0) {
        func_020c6418(&b->mBusyQ);
    }
    OS_RestoreInterrupts(a);
    return b->mCmd->mUnk_00 == 0 ? 1 : 0;
}

u32 func_020cf5e0(void) {
    return gAccessState.mFlag != 0 ? 1 : 0;
}

u32 func_020cf5cc(void) {
    return gAccessState.mCmd->mUnk_00;
}
