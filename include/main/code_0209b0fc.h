#pragma once

#include "types.h"

struct Unk0209b118 {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
};

struct Unk0209b118B {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
    /* 0x08 */ s32 mUnk_08;
};

Unk0209b118 *RemoveListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *node);

Unk0209b118 *func_0209b0fc(void *mgr, Unk0209b118B *list);

struct Unk0209b1a4B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk0209b1a4 : public Unk0209b118B {
    /* 0x0c */ Unk0209b118B mUnk_0c;
    /* 0x18 */ void *mUnk_18;
    /* 0x1c */ Unk0209b1a4B **mUnk_1c;
    /* 0x20 */ void *mUnk_20;
    /* 0x24 */ s32 *mUnk_24;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ u8 pad_30[0x404];
    /* 0x434 */ s32 mUnk_434[8];
    /* 0x454 */ s32 mUnk_454;
    /* 0x458 */ s32 mUnk_458;
    /* 0x45c */ s32 mUnk_45c;
    /* 0x460 */ s32 mUnk_460;
    /* 0x464 */ s32 mUnk_464;
    /* 0x468 */ s16 mUnk_468;
    /* 0x46a */ u8 pad_46a[0x2];
};

void LinkListNodeAfter(void *mgr, Unk0209b118 *prevNode, Unk0209b118 *node);
u32 GetScriptSize(Unk0209b1a4 *mgr, s32 scriptId);
u32 *GetScriptCode(Unk0209b1a4 *mgr, s32 scriptId);

Unk0209b118 *InsertListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *leadNode, Unk0209b118 *trailNode);

Unk0209b118 *func_0209b108(void *mgr, Unk0209b118B *list, Unk0209b118 *node);

#include "main/code_020588cc.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"
#include "main/code_02002970.h"

struct ThreadOwnerRef : public Unk02003260G {
    ThreadOwnerRef() {
        mUnk_00 = 0;
    }
};

struct Unk0209b244B {
    Unk0209b244B(Unk0209b1a4 *a, s32 b)
        : mUnk_00(0), mUnk_04(0), mUnk_08(a), mUnk_15c(b), mUnk_160(0), mUnk_164(0), mUnk_168(0), mUnk_16c(0) {
        mUnk_198 = 0;
        mUnk_19c = 0;
        mUnk_190 = 0;
        mUnk_194 = 0xff;
    }

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 000 */ Unk0209b244B *mUnk_00;
    /* 004 */ Unk0209b244B *mUnk_04;
    /* 008 */ Unk0209b1a4 *mUnk_08;
    /* 00c */ u32 mUnk_0c;
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ u32 *mUnk_14;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u32 *mUnk_1c;
    /* 020 */ u32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ u8 pad_034[0x108];
    /* 13c */ s32 mUnk_13c;
    /* 140 */ u8 pad_140[0x10];
    /* 150 */ s32 mUnk_150;
    /* 154 */ ThreadOwnerRef mUnk_154;
    /* 15c */ s32 mUnk_15c;
    /* 160 */ s32 mUnk_160;
    /* 164 */ s32 mUnk_164;
    /* 168 */ s32 mUnk_168;
    /* 16c */ s32 mUnk_16c;
    /* 170 */ MapFgmHandle mUnk_170;
    /* 190 */ s32 mUnk_190;
    /* 194 */ u8 mUnk_194;
    /* 195 */ u8 pad_195[0x3];
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

void func_0209b244(Unk0209b1a4 *mgr, Unk0209b244B *thread, s32 scriptId);

s32 func_0209b1dc(Unk0209b1a4 *mgr, s32 index);
s32 func_0209b1e4(Unk0209b1a4 *mgr, s32 threadNo);

#include "main/code_02003260.h"

void func_0209b284(Unk0209b1a4 *mgr, Unk0209b118 *thread);
Unk0209b244B *func_0209b2a4(Unk0209b1a4 *mgr, s32 scriptId, Unk02003260A *owner, u32 runByMgr);
