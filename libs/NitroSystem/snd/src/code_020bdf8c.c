#include "code_020bdf8c.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

void *func_020bdf8c(s32 a) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cD *d = p->mUnk_88;
    Unk020f5a6cD *d2;
    u32 o = d->mUnk_24;
    Unk020f5a6cE *t = o == 0 ? 0 : PTR_AT(Unk020f5a6cE, d, o);

    if (t == 0) {
        return 0;
    }
    if (a < 0) {
        return 0;
    }
    if (a >= t->mUnk_00) {
        return 0;
    }
    o = t->mUnk_04[a];
    d2 = p->mUnk_88;
    return o == 0 ? 0 : PTR_AT(void, d2, o);
}
