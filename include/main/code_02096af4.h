#pragma once

#include "types.h"
#include "main/code_020621d8.h"

void QueueBg0CharsUpload(s32 source, s32 offset, s32 size);
void QueueBg1CharsUpload(s32 source, s32 offset, s32 size);
void QueueSubBg0CharsUpload(s32 source, s32 offset, s32 size);
void QueueSubBg1CharsUpload(s32 source, s32 offset, s32 size);
void QueueSubBg2CharsUpload(s32 source, s32 offset, s32 size);
void QueueSubBg3CharsUpload(s32 source, s32 offset, s32 size);
void QueueBg0ScreenUpload(s32 source, s32 offset, s32 size);
void QueueBg1ScreenUpload(s32 source, s32 offset, s32 size);
void QueueSubBg0ScreenUpload(s32 source, s32 offset, s32 size);
void QueueSubBg1ScreenUpload(s32 source, s32 offset, s32 size);
void QueueSubBg2ScreenUpload(s32 source, s32 offset, s32 size);
void QueueSubBg3ScreenUpload(s32 source, s32 offset, s32 size);

#include "main/code_02096248.h"
#include "main/code_0206fd84.h"
#include "main/code_02029284.h"
#include "main/code_02003260.h"

struct RegionBlock;
class UnkStruct_02096d18;

extern UnkStruct_02096d18 *data_020f4744;

struct Unk020ebd00 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
    /* 08 */ const char *mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

FontData *func_02097440(FontData **a, s32 b);
void func_02097160(UnkStruct_02096d18 *a, s32 b);
void func_020972dc(UnkStruct_02096d18 *a);

class MsgWindow {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MsgWindow();
    virtual ~MsgWindow();
    virtual void func_v2();

    /* 004 */ MsgWindow *mUnk_004;
    /* 008 */ MsgWindow *mUnk_008;
    /* 00c */ u8 mUnk_00c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_010;
    /* 011 */ u8 mUnk_011;
    /* 012 */ u8 mUnk_012;
    /* 013 */ u8 mUnk_013;
    /* 014 */ u8 mUnk_014;
    /* 015 */ u8 mUnk_015;
    /* 016 */ u8 mUnk_016;
    /* 017 */ u8 mUnk_017;
    /* 018 */ u8 mUnk_018;
    /* 019 */ u8 pad_019[0x7];
    /* 020 */ s32 mUnk_020;
    /* 024 */ u16 mUnk_024[0x300];
    /* 624 */ RegionBlock *mUnk_624;
    /* 628 */ TextPrinter mUnk_628;
    /* 64c */ u8 mUnk_64c;
    /* 64d */ u8 mUnk_64d;
    /* 64e */ u16 mUnk_64e[0x201];
    /* a50 */ s32 mUnk_a50;
    /* a54 */ u16 mUnk_a54;
    /* a56 */ u16 mUnk_a56;
    /* a58 */ u16 mUnk_a58;
    /* a5a */ u8 mUnk_a5a;
    /* a5b */ u8 pad_a5b[0x1];
    /* a5c */ u16 mUnk_a5c;
    /* a5e */ u8 mUnk_a5e;
    /* a5f */ u8 pad_a5f[0x1];
    /* a60 */ s32 mUnk_a60;
    /* a64 */ void (*mUnk_a64)(void *, s32, s32);
    /* a68 */ void (*mUnk_a68)(void *, s32, s32);
};

u32 func_020975ec(MsgWindow *a);
u32 func_02097604(MsgWindow *a);
u32 func_02097614(MsgWindow *a);
u32 func_02097620(MsgWindow *a);
void func_02097598(MsgWindow *a);
void func_0209762c(MsgWindow *a);
u32 func_020976e0(MsgWindow *a);
u32 func_020976f4(MsgWindow *a);
void func_02097708(MsgWindow *a, u8 b, u8 c, u8 d);
void func_02097718(MsgWindow *a);
s32 func_02097724(MsgWindow *a);
s32 func_02097738(MsgWindow *a);
void func_0209774c(MsgWindow *a);
void func_02097768(MsgWindow *a);
void func_02097778(MsgWindow *a);
void func_02097794(MsgWindow *a, s32 b);
void func_020977b0(MsgWindow *a);
void func_020977d0(MsgWindow *a);
void func_02097808(MsgWindow *a);
void func_0209782c(MsgWindow *a, u8 b, u8 c);
void func_02097838(MsgWindow *msgWindow);
void func_020978d4(MsgWindow *a);

class KeyWaitObj : public ObjBase {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    KeyWaitObj();
    virtual ~KeyWaitObj() {}

