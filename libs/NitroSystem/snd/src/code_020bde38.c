#include "code_020bde38.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

u32 func_020bde38(u32 a) {
    Unk020f5a6cB *p = sCurrent->mUnk_80;

    if (a >= p->mUnk_08) {
        return 0;
    }
    return p->mUnk_0c[a].mUnk_00;
}
