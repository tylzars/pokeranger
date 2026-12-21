#include "main/code_02047210.h"
#include "main/code_0204fd08.h"
#include "main/code_02058ebc.h"
#include "main/code_0200db4c.h"
#include "main/code_02026f58.h"
#include "main/code_02007818.h"
#include "main/code_02006e80.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"

#pragma thumb off

// non-matching: size, frame: 0x118 vs 0x120; the ldrb at +0x54 into r2 vs into ip; the strb at +0x64 vs +0x5c;
// no b and mov pair after the ldrb at +0xa8 vs a b and a mov
Unk0204efa8A func_020479ac(s16 a, UnkStruct_020519cc *b, Vec3 *c) {
    Unk0204efa8A r;
    r.mUnk_00 = 2;
    if (c != 0) {
        r.mUnk_00 = func_0204fd08(b, func_02057c68(c));
    }
    s32 t = 1;
    s32 u = 0;
    r.mUnk_08 = 1;
    r.mUnk_0c = 0;
    r.mUnk_0d = 0;
    u8 g = b->mUnk_1a2b;
    r.mUnk_0f = g;
    r.mUnk_20 = 1;
    r.mUnk_1c = 0;
    if (g != 0) {
        t = 0;
    }
    r.mUnk_21 = 0;
    r.mUnk_22 = 0;
    r.mUnk_23 = 0;
    r.mUnk_24 = 0;
    r.mUnk_28 = b->mUnk_1a2d;
    r.mUnk_27 = b->mUnk_1a2e;
    if (t != 0) {
        s32 v;
        if (b->mUnk_1a68 != 0) {
            v = b->mUnk_1a68->mUnk_16 != 0;
        } else {
            v = 0;
        }
        if (v == 0) {
            u = 1;
        }
    }
    r.mUnk_29 = u;
    r.mUnk_2e = 0;
    r.mUnk_30 = 0;
    r.mUnk_14 = a;
    r.mUnk_25 = 1;
    r.mUnk_26 = t;
    r.mUnk_2a = 1;
    r.mUnk_2b = 0;
    r.mUnk_18 = 0;
    r.mUnk_2c = 0;
    r.mUnk_2d = 1;
    return r;
}

void func_02047960(Unk02003260F *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        UnkStruct_020519cc *p = (UnkStruct_020519cc *) a->mUnk_6f1c[i];
        if (p != 0 && p->mUnk_19e4 != 0) {
            func_02058ebc(p->mUnk_19e4, (Unk02040018E *) p, 1);
        }
    }
}

s32 func_0204790c(Unk02003260F *a, s32 b, s32 c) {
    if ((u32) (*(s32 *) data_020f18b8 - 0x101f) <= 7) {
        return 1;
    }
    return a->mUnk_6f38[b].mUnk_1e == a->mUnk_6f38[c].mUnk_1e;
}

void func_02047900(Unk02003260F *a, u8 *b) {
    *(u32 *) (b + 0xcb8) = a->mUnk_04.mUnk_04;
}

Unk02003260C *func_02047814(Unk02003260F *a, Unk0204efa8A *b, Unk020519ccB *c) {
    s32 i;
    if (b->mUnk_0c != 0) {
        for (i = 0; i < 4; i++) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            if (p != 0) {
                enum Unk02047814A { Unk02047814A_0 };
                Unk02047814A g = (Unk02047814A) p->mUnk_08;
                if (b->mUnk_00 == g) {
                    p->mUnk_1a32++;
                    return a->mUnk_6f1c[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == 0) {
            a->mUnk_6f1c[i] = (Unk02003260C *) new UnkStruct_020519cc(b, c, 0x1c, 10, 0x7000);
            return a->mUnk_6f1c[i];
        }
    }
    return 0;
}

Unk02003260C *func_0204774c(Unk02003260F *a, Unk0204efa8A *b) {
    s32 i;
    if (b->mUnk_0c != 0) {
        for (i = 0; i < 4; i++) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            if (p != 0) {
                enum Unk0204774cA { Unk0204774cA_0 };
                Unk0204774cA g = (Unk0204774cA) p->mUnk_08;
                if (b->mUnk_00 == g) {
                    p->mUnk_1a32++;
                    return a->mUnk_6f1c[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == 0) {
            a->mUnk_6f1c[i] = (Unk02003260C *) new UnkStruct_02049e1c(b);
            return a->mUnk_6f1c[i];
        }
    }
    return 0;
}

void func_020476d4(Unk02003260F *a, Unk02003260C *b) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == b) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            p->mUnk_1a32--;
            if (p->mUnk_1a32 == 0) {
                a->mUnk_6f1c[i] = 0;
                if (b != 0) {
                    b->vfunc_04();
                }
            }
            break;
        }
    }
}

