#include "ov001/code_020fa974_ov001.h"
#include "main/code_020a410c.h"
#include "main/code_020a5c54.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "ov001/code_020fac00_ov001.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"
#include "code_020c39b8.h"
#include "code_020c5094.h"
#include "code_020c1f28.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_020b46d8.h"
#include "code_020c4954.h"
#include "main/code_020b46fc.h"
#include "main/code_02003260.h"
#include "main/code_0201e754.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_020b27dc.h"
#include "main/code_020aef18.h"
#include "main/code_02001418.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_020b44a0.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_020d93b4.h"

#pragma thumb on

void Unk020fab80::func_ov001_020fabd4(s32 b, Unk020fab80B c) {
    void *p = ::operator new(b);
    if (p == 0) {
        func_020d35ac(data_020ef56c, "Memory allocation failure");
        func_020d2c84();
    }
    mUnk_00 = p;
    mUnk_08 = b;
}

void Unk020fab80::func_ov001_020fab80(s32 b) {
    if (b != 0) {
        Unk020fab80B v;
        Unk020fab80B w;
        func_ov001_020fabd4(b, *(Unk020fab80B *) __clear(&v, 1));
        __clear(&w, 1);
        func_020d342c((u8 *) mUnk_00 + mUnk_04, 0, b);
        mUnk_04 += b;
    }
}

Unk020fab80 *Unk020fab80::func_ov001_020fab58() {
    s32 b = mUnk_04;
    s32 c;
    __clear(&c, 1);
    mUnk_04 -= b;
    if (mUnk_00 != 0) {
        ::operator delete(mUnk_00);
    }
    return this;
}

s32 State2::func_v2() {
    mUnk_04++;
    if (mUnk_04 == 270) {
        func_020201cc(data_020f18c8, 30);
        func_020201a8(data_020f18c8, 30);
    }
    return mUnk_04 > 300;
}

s32 State1::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if (mUnk_04 > 120 && ((mUnk_04 / 30) & 1)) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (mUnk_04 > 90 && (mUnk_04 > 0xe10 || data_020f1874->mUnk_10 != 0)) {
            mUnk_08 = 1;
            func_020201a8(data_020f18c8, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 State0::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if ((mUnk_04 / 30) & 1) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (data_020f1874->mUnk_10 != 0) {
            mUnk_08 = 1;
            func_020201a8(data_020f18c8, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

inline State2::~State2() {}

inline State1::~State1() {}

inline State0::~State0() {}

#pragma thumb off