    /* 50 */ s32 mUnk_50;
};

void func_02097aa8(KeyWaitObj *a, s32 b);

inline Unk020f4fd0::Unk020f4fd0() {
    data_020f4fd0 = this;
    mUnk_00 = 0;
    func_02097440(&mUnk_00, 0);
}

inline Unk020f4fd0::~Unk020f4fd0() {
    FontData *p = mUnk_00;
    if (p != 0) {
        if (p != 0) {
            if (p->mWidths != 0) {
                FreeBlock(p->mWidths);
            }
            if (p->mGlyphs != 0) {
                FreeBlock(p->mGlyphs);
            }
            ::operator delete(p);
        }
    }
    data_020f4fd0 = 0;
}

#include "main/code_020b090c.h"
#include "main/code_020b7ac8.h"

struct HeapBlock;

class ObjOpenWin : public ObjBase {
public:
    ObjOpenWin();
    virtual ~ObjOpenWin();
    virtual void vfunc_08();
    virtual void DrawObj();

    /* 50 */ s32 mUnk_50;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 pad_55[0x3];
    /* 58 */ Vec3 mUnk_58;
    /* 64 */ Vec3 mUnk_64;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
};

class UnkStruct_02096674 {
public:
    UnkStruct_02096674();
    ~UnkStruct_02096674();

    /* 0000 */ MsgWindow *mUnk_0000;
    /* 0004 */ u8 pad_0004[0x2000];
    /* 2004 */ u16 mUnk_2004[0x1fe];
    /* 2400 */ u8 pad_2400[0x4];
    /* 2404 */ s32 mUnk_2404;
    /* 2408 */ s32 mUnk_2408;
    /* 240c */ u16 mUnk_240c;
    /* 240e */ u16 mUnk_240e;
    /* 2410 */ u16 mUnk_2410;
    /* 2412 */ u8 pad_2412[0xe];
    /* 2420 */ u8 mUnk_2420;
    /* 2421 */ u8 mUnk_2421;
    /* 2422 */ u8 mUnk_2422;
    /* 2423 */ u8 mUnk_2423;
    /* 2424 */ s32 mUnk_2424;
    /* 2428 */ u8 mUnk_2428;
    /* 2429 */ u8 mUnk_2429;
    /* 242a */ u8 pad_242a[0x2];
    /* 242c */ s32 mUnk_242c;
    /* 2430 */ HSN::FgmHandle mUnk_2430;
    /* 2440 */ ObjOpenWin mUnk_2440;
};

class UnkStruct_02096d18 {
public:
    UnkStruct_02096d18();
    ~UnkStruct_02096d18();

    /* 000 */ UnkStruct_020b0a74 mUnk_000;
    /* 074 */ u8 pad_074[0x4b0];
    /* 524 */ Unk020f4fd0 mUnk_524;
    /* 528 */ u8 mUnk_528;
    /* 529 */ u8 pad_529[0x3];
    /* 52c */ MsgWindow mUnk_52c;
    /* f98 */ s32 mUnk_f98;
    /* f9c */ u8 mUnk_f9c[0x120];
    /* 10bc */ HeapBlock **mUnk_10bc;
    /* 10c0 */ u8 pad_10c0[0x4];
    /* 10c4 */ s32 mUnk_10c4;
    /* 10c8 */ u8 mUnk_10c8[0x20];
    /* 10e8 */ u8 mUnk_10e8[0x20];
    /* 1108 */ HeapBlock **mUnk_1108;
    /* 110c */ u8 pad_110c[0x4];
    /* 1110 */ MsgWindow *mUnk_1110;
    /* 1114 */ s32 mUnk_1114;
    /* 1118 */ UnkStruct_02096674 mUnk_1118;
    /* 35e0 */ KeyWaitObj *mUnk_35e0;
};

void func_02096ba8(ObjOpenWin *a);
u8 func_02096c58(ObjOpenWin *a);
void func_02096c60(ObjOpenWin *a);
void func_02096d18(UnkStruct_02096d18 *a);
void func_02096d34(UnkStruct_02096d18 *a, s32 b, s32 c);
void func_02096d84(UnkStruct_02096d18 *a, MsgWindow *b);
void func_02096dbc(UnkStruct_02096d18 *a, MsgWindow *b);
void func_02096df4(UnkStruct_02096d18 *a, MsgWindow *b);
void func_02096e24(UnkStruct_02096d18 *a);
void func_02096e40(UnkStruct_02096d18 *a);
void func_02096ec8(UnkStruct_02096d18 *a);
