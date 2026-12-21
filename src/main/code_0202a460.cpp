#include "main/code_0202a460.h"
#include "main/code_02002274.h"
#include "main/code_02029640.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"
#include "main/code_0202acd0.h"
#include "main/code_0201dba4.h"

#pragma thumb off

void func_0202a938(Unk020295fc *a) {
    Unk020295fc *p;
    Unk020295fc **q;

    p = a->mUnk_48;
    if (p != 0) {
        p->mUnk_44 = a->mUnk_44;
    } else {
        q = func_0202aa98(a);
        if (*q == a) {
            *q = a->mUnk_44;
        } else {
            q = func_0202aa78(a);
            if (*q == a) {
                *q = a->mUnk_44;
            }
        }
    }
    p = a->mUnk_44;
    if (p != 0) {
        p->mUnk_48 = a->mUnk_48;
        return;
    }
    q = func_0202aa58(a);
    if (*q == a) {
        *q = a->mUnk_48;
        return;
    }
    q = func_0202aa40(a);
    if (*q == a) {
        *q = a->mUnk_48;
    }
}

Unk020295fc::Unk020295fc(u32 a) {
    Unk020295fc **p;
    Unk020295fc **q;

    mUnk_2d = 0;
    func_02002274(&mUnk_34);
    func_020295fc(this);
    mUnk_28 = a;
    p = func_0202aa98(this);
    q = func_0202aa58(this);
    if (mUnk_28 & 0x800) {
        func_0202a9d0(this, p, q);
    } else {
        func_0202aa08(this, p, q);
    }
}

Unk020295fc::Unk020295fc(Unk020295fc &a) {
    s32 t[4];
    s32 c;
    Unk020295fc **p;
    Unk020295fc **q;

    mUnk_2d = 0;
    func_02002274(&mUnk_34);
    mUnk_04 = a.mUnk_04;
    mUnk_08 = a.mUnk_08;
    mUnk_0c = a.mUnk_0c;
    mUnk_10 = a.mUnk_10;
    mUnk_14 = a.mUnk_14;
    mUnk_18 = a.mUnk_18;
    mUnk_1c = a.mUnk_1c;
    mUnk_20 = a.mUnk_20;
    mUnk_24 = a.mUnk_24;
    if (a.mUnk_24 != 0 || a.mUnk_20 != 0) {
        mUnk_28 |= 0x10;
        a.mUnk_28 |= 0x10;
    }
    mUnk_28 = a.mUnk_28;
    mUnk_2a = a.mUnk_2a;
    if (a.mUnk_2b == -1) {
        mUnk_2b = -1;
    } else {
        func_0202acd0(&func_0202ac08(this)->mUnk_08[a.mUnk_2b], t);
        func_0202967c(this, t);
    }
    mUnk_2c = a.mUnk_2c;
    mUnk_2e = a.mUnk_2e;
    mUnk_30 = a.mUnk_30;
    mUnk_34 = a.mUnk_34;
    c = mUnk_1c != 0 && (mUnk_28 & 1) == 0;
    if (c) {
        p = func_0202aa78(this);
        q = func_0202aa40(this);
    } else {
        p = func_0202aa98(this);
        q = func_0202aa58(this);
    }
    if (mUnk_28 & 0x800) {
        func_0202a9d0(this, p, q);
    } else {
        func_0202aa08(this, p, q);
    }
}
