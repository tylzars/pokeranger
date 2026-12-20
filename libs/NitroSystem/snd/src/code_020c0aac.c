#include "code_020c0aac.h"
#include "code_020c0d88.h"
#include "code_020bf9e8.h"
#include "code_020c0d4c.h"
#include "code_020c08f0.h"
#include "code_020c08a8.h"
#include "code_020bd750.h"
#include "code_020bd60c.h"
#include "code_020c0380.h"
#include "sound_fader_init.h"
#include "code_020c1378.h"

BOOL func_020c0aac(NNSSndStrmPlayer **a, Unk020c0aac *b, s32 c, s32 d, s32 e, u32 f,
                   void (*g)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f), s32 h,
                   BOOL (*i)(s32 a, u32 *b, u32 *c, void *d), void *j) {
    NNSSndStrmPlayer *p;
    s32 k;
    s32 m;

    p = func_020c0d88(a, c, d);
    if (p == 0) {
        return 0;
    }
    func_020bfa68(p, b->mUnk_00);
    if (!p->mUnk_15c(p, b->mUnk_00)) {
        func_020c0d4c(p);
        return 0;
    }
    p->mUnk_158 = p->mUnk_c0 * f / 1000;
    if (p->mUnk_158 != 0 && p->mUnk_bc == 2) {
        p->mUnk_10c_4 = 1;
    } else {
        p->mUnk_10c_4 = 0;
    }
    p->mFinishCounter = 4;
    p->mUnk_10c_5 = 0;
    p->mPlayFlag = 0;
    p->mPrepareFlag = 0;
    p->mStartFlag = 0;
    p->mFadeOutFlag = 0;
    p->mCommandCount = 0;
    p->mUnk_130 = g;
    p->mUnk_134 = h;
    p->mUnk_138 = i;
    p->mUnk_13c = j;
    p->mUnk_140 = e;
    p->mVolume = 0;
    p->mInitVolume = b->mUnk_04;
    NNSi_SndFaderInit(&p->mFader);
    NNSi_SndFaderSet(&p->mFader, 0x7f00, 1);
    switch (p->mUnk_bc) {
        case 0:
            k = 0;
            break;
        case 1:
        case 2:
            k = 1;
            break;
    }
    m = p->mUnk_be;
    if (b->mUnk_07 & 1) {
        m = 2;
    }
    if (m > p->mUnk_120) {
        m = p->mUnk_120;
    }
    p->mUnk_10c_6 = m == 1;
    if (!func_020c08f0(p, m, p->mUnk_122)) {
        p->mUnk_160(p);
        func_020c0d4c(p);
        return 0;
    }
    if (!func_020bd750(&p->mStream, k, p->mUnk_128, p->mUnk_12c * m / p->mUnk_120, p->mUnk_c2, 4,
                       (NNSSndStrmCallback) func_020c04e4, p)) {
        func_020c08a8(p);
        p->mUnk_160(p);
        func_020c0d4c(p);
        return 0;
    }
    if (m == 2) {
        func_020bd60c(&p->mStream, 0, 0);
        func_020bd60c(&p->mStream, 1, 0x7f);
    }
    return 1;
}
