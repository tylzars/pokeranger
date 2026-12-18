#include "code_020c1004.h"
#include "code_020c1090.h"
#include "code_020c10a8.h"
#include "code_020c09a4.h"

extern NNSSndStrmPlayer data_020f6318[4];

BOOL func_020c104c(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e) {
    if (!func_020c10a8(a, b, c, d, e)) {
        return 0;
    }
    func_020c1090(a);
    return 1;
}

void func_020c1004(s32 a) {
    s32 i;
    NNSSndStrmPlayer *p = data_020f6318;

    for (i = 0; i < 4; i++, p++) {
        if (p->mActiveFlag) {
            func_020c0a48(p, a);
        }
    }
}