s32 func_0204769c(Unk02003260F *a, s32 b, UnkStruct_020519cc *c) {
    if (c != 0 && c->mUnk_1a2b != 0) {
        return 0xe100d;
    }
    return *(s32 *) ((u8 *) a->mUnk_6f38 + b * 0x5c + 0x2c);
}

void UnkStruct_020519cc::func_02047644(Vec3 *a) {
    mUnk_1a10 = *a;
    VEC_Add(&mUnk_1a10, &mUnk_19ec, &mUnk_1a04);
}

Vec3 *UnkStruct_020519cc::func_02047634() {
    return &mUnk_1a04;
}

void UnkStruct_020519cc::func_020475dc(Vec3 *a) {
    mUnk_1a04 = *a;
    VEC_Subtract(&mUnk_1a04, &mUnk_19ec, &mUnk_1a10);
}

s32 UnkStruct_020519cc::func_020475d4() {
    return 0;
}

s32 UnkStruct_020519cc::func_020475a4(UnkStruct_02053f40 *a, s32 b) {
    if (mUnk_1ae0 == 0) {
        return 0;
    }
    return mUnk_1ae0->func_v9(a, b);
}

s32 UnkStruct_02049e1c::func_0204758c() {
    return mUnk_1b0f == 0;
}

s32 UnkStruct_02049e1c::func_02047574() {
    return mUnk_1b0e == 0;
}

s32 UnkStruct_02049e1c::func_0204755c() {
    return mUnk_1b0d == 0;
}

void UnkStruct_02049e1c::func_02047548() {
    func_02026f78(mUnk_19e8);
}

void UnkStruct_02049e1c::func_02047534(u8 a) {
    mUnk_19e8->mUnk_e2ac = a;
}

Unk02003260A *UnkStruct_02049e1c::func_020474f4(s32 a) {
    if (func_02007818(&mUnk_1bc8[a])) {
        return mUnk_1bc8[a].mUnk_00.mUnk_00;
    }
    return 0;
}

s32 *UnkStruct_02049e1c::func_020474e4() {
    return &mUnk_1b4c;
}

s64 UnkStruct_02049e1c::func_020474cc() {
    return mUnk_19e8->mUnk_4db4;
}

void UnkStruct_02049e1c::func_020474c0(u8 a) {
    mUnk_1b03 = a;
}

void UnkStruct_02049e1c::func_020474b4(u8 a) {
    mUnk_1b02 = a;
}

u16 UnkStruct_02049e1c::func_020474a8() {
    return mUnk_1b34;
}

void UnkStruct_02049e1c::func_02047490(s32 a) {
    mUnk_1b07 = a == 0;
}

void UnkStruct_02049e1c::func_02047480() {
    mUnk_1b04 = 1;
}

void UnkStruct_02049e1c::func_02047474(u8 a) {
    mUnk_1afd = a;
}

