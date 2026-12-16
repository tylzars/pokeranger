#include "code_020c6258.h"
#include "code_020c6344.h"
#include "main/unk_c_types.h"

extern u32 data_020f6998;
u32 OS_GetProcMode(void);
u32 OS_SaveContext(OSThread *thread);
void OS_LoadContext(OSThread *thread);

void func_020c6258(void) {
    OSThread *a;
    OSThread *b;
    Unk020f699c *p = &data_020f699c;

    if (data_020f6998 != 0) {
        return;
    }
    if (p->mUnk_04 != 0 || OS_GetProcMode() == 0x12) {
        p->mUnk_00 = 1;
        return;
    }
    a = data_020f6994->mUnk_00;
    b = func_020c6344();
    if (a == b) {
        return;
    }
    if (b == 0) {
        return;
    }
    if (a->mState != 2) {
        if (OS_SaveContext(a) != 0) {
            return;
        }
    }
    if (data_020f698c != 0) {
        data_020f698c(a, b);
    }
    if (p->mUnk_10 != 0) {
        p->mUnk_10(a, b);
    }
    data_020f699c.mUnk_08 = b;
    OS_LoadContext(b);
}
