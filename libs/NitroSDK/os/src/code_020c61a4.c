#include "code_020c61a4.h"
#include "code_020c6258.h"
#include "code_020c677c.h"
#include "main/unk_c_types.h"

extern OSThread data_020f69f0;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

s32 func_020c61a4(OSThread *a, u32 b) {
    OSThread *p = data_020f699c.mUnk_0c;
    OSThread *q = 0;
    u32 s = OS_DisableInterrupts();

    while (p != 0 && p != a) {
        q = p;
        p = p->mNext;
    }
    if (p == 0 || p == &data_020f69f0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    if (p->mPriority != b) {
        if (q == 0) {
            data_020f699c.mUnk_0c = a->mNext;
        } else {
            q->mNext = a->mNext;
        }
        a->mPriority = b;
        func_020c67c4(a);
        func_020c6258();
    }
    OS_RestoreInterrupts(s);
    return 1;
}
