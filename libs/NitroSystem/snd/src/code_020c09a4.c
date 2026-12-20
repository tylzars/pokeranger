#include "code_020c09a4.h"
#include "code_020bd650.h"
#include "code_020c0930.h"
#include "code_020c1378.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c6f30.h"
#include "code_020bf8c4.h"
#include "code_020c0380.h"

extern Unk020c6f30 data_020f62f8;

void func_020c09a4(NNSSndStrmPlayer *a) {
    func_020c6ea4(&data_020f62f8);
    if (data_020f5ab0 != 0) {
        func_020c6ea4(&data_020f5ab0->mUnk_498);
    }
    if (a->mPlayFlag) {
        NNS_SndStrmStop(&a->mStream);
    }
    if (a->mActiveFlag) {
        a->mUnk_168(a);
    }
    func_020c0930(a);
    func_020c6e34(&data_020f62f8);
    if (data_020f5ab0 != 0) {
        func_020c6e34(&data_020f5ab0->mUnk_498);
    }
}

void func_020c0a48(NNSSndStrmPlayer *a, s32 b) {
    if (!a->mPlayFlag) {
        func_020c09a4(a);
        return;
    }
    if (b == 0) {
        func_020c09a4(a);
        return;
    }
    NNSi_SndFaderSet(&a->mFader, 0, b);
    a->mFadeOutFlag = 1;
    a->mPrio = 0;
}
