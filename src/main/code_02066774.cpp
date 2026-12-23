#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b62ac.h"
#include "main/code_02064440.h"
#include "main/code_02064494.h"
#include "main/code_020646b4.h"
#include "main/code_02064420.h"
#include "main/code_0206445c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_01ff8000.h"
#include "main/code_02063c04.h"
#include "main/code_02067d10.h"
#include "main/code_02067a20.h"
#include "registers.h"
#include "main/code_02096248.h"

#pragma thumb off

inline Billboard::Billboard() {
    ConstructTextureVram(&mUnk_3c);
    InitPaletteBlend(&mUnk_8c);
    InitAnimPlayer(&mUnk_2a0);
    InitBillboard(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}

EffectBase::EffectBase(char *b) {
    func_020669a4(this);
    func_02066aa8(this, b);
}

EffectBase::EffectBase(const void *b, s32 c) {
    func_020669a4(this);
    CachedDataFileRef *n = (CachedDataFileRef *) ::operator new(4);
    if (n != 0) {
        n = CreateEmptyDataFileRef(n, b, c);
    }
    mUnk_2b0 = n;
}

EffectBase::EffectBase() {
    func_020669a4(this);
}

EffectBase::~EffectBase() {
    CachedDataFileRef *p = mUnk_2b0;
    if (p != 0) {
        if (p != 0) {
            ReleaseDataFileRef(p);
            ::operator delete(p);
        }
    }
}

void func_02066aa8(EffectBase *a, char *b) {
    CachedDataFileRef *p = a->mUnk_2b0;
    if (p != 0) {
        CachedDataFile *q = p->mFile;
        GetDataFileCache();
        s32 f = q != 0 && (q->mFlags & 1) != 0;
        if (f != 0) {
            CachedDataFile *r = a->mUnk_2b0->mFile;
            GetDataFileCache();
            if (r == 0) {
                return;
            }
            ReloadDataFile(r, b);
            return;
        }
        CachedDataFileRef *t = a->mUnk_2b0;
        if (t != 0) {
            ReleaseDataFileRef(t);
            ::operator delete(t);
        }
    }
    CachedDataFileRef *n = (CachedDataFileRef *) ::operator new(4);
    if (n != 0) {
        n = LoadDataFileRef(n, b);
    }
    a->mUnk_2b0 = n;
}

Unk02007048B *func_02066a98(EffectBase *a, char *b) {
    return (Unk02007048B *) FindDataFileRefEntry((Unk02064420 *) a->mUnk_2b0, b);
}

Unk02007048B *func_02066a88(EffectBase *a, s32 b) {
    return (Unk02007048B *) func_02064400((Unk02064420 *) a->mUnk_2b0, b);
}

void func_02066a68(EffectBase *a) {
    if (a->mUnk_2b5 != 0) {
        AdvanceBillboardAnim(a);
    }
}

enum Unk020669e0A {};

static inline void func_020669e0_inline(Unk020669e0A x, Unk020669e0A y) {
    reg_G3_POLYGON_ATTR = (x << 24) | 0xc0 | (y << 16);
}

void func_020669e0(EffectBase *a) {
    if (a->mUnk_2b5 != 0) {
        reg_G3_DIF_AMB = 0x7fffffff;
        reg_G3_SPE_EMI = 0x7fff;
        func_020669e0_inline((Unk020669e0A) a->mUnk_2b4, (Unk020669e0A) a->mUnk_2b5);
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
        a->vfunc_0c();
    }
}

void func_020669d8(EffectBase *a, s32 b) {
    a->mUnk_2b4 = b;
}

void func_020669d0(EffectBase *a, s32 b) {
    a->mUnk_2b5 = b;
}

s8 func_020669c4(EffectBase *a) {
    return a->mUnk_2b4;
}

u8 func_020669bc(EffectBase *a) {
    return a->mUnk_2b5;
}

void func_020669a4(EffectBase *a) {
    a->mUnk_2b0 = 0;
    a->mUnk_2b5 = 30;
    a->mUnk_2b4 = 0;
}

void func_02066960(u32 *a, u32 *b) {
    *a = reg_G2_BG0OFS & 0x1ff;
    *b = (reg_G2_BG0OFS & 0x1ff0000) >> 16;
}

void func_0206691c(u32 *a, u32 *b) {
    *a = reg_G2_BG1OFS & 0x1ff;
    *b = (reg_G2_BG1OFS & 0x1ff0000) >> 16;
}

void func_020668d8(u32 *a, u32 *b) {
    *a = reg_G2_BG2OFS & 0x1ff;
    *b = (reg_G2_BG2OFS & 0x1ff0000) >> 16;
}

void func_02066894(u32 *a, u32 *b) {
    *a = reg_G2_BG3OFS & 0x1ff;
    *b = (reg_G2_BG3OFS & 0x1ff0000) >> 16;
}

void func_02066850(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG0OFS & 0x1ff;
    *b = (reg_G2S_DB_BG0OFS & 0x1ff0000) >> 16;
}

void func_0206680c(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG1OFS & 0x1ff;
    *b = (reg_G2S_DB_BG1OFS & 0x1ff0000) >> 16;
}

void func_020667c8(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG2OFS & 0x1ff;
    *b = (reg_G2S_DB_BG2OFS & 0x1ff0000) >> 16;
}

void func_02066784(u32 *a, u32 *b) {
    *a = reg_G2S_DB_BG3OFS & 0x1ff;
    *b = (reg_G2S_DB_BG3OFS & 0x1ff0000) >> 16;
}

s32 func_02066774() {
    return reg_GX_DISPCNT & 7;
}
