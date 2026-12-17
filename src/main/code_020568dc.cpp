#include "main/code_020568dc.h"
#include "main/code_020569d0.h"
#include "main/code_020b20b0.h"

#pragma thumb on

Unk020519ccM *Unk020519ccP::func_020568dc(s32 a) {
    if (mUnk_0350 != 0 && a > 0) {
        return (Unk020519ccM *) (mUnk_0350->mUnk_10 + a);
    }
    return 0;
}

Unk020519ccP::~Unk020519ccP() {
    if (mUnk_034c != 0) {
        func_020b20b0((void *) mUnk_0318);
    }
    if (mUnk_0314 != 0) {
        func_020b20cc(mUnk_0314);
    }
    func_020b20b0(mUnk_0310);
}
