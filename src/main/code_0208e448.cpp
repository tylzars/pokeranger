#include "main/code_0208e160.h"
#include "main/code_0208f8c8.h"
#include "main/code_0207107c.h"
#include "main/code_0207dae0.h"
#include "main/code_0208cca4.h"
#include "main/code_02073eb8.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a140.h"
#include "main/code_0202a088.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fdcc.h"
#include "main/code_020b20b0.h"

#pragma thumb on

void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d) {
    a->mUnk_6c = b;
    a->mUnk_70 = c;
    a->mUnk_72 = d;
}

void func_0208e458(CursorObjBase *a) {
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
}

void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e) {
    a->mUnk_74 = b;
    a->mUnk_76 = c;
    a->mUnk_78 = e;
    a->mUnk_7b = 1;
    if (d != 0) {
        a->mUnk_7a = d;
        a->mUnk_7c = 1;
    } else {
        a->mUnk_7c = 0;
    }
}

void CursorObjBase::vfunc_08() {
    s16 b;
    s16 c;
    s32 d;
    s32 e;
    TouchObj::vfunc_08();
    if (mUnk_7c == 1) {
        if (mUnk_7a != 0) {
            mUnk_7a--;
            if (mUnk_7a == 0) {
                mUnk_7c = 0;
            }
        } else {
            mUnk_7c = 0;
        }
    } else if (mUnk_7b == 1) {
        b = func_02029ef4(this);
        c = func_02029eec(this);
        if (mUnk_74 != b || mUnk_76 != c) {
            if (mUnk_74 > b) {
                b = b + mUnk_78;
                if (mUnk_74 < b) {
                    b = mUnk_74;
                }
            } else if (mUnk_74 < b) {
                b = b - mUnk_78;
                if (mUnk_74 > b) {
                    b = mUnk_74;
                }
            }
            if (mUnk_76 > c) {
                c = c + mUnk_78;
                if (mUnk_76 < c) {
                    c = mUnk_76;
                }
            } else if (mUnk_76 < c) {
                c = c - mUnk_78;
                if (mUnk_76 > c) {
                    c = mUnk_76;
                }
            }
            func_02029f10(this, b, c);
            if (mUnk_74 == b && mUnk_76 == c) {
                mUnk_7b = 0;
            }
        } else {
            mUnk_7b = 0;
        }
    }
    if (mUnk_6c != 0) {
        d = func_02029ef4(this);
        e = func_02029eec(this);
        func_02029f10(mUnk_6c, mUnk_70 + d, mUnk_72 + e);
    }
}

CursorObjBase *func_0208e5cc(CursorObjBase *a, CursorObjBase *b) {
    func_0208fec8(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = b->mUnk_6c;
    a->mUnk_70 = b->mUnk_70;
    a->mUnk_72 = b->mUnk_72;
    a->mUnk_74 = b->mUnk_74;
    a->mUnk_76 = b->mUnk_76;
    a->mUnk_78 = b->mUnk_78;
    a->mUnk_7a = b->mUnk_7a;
    a->mUnk_7b = b->mUnk_7b;
    a->mUnk_7c = b->mUnk_7c;
    return a;
}

CursorObjBase *func_0208e640(CursorObjBase *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g) {
    func_0208ff78(a, b, c, d, e, f, g);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    a->mUnk_70 = 0;
    a->mUnk_72 = 0;
    a->mUnk_74 = 0;
    a->mUnk_76 = 0;
    a->mUnk_78 = 0;
    a->mUnk_7a = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

CursorObjBase *func_0208e698(CursorObjBase *a, s32 b) {
    func_02090068(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    a->mUnk_70 = 0;
    a->mUnk_72 = 0;
    a->mUnk_74 = 0;
    a->mUnk_76 = 0;
    a->mUnk_78 = 0;
    a->mUnk_7a = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c) {
    a->mUnk_0e54 = b;
    a->mUnk_0e56 = c;
}