s32 UnkStruct_02049e1c::func_02047434() {
    if (vfunc_25()) {
        if (vfunc_30() == 0) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_02049e1c::func_02047420(s32 a) {
    mUnk_1b18 = a;
    mUnk_1b14 = mUnk_1b18;
}

s32 UnkStruct_02049e1c::func_020473e4() {
    if (vfunc_25()) {
        if (mUnk_1aff == 0) {
            return mUnk_1b18;
        }
    }
    return 0x14996ff;
}

s32 UnkStruct_02049e1c::func_020473d8() {
    return mUnk_1b18;
}

s32 UnkStruct_02049e1c::func_020473b0() {
    if (vfunc_25()) {
        return mUnk_1b14;
    }
    return 0;
}

void UnkStruct_02049e1c::func_020473a4(u8 a) {
    mUnk_1aff = a;
}

void UnkStruct_02049e1c::func_02047398(u8 a) {
    mUnk_1b00 = a;
}

s32 UnkStruct_02049e1c::func_0204737c() {
    return mUnk_1b14 != -1;
}

s32 *UnkStruct_02049e1c::func_0204736c() {
    return &mUnk_1b88;
}

s32 UnkStruct_020519cc::func_02047364() {
    return 0;
}
s32 UnkStruct_020519cc::func_0204735c() {
    return 0;
}
void UnkStruct_020519cc::func_02047358() {}
s32 UnkStruct_020519cc::func_02047350() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047348() {
    return 0;
}
void UnkStruct_020519cc::func_02047344() {}
s32 UnkStruct_020519cc::func_0204733c() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047334() {
    return 1;
}
void UnkStruct_020519cc::func_02047330() {}
void UnkStruct_020519cc::func_0204732c() {}
s32 UnkStruct_020519cc::func_02047324() {
    return 0;
}
s64 UnkStruct_020519cc::func_02047318() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047310() {
    return 0;
}
void UnkStruct_020519cc::func_0204730c() {}
s32 UnkStruct_020519cc::func_02047304() {
    return 0;
}
void UnkStruct_020519cc::func_02047300() {}
s32 UnkStruct_020519cc::func_020472f8() {
    return 0;
}
s32 UnkStruct_020519cc::func_020472f0() {
    return 0;
}
s32 UnkStruct_020519cc::func_020472e8() {
    return 0;
}
void UnkStruct_020519cc::func_020472e4() {}
s32 UnkStruct_020519cc::func_020472dc() {
    return 0;
}
void UnkStruct_020519cc::func_020472d8() {}
s32 UnkStruct_020519cc::func_020472d0() {
    return 0;
}
void UnkStruct_020519cc::func_020472cc() {}
void UnkStruct_020519cc::func_020472c8() {}
void UnkStruct_020519cc::func_020472c4() {}
void UnkStruct_020519cc::func_020472c0() {}
void UnkStruct_020519cc::func_020472bc() {}
void UnkStruct_020519cc::func_020472b8() {}
void UnkStruct_020519cc::func_020472b4() {}
void UnkStruct_020519cc::func_020472b0() {}
s32 UnkStruct_020519cc::func_020472a8() {
    return 0;
}
s32 UnkStruct_020519cc::func_020472a0() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047298() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047290() {
    return 0;
}
void UnkStruct_020519cc::func_0204728c() {}
void UnkStruct_020519cc::func_02047288() {}
void UnkStruct_020519cc::func_02047284() {}
s32 UnkStruct_020519cc::func_0204727c() {
    return 0;
}
void UnkStruct_020519cc::func_02047278() {}
s32 UnkStruct_020519cc::func_02047270() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047268() {
    return 0;
}
void UnkStruct_020519cc::func_02047264() {}
void UnkStruct_020519cc::func_02047260() {}
s32 UnkStruct_020519cc::func_02047258() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047250() {
    return 0;
}
s32 UnkStruct_020519cc::func_02047248() {
    return 0;
}
void UnkStruct_020519cc::func_02047244() {}
s32 UnkStruct_020519cc::func_0204723c() {
    return 0;
}
void UnkStruct_020519cc::func_02047238() {}
void UnkStruct_020519cc::func_02047234() {}

Vec3 *UnkStruct_020519cc::func_02047218() {
    return vfunc_15();
}

s32 UnkStruct_020519cc::func_02047210() {
    return 0;
}
