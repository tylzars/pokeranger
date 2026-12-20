#include "main/code_02053a20.h"
#include "main/code_02007818.h"
#include "main/code_02053dd0.h"
#include "main/code_020b132c.h"
#include "main/code_02017a30.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b494c.h"

#pragma thumb on

static inline void func_02053d2c_inline(Vec3 *a, Vec3 *b) {
    Vec3 u;
    u.x = b->x;
    u.y = b->y;
    u.z = b->z;
    func_020b144c(a, &u);
}

void UnkStruct_02053f40::func_02053d2c(UnkStruct_020519cc *a) {
    Vec3 w = func_02053dd0((u8 *) this, (Unk02003260C *) a);
    w.x &= 0xfffffe00;
    w.z &= 0xfffffe00;
    s32 t = mUnk_88;
    if (t != 0x1000) {
        w.x -= t << 4;
        w.z += t * 12;
    } else {
        w.x -= 0x10000;
        w.z += 0xc7d0;
    }
    Vec3 q = w;
    q.y += 0x100000;
    q.z += 0x100000;
    func_020b49e0(this, &q);
    func_02053d2c_inline(&mUnk_10, &w);
}

// non-matching: regs: in the first case the pointer to +0x10 is r3 and the element pointer stays r0; here the element
// pointer is r1 and the +0x10 pointer r0
void UnkStruct_02053f40::func_02053c00() {
    if (mUnk_60 == 0) {
        return;
    }
    s32 x;
    s32 y;
    s32 z;
    switch (mUnk_a4) {
        case 1: {
            Unk02017a30 *p = &data_020f18ac->mUnk_60dc[mUnk_a8];
            Vec3 *q = &p->mUnk_10;
            x = p->mUnk_10.x;
            y = q->y;
            z = q->z;
            break;
        }
        case 2:
            x = mUnk_a8;
            y = mUnk_ac;
            z = mUnk_b0;
            break;
        case 3: {
            Vec3 *p = (Vec3 *) mUnk_a8;
            x = p->x;
            y = p->y;
            z = p->z;
            break;
        }
        case 4:
            if (func_02007818(&mUnk_b4) != 0) {
                Vec3 *p = func_020077c8(&mUnk_b4);
                x = p->x;
                y = p->y;
                z = p->z;
            } else {
                x = mUnk_64;
                y = mUnk_68;
                z = mUnk_6c;
            }
            break;
    }
    if (mUnk_8c < mUnk_90) {
        Vec3 a;
        a.x = x;
        a.y = y;
        a.z = z;
        mUnk_8c = mUnk_8c + 1;
        s32 t = (mUnk_8c << 12) / mUnk_90;
        Vec3 b;
        b.x = mUnk_70;
        b.y = mUnk_74;
        b.z = mUnk_78;
        func_020b141c(&a, &b);
        func_020b13b4(&a, t);
        Vec3 c;
        c.x = mUnk_70;
        c.y = mUnk_74;
        c.z = mUnk_78;
        func_020b1434(&a, &c);
        x = a.x;
        y = a.y;
        z = a.z;
    } else {
        mUnk_90 = 0;
        mUnk_8c = mUnk_90;
    }
    mUnk_64 = x;
    mUnk_68 = y;
    mUnk_6c = z;
}

// non-matching: size: the movs r3, #0 for the store at +0x38 comes before the ldr of 0x20000 and r3 is kept until that
// store; here the zero is loaded into r0 just before the store; 4 bytes larger
s32 UnkStruct_02053f40::func_02053b5c(UnkStruct_020519cc *a) {
    if (mUnk_60 == 0) {
        return 0;
    }
    s32 b = 0x11750;
    s32 c = 0x7d0;
    s32 d = 0;
    s32 e = 0x20000;
    s32 t = mUnk_88;
    if (t != 0x1000) {
        b = MUL_FIXED12_ROUNDED(t, 0x11750);
        c = MUL_FIXED12_ROUNDED(t, 0x7d0);
        e = MUL_FIXED12_ROUNDED(t, 0x20000);
    }
    mUnk_40 = 2;
    mUnk_30 = b;
    mUnk_34 = c;
    mUnk_38 = d;
    mUnk_3c = e;
    func_02053d2c(a);
    return func_v0();
}

void UnkStruct_02053f40::func_02053b44() {
    if (mUnk_60 != 0) {
        func_v1();
    }
}

void UnkStruct_02053f40::func_02053b28(s32 a) {
    func_02053a64(data_020f18ac->mUnk_56e4, a);
}

void UnkStruct_02053f40::func_02053adc(Vec3 *a, s32 b) {
    mUnk_a4 = 2;
    mUnk_a8 = a->x;
    mUnk_ac = a->y;
    mUnk_b0 = a->z;
    mUnk_70 = mUnk_64;
    mUnk_74 = mUnk_68;
    mUnk_78 = mUnk_6c;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053aa0(s32 a, s32 b) {
    mUnk_a4 = 3;
    mUnk_a8 = a;
    mUnk_70 = mUnk_64;
    mUnk_74 = mUnk_68;
    mUnk_78 = mUnk_6c;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053a64(s32 a, s32 b) {
    mUnk_a4 = 1;
    mUnk_a8 = a;
    mUnk_70 = mUnk_64;
    mUnk_74 = mUnk_68;
    mUnk_78 = mUnk_6c;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053a20(Unk02003260A *a, s32 b) {
    mUnk_a4 = 4;
    func_02007830(&mUnk_b4, a);
    mUnk_70 = mUnk_64;
    mUnk_74 = mUnk_68;
    mUnk_78 = mUnk_6c;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}
