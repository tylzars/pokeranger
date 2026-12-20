#include "main/code_0204efa8.h"
#include "main/code_0204f568.h"
#include "main/code_02006e80.h"
#include "main/code_02049e1c.h"
#include "main/code_0204e000.h"
#include "main/code_02020000.h"
#include "main/code_02028000.h"
#include "main/code_02064000.h"
#include "main/code_0204e0a4.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_020b20e8.h"
#include "main/code_02004000.h"
#include "main/code_02004768.h"
#include "main/code_02007bc4.h"
#include "main/code_02007818.h"
#include "main/code_0204e954.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02028da8.h"
#include "main/code_02001afc.h"

#pragma thumb off

// non-matching: regs, order: from +0x70 on, a mov r4, #0 sits before the strb at +0xaf9 where this has none, and the
// byte stores that follow use shifted registers; the constructor call on mUnk_1b38 gets r1 from the leftover add r1
// value, not a mov
UnkStruct_02049e1c::UnkStruct_02049e1c(Unk0204efa8A *a)
    : UnkStruct_020519cc(a, 0, 0x2e, 14, a->mUnk_20 != 0 ? 0xfc00 : 0x1c800) {
    s32 d;
    s32 e;
    s32 f;
    mUnk_1aec = 0;
    mUnk_1af2 = 0;
    mUnk_1af8 = 0;
    mUnk_1af9 = a->mUnk_2c;
    mUnk_1afa = 0;
    mUnk_1afc = 0;
    mUnk_1afd = 0;
    mUnk_1afe = 0;
    mUnk_1aff = a->mUnk_21;
    mUnk_1b00 = 0;
    mUnk_1b01 = 1;
    mUnk_1b02 = a->mUnk_22;
    mUnk_1b03 = a->mUnk_23;
    mUnk_1b04 = 0;
    mUnk_1b05 = 0;
    mUnk_1b06 = 0;
    mUnk_1b07 = a->mUnk_25 == 0;
    mUnk_1b08 = a->mUnk_26 == 0;
    mUnk_1b09 = a->mUnk_2a == 0;
    mUnk_1b0a = a->mUnk_2b;
    mUnk_1b0b = a->mUnk_2d;
    mUnk_1b0c = a->mUnk_29;
    mUnk_1b0d = 0;
    mUnk_1b0e = 0;
    mUnk_1b0f = 0;
    mUnk_1b10 = 0;
    mUnk_1b11 = 0;
    mUnk_1b12 = 0;
    mUnk_1b13 = 0;
    mUnk_1b14 = a->mUnk_1c;
    mUnk_1b18 = a->mUnk_1c;
    mUnk_1b1c = 0;
    mUnk_1b20 = 0;
    mUnk_1b22 = 0;
    mUnk_1b23 = 0;
    mUnk_1b24 = 0;
    mUnk_1b2c = 0;
    mUnk_1b2d = 0;
    mUnk_1b2e = 0;
    mUnk_1b2f = 0;
    mUnk_1b30 = 0;
    mUnk_1b34 = 0;
    new (mUnk_1b38) UnkStruct_020b7ac8();
    mUnk_1b48 = 0;
    mUnk_1b4c = 0;
    mUnk_1b50 = 0;
    mUnk_1b54 = 0;
    mUnk_1b58 = 0;
    mUnk_1b5c = 0;
    mUnk_1b60 = 0;
    mUnk_1b64 = 0;
    mUnk_1b68 = 0;
    mUnk_1b6c = 0;
    mUnk_1b74 = 0;
    mUnk_1b75 = 0;
    mUnk_1b76 = 0;
    mUnk_1b77 = 0;
    mUnk_1b78 = 0;
    mUnk_1b79 = 0;
    mUnk_1b98 = 0;
    mUnk_1b9c = a->mUnk_18;
    mUnk_1ba4 = 0;
    mUnk_1bac = 0;
    mUnk_1bb4 = 0;
    mUnk_1bb8 = 0;
    mUnk_1bc0 = 0;
    mUnk_1bc4 = 0;
    Unk02049e1cC *q = mUnk_1bc8;
    do {
        q->mUnk_00.mUnk_00 = 0;
        q++;
    } while (q != &mUnk_1bc8[8]);
    Unk02049e1cD *q2 = mUnk_1c48;
    do {
        q2->mUnk_00.mUnk_00 = 0;
        q2++;
    } while (q2 != &mUnk_1c48[8]);
    mUnk_1ca8 = 0;
    mUnk_1cb0 = -1;
    mUnk_1cb4 = 0;
    mUnk_1fbc = 0;
    mUnk_2024 = 0;
    mUnk_1bbc = func_020200e8(data_020f18c8);
    if (mUnk_1b03 != 0) {
        mUnk_1b48 = new UnkStruct_02028da8;
    }
    vfunc_8();
    mUnk_1b88 = mUnk_1a04.x;
    mUnk_1b8c = mUnk_1a04.y;
    mUnk_1b90 = mUnk_1a04.z;
    mUnk_1af0 = a->mUnk_14;
    if (a->mUnk_28 != 0) {
        func_0204fb34(this, 1, 0, 0xffff);
    }
    if (a->mUnk_27 != 0) {
        func_0204fad4(this, 1, 0, 0xffff);
    }
    if (a->mUnk_2c == 0) {
        s32 h = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_14] * 0x9f0 + 0x60d4);
        mUnk_19e8 = func_0204ea54();
        mUnk_19e8->mUnk_1010 = h;
        mUnk_19e8->mUnk_4da8 = a->mUnk_24;
        for (d = 0; d < 8; d++) {
            func_02007830(&mUnk_1bc8[d].mUnk_00, 0);
            mUnk_1bc8[d].mUnk_08 = 0;
            mUnk_1bc8[d].mUnk_0a = 0;
            mUnk_1bc8[d].mUnk_0c = 0;
            mUnk_1bc8[d].mUnk_0d = 0;
            mUnk_1bc8[d].mUnk_0e = 0;
        }
        if (a->mUnk_2e != 0) {
            Vec3 v = mUnk_19ec;
            v.x += 0x11000;
            v.z += 0xc800;
            for (e = 0; e < a->mUnk_2e; e++) {
                Unk02040018S s;
                Unk02003260A *p;
                s.mUnk_00 = a->mUnk_34[e].mUnk_00;
                s.mUnk_04 = 2;
                s.mUnk_08 = a->mUnk_34[e].mUnk_04;
                s.mUnk_0c.x = v.x + a->mUnk_34[e].mUnk_08;
                s.mUnk_0c.y = v.y + a->mUnk_34[e].mUnk_0c;
                s.mUnk_0c.z = v.z + a->mUnk_34[e].mUnk_10;
                s.mUnk_18 = a->mUnk_34[e].mUnk_14;
                s.mUnk_24 = 0;
                s.mUnk_26 = -1;
                s.mUnk_28 = mUnk_1af0;
                s.mUnk_2c = 0;
                s.mUnk_2a = 0;
                p = func_020038b0(data_020f1884);
                if (p != 0) {
                    p = func_0202d20c(p, &s, (Unk02040018E *) this);
                }
                func_02004a24((UnkStruct_02007bc4 *) p);
                func_02007830(&mUnk_1bc8[e].mUnk_00, p);
                mUnk_1bc8[e].mUnk_08 = a->mUnk_34[e].mUnk_18;
                mUnk_1bc8[e].mUnk_0a = a->mUnk_34[e].mUnk_1a;
                mUnk_1bc8[e].mUnk_0c = a->mUnk_34[e].mUnk_1c;
                mUnk_1bc8[e].mUnk_0d = 0;
                mUnk_1bc8[e].mUnk_0e = 0;
            }
        }
        func_020648bc(mUnk_19b0.mUnk_0024.mUnk_04, data_020e6ee8);
    }
    {
        Vec3 w = {0, 0, 0};
        mUnk_1cb8 = a->mUnk_30;
        for (f = 0; f < mUnk_1cb8; f++) {
            mUnk_1cbc[f].mUnk_00 = (UnkStruct_020346f0 *) func_0204e954(this, a->mUnk_134[f].mUnk_00, &w, 0);
            mUnk_1cbc[f].mUnk_04.x = w.x;
            mUnk_1cbc[f].mUnk_04.y = w.y;
            mUnk_1cbc[f].mUnk_04.z = w.z;
            mUnk_1cbc[f].mUnk_10 = a->mUnk_134[f].mUnk_06;
            mUnk_1cbc[f].mUnk_12 = a->mUnk_134[f].mUnk_04;
            mUnk_1cbc[f].mUnk_14 = a->mUnk_134[f].mUnk_00;
        }
    }
    func_0204e0a4(this);
}
