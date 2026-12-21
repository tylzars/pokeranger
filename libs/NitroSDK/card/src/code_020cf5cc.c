#include "code_020cf5cc.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020c6418(u16 *queue);
extern CARDiCommon gAccessState;
extern s32 data_020f8a24;

void func_020cf658(u32 a) {
    data_020f8a24 = a;
}

u32 func_020cf5fc(void) {
    CARDiCommon *const b = &gAccessState;
    u32 a;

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
