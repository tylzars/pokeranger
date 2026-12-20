#pragma once

#include "types.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"

struct Unk020f18cc;
struct Unk020f18d4;
struct Unk020f18dc;
struct Unk020f18e0;
struct Unk020f18e8;
struct Unk020f18ec;
struct Unk020f18f4;
class UnkStruct_0201f3d0;

extern "C" char SDK_OVERLAY_OV000_ID[];
extern "C" char SDK_OVERLAY_OV001_ID[];
extern "C" char SDK_OVERLAY_OV002_ID[];
extern "C" char SDK_OVERLAY_OV005_ID[];
extern "C" char SDK_OVERLAY_OV006_ID[];
extern "C" char SDK_OVERLAY_OV007_ID[];
extern "C" char SDK_OVERLAY_OV008_ID[];
extern "C" char SDK_OVERLAY_OV009_ID[];
extern "C" char SDK_OVERLAY_OV010_ID[];
extern "C" char SDK_OVERLAY_OV011_ID[];
extern "C" char SDK_OVERLAY_OV012_ID[];
extern "C" char SDK_OVERLAY_OV013_ID[];
extern "C" char SDK_OVERLAY_OV014_ID[];
extern "C" char SDK_OVERLAY_OV015_ID[];

struct Unk0201f158 {
    /* 00 */ u8 pad_00[0x6c];
    /* 6c */ void *mUnk_6c;
};

extern u8 data_020e606c[];
extern u8 data_020e6028[];
extern u8 data_020e5ff8[];
extern u8 data_020e5fb4[];
extern u8 data_020e5f84[];
extern u8 data_020e5f34[];
extern u8 data_020e5f00[];
extern u8 data_020e5eb0[];
extern u8 data_020e5e7c[];
extern u8 data_020e5e34[];
extern u8 data_020e5e04[];
extern u8 data_020e5dbc[];
extern u8 data_020e5d88[];
extern u8 data_020e5d3c[];
extern u8 data_020e5d08[];
extern u8 data_020e5cc0[];
extern u8 data_020e5c90[];
extern u8 data_020e5c44[];
extern u8 data_020e5c10[];
extern u8 data_020e5bbc[];
extern u8 data_020e5b84[];
extern u8 data_020e5b34[];
extern u8 data_020e5afc[];
extern u8 data_020e5ab8[];
extern u8 data_020e5a88[];
extern u8 data_020e5a38[];
extern u8 data_020e5a04[];
extern u8 data_020e562c[];
extern u8 data_020e5454[];

void func_0201f150(Unk0201f158 *a, void *b);
void func_0201f158(Unk0201f158 *a, void *b);
void func_0201f15c(Unk0201f158 *a);
UnkStruct_0201f3d0 *func_0201f4d4(UnkStruct_0201f3d0 *a);

struct Unk0201f3d0B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

class UnkStruct_0201f3d0 {
public:
    UnkStruct_0201f3d0();
    UnkStruct_0201f3d0(const UnkStruct_0201f3d0 &a);

    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 mUnk_28;
    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ Unk0201f3d0B mUnk_30[8];
};

inline UnkStruct_0201f3d0::UnkStruct_0201f3d0() {
    func_0201f4d4(this);
}

s32 func_0201f4e8();
s32 func_0201f500();
s32 func_0201f648();
s32 func_0201f650();
s32 func_0201f658();
s32 func_0201f660();
s32 func_0201f668();
s32 func_0201f670();
s32 func_0201f678();
s32 func_0201f680();
s32 func_0201f688();
s32 func_0201f690();
s32 func_0201f698();
s32 func_0201f6a0();
s32 func_0201f6a8();

class UnkStruct_0201f360 : public Unk0201f034, public UnkStruct_020e5454 {
public:
    UnkStruct_0201f360();
    virtual ~UnkStruct_0201f360();
    virtual UnkStruct_0201e8d0B *func_v118() = 0;
    virtual void func_v119();
};

extern s32 data_020f18d0;
extern UnkStruct_0201e8d0B *data_020f18e4;
extern s32 data_020f18f0;
extern Unk020f18cc *data_020f18cc;
extern Unk020f18d4 *data_020f18d4;

class Unk020f18d8 : public UnkStruct_0201e8d0B {};

extern Unk020f18d8 *data_020f18d8;
extern Unk020f18dc *data_020f18dc;
extern Unk020f18e0 *data_020f18e0;
extern Unk020f18e8 *data_020f18e8;
extern Unk020f18ec *data_020f18ec;
extern Unk020f18f4 *data_020f18f4;

class Unk020f18f8 : public UnkStruct_0201e8d0B {};

extern Unk020f18f8 *data_020f18f8;
extern UnkStruct_0201e8d0B *data_020f18fc;
