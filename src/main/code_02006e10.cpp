#include "main/code_02006e10.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"

#pragma thumb off

inline Unk02007048::Unk02007048(Unk02007048B *b) {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
    func_020070c8(this, b);
}

Unk02007048 *func_02006e10(Unk02006e80 *a, Unk02007048B *b) {
    Unk02007048 *p = func_02006e80(a);
    if (p != 0) {
        new (p) Unk02007048(b);
        return p;
    }
    return 0;
}
