#include "main/code_0207890c.h"
#include "main/code_020b20b0.h"
#include "main/code_02029f5c.h"
#include "main/code_02074ad4.h"
#include "main/code_0208cc4c.h"
#include "main/code_0202c408.h"
#include "main/code_0207018c.h"
#include "main/code_020701d0.h"
#include "main/code_020701e4.h"
#include "main/code_02065c30.h"
#include "main/code_0206b4ac.h"
#include "main/code_02029ee4.h"
#include "main/code_02070808.h"
#include "main/code_02079d88.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0201dba4.h"
#include "main/code_020147d4.h"

#pragma thumb on

UnkStruct_0207890c::~UnkStruct_0207890c() {
    if (mUnk_04 != 0) {
        delete (Unk0207890cB *) mUnk_04;
    }
    if (mUnk_08 != 0) {
        func_020b20b0(mUnk_08);
    }
}

UnkStruct_0207890c::UnkStruct_0207890c(s16 a, s16 b)
    : mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_0e(a), mUnk_10(b), mUnk_12(0), mUnk_14(0), mUnk_16(0), mUnk_18(0),
      mUnk_1a(0) {}

void UnkStruct_0207e554::func_020789b4() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    s32 c;
    s32 d;
    s32 e;
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        u32 b = v.mUnk_00;
        s32 i;
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_7144[i], 1);
        }
        if (mUnk_81a5 == 0 && b != 0) {
            c = func_0208cc4c(this, data_020f398c->mUnk_00[b].mUnk_00->mUnk_2c->mUnk_08);
            d = func_0202c408(data_020f398c, b);
            if (c != -1) {
                if (func_02079fbc(a) == 1) {
                    e = 0;
                    for (i = 0; i < d; i++) {
                        func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
                        func_0202a148(mUnk_7144[i], c);
                        func_02029f5c(mUnk_7144[i], e);
                    }
                }
            }
        }
        mUnk_81af = 1;
    } else {
        mUnk_81af = 0;
    }
}

enum Unk02078ac0A { Unk02078ac0A_0 };

void UnkStruct_0207e554::func_02078ac0() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    Unk02078ac0A g = (Unk02078ac0A) v.mUnk_00;
    u16 c = v.mUnk_02;
    if (g != 0 && (func_0207a018(a) != 0 || func_02079fbc(a) != 0)) {
        if (c == 213) {
            func_02070318(data_020f4724, mUnk_81ac);
            mUnk_81ac = mUnk_81ac + 1;
            if (mUnk_81ac == 4) {
                mUnk_81ac = 0;
            }
        } else {
            func_02070578(data_020f4724, c, 0);
        }
    } else {
        func_0207018c(data_020f4724, 1);
    }
}

void UnkStruct_0207e554::func_02078b74() {
    s32 i;
    u16 a;
    if (mUnk_81af != 0) {
        if (mUnk_81a5 == 0) {
            for (i = 0; i < 3; i++) {
                func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f10(mUnk_7144[i], i * 40 + 144 - mUnk_8194, 72);
        }
    }
    a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        func_020701d0(data_020f4724, (v.mUnk_0a + 67 - mUnk_8194) & 0x1ff, v.mUnk_0c + 112);
    } else {
        Unk0207e554B v = mUnk_7150.mUnk_08[a];
        func_020701d0(data_020f4724, (v.mUnk_04 + 63 - mUnk_8194) & 0x1ff, v.mUnk_06 + 106);
    }
}

void UnkStruct_0207e554::func_02078c98(u8 a) {
    if (mUnk_81a6 == 0) {
        mUnk_81a6 = a;
        mUnk_7168.mUnk_0e4c = 4;
        mUnk_7168.mUnk_0e50 = 4;
        mUnk_7168.mUnk_0e52 = 0;
        func_02065ccc(data_020f458c, 16);
    }
}

void UnkStruct_0207e554::func_02078cdc() {
    switch (mUnk_81a6) {
        case 1:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 3;
                func_02079dd8();
            }
            break;
        case 4:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 5;
            }
            break;
        case 3:
            func_02079d88();
            func_020789b4();
            func_02078ac0();
            mUnk_81a6 = 2;
            mUnk_7168.mUnk_0e4c = 3;
            mUnk_7168.mUnk_0e50 = 4;
            mUnk_7168.mUnk_0e52 = 0;
            func_02065c30(data_020f458c, 16);
            break;
        case 2:
            mUnk_8194 -= 64;
            if (mUnk_8194 < 0) {
                mUnk_8194 = 0;
                mUnk_81a6 = 0;
                mUnk_81ae = 0;
            }
            break;
        case 5:
            break;
    }
    func_020b66c8(data_020f5008, 128, mUnk_8194 & 0x1ff, 0);
}
