#include "main/code_02066774.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02064440.h"
#include "main/code_02064494.h"
#include "main/code_020646b4.h"
#include "main/code_02064478.h"
#include "main/code_0206445c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_01ff8000.h"
#include "main/code_02063c04.h"
#include "main/code_02064420.h"
#include "main/code_02067d10.h"
#include "main/code_02067a20.h"
#include "registers.h"
#include "main/code_02096248.h"

#pragma thumb off

s32 func_02066774() {
    return reg_GX_DISPCNT & 7;
}

void func_02066784(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG3OFS & 0x1ff;
    *b = (reg_G2S_DB_BG3OFS & 0x1ff0000) >> 16;
}

void func_020667c8(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG2OFS & 0x1ff;
    *b = (reg_G2S_DB_BG2OFS & 0x1ff0000) >> 16;
}

void func_0206680c(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG1OFS & 0x1ff;
    *b = (reg_G2S_DB_BG1OFS & 0x1ff0000) >> 16;
}

void func_02066850(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG0OFS & 0x1ff;
    *b = (reg_G2S_DB_BG0OFS & 0x1ff0000) >> 16;
}

void func_02066894(u32 *a, u32 *b) {
    *a = reg_G2_BG3OFS & 0x1ff;
    *b = (reg_G2_BG3OFS & 0x1ff0000) >> 16;
}

void func_020668d8(u32 *a, u32 *b) {
    *a = reg_G2_BG2OFS & 0x1ff;
    *b = (reg_G2_BG2OFS & 0x1ff0000) >> 16;
}

void func_0206691c(u32 *a, u32 *b) {
    *a = reg_G2_BG1OFS & 0x1ff;
    *b = (reg_G2_BG1OFS & 0x1ff0000) >> 16;
}

void func_02066960(u32 *a, u32 *b) {
    *a = reg_G2_BG0OFS & 0x1ff;
    *b = (reg_G2_BG0OFS & 0x1ff0000) >> 16;
}

void func_020669a4(UnkStruct_02066b4c *a) {
    a->mUnk_2b0 = 0;
    a->mUnk_2b5 = 30;
    a->mUnk_2b4 = 0;
}

u8 func_020669bc(UnkStruct_02066b4c *a) {
    return a->mUnk_2b5;
}

s8 func_020669c4(UnkStruct_02066b4c *a) {
    return a->mUnk_2b4;
}

void func_020669d0(UnkStruct_02066b4c *a, s32 b) {
    a->mUnk_2b5 = b;
}

void func_020669d8(UnkStruct_02066b4c *a, s32 b) {
    a->mUnk_2b4 = b;
}

// non-matching: regs: the loads at +0x30 and +0x34 use r2 and r3 swapped; the shift, orr and orr at +0x3c to +0x44 use
// r3, r3, r3 with r2 shifted at +0x44, where r2, r2 and r3 are used
void func_020669e0(UnkStruct_02066b4c *a) {
    if (a->mUnk_2b5 != 0) {
        reg_G3_DIF_AMB = 0x7fffffff;
        reg_G3_SPE_EMI = 0x7fff;
        reg_G3_POLYGON_ATTR = (a->mUnk_2b4 << 24) | 0xc0 | (a->mUnk_2b5 << 16);
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
        a->vfunc_0c();
    }
}

void func_02066a68(UnkStruct_02066b4c *a) {
    if (a->mUnk_2b5 != 0) {
        func_01ff8b04(a);
    }
}

Unk02007048B *func_02066a88(UnkStruct_02066b4c *a, s32 b) {
    return (Unk02007048B *) func_02064400((Unk02064420 *) a->mUnk_2b0, b);
}

Unk02007048B *func_02066a98(UnkStruct_02066b4c *a, char *b) {
    return (Unk02007048B *) func_02064420((Unk02064420 *) a->mUnk_2b0, (u8 *) b);
}

void func_02066aa8(UnkStruct_02066b4c *a, char *b) {
    Unk0206450cB *p = a->mUnk_2b0;
    if (p != 0) {
        Unk0206450c *q = p->mUnk_00;
        func_02064494();
        s32 f = q != 0 && (q->mUnk_52 & 1) != 0;
        if (f != 0) {
            Unk0206450c *r = a->mUnk_2b0->mUnk_00;
            func_02064494();
            if (r == 0) {
                return;
            }
            func_020646b4(r, b);
            return;
        }
        Unk0206450cB *t = a->mUnk_2b0;
        if (t != 0) {
            func_02064440(t);
            func_020b20cc(t);
        }
    }
    Unk0206450cB *n = (Unk0206450cB *) func_020b2118(4);
    if (n != 0) {
        n = func_02064478(n, b);
    }
    a->mUnk_2b0 = n;
}

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

UnkStruct_02066b4c::~UnkStruct_02066b4c() {
    Unk0206450cB *p = mUnk_2b0;
    if (p != 0) {
        if (p != 0) {
            func_02064440(p);
            func_020b20cc(p);
        }
    }
}

UnkStruct_02066b4c::UnkStruct_02066b4c() {
    func_020669a4(this);
}

UnkStruct_02066b4c::UnkStruct_02066b4c(const void *b, s32 c) {
    func_020669a4(this);
    Unk0206450cB *n = (Unk0206450cB *) func_020b2118(4);
    if (n != 0) {
        n = func_0206445c(n, b, c);
    }
    mUnk_2b0 = n;
}

UnkStruct_02066b4c::UnkStruct_02066b4c(char *b) {
    func_020669a4(this);
    func_02066aa8(this, b);
}

UnkStruct_02066e28::~UnkStruct_02066e28() {}

void func_02066e70(Unk020f46b0 *a) {
    for (u32 i = 0; i < 12; i++) {
        if (a->mUnk_0000[i].mUnk_34 != 0) {
            func_02067d10((Unk02068fa4 *) &a->mUnk_0000[i]);
        }
    }
}
