#include "code_020c6344.h"
#include "main/unk_c_types.h"

OSThread *func_020c6344(void) {
    OSThread *t;

    for (t = data_020f699c.mUnk_0c; t != 0 && t->mState != 1; t = t->mNext) {
    }
    return t;
}
