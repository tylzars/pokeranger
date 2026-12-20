#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "main/code_0208e818.h"
#include "main/code_02096248.h"
#include "main/code_0202ba08.h"
#include "main/code_0208fbf8.h"
#include "main/code_0208eebc.h"
#include "main/code_02072d54.h"

struct Unk020b6714;

class UnkStruct_0208802cB {
public:
    virtual ~UnkStruct_0208802cB();
};

struct UnkStruct_0208802cC {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06[0x16];
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d[0x3f];
};

struct UnkStruct_020e89dc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const u8 *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e[2];
};

struct UnkStruct_020ea990 {
    /* 00 */ u8 mUnk_00[0x18];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x2c];
    /* 48 */ s32 mUnk_48;
    /* 4c */ u8 pad_4c[0x14];
    /* 60 */ s32 mUnk_60;
};

class UnkStruct_0202c2e0 : public Unk0202ba08 {
public:
    UnkStruct_0202c2e0();
    ~UnkStruct_0202c2e0();
};

class UnkStruct_020b7b10 {
public:
    UnkStruct_020b7b10();
    virtual ~UnkStruct_020b7b10();
    virtual void func_v2(s32 a);

    /* 04 */ u8 mUnk_04[0xc];
};

struct Unk0208a0b4B {
    /* 00 */ u32 mUnk_00[9];
};

class UnkStruct_0202025c : public UnkStruct_02020470 {
public:
    UnkStruct_0202025c(s32 *a) {
        *(Unk0208a0b4B *) ((u8 *) this + 0x14) = *(Unk0208a0b4B *) a;
        *(s32 *) ((u8 *) this + 0x38) = 0;
        *(s32 *) ((u8 *) this + 0x3c) = 0;
        *(u16 *) ((u8 *) this + 0x40) = 0;
    }
    s32 func_0202025c();
    s32 func_02020278();

    /* 04 */ UnkStruct_020b7b10 mUnk_04;
};

class UnkStruct_0208802c : public UnkStruct_0202025c {
public:
    UnkStruct_0208802c(s32 *a);
    virtual ~UnkStruct_0208802c();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    void func_0208802c();

    /* 14 */ s32 mUnk_14;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
    /* 20 */ u8 mUnk_20[0x16];
    /* 36 */ u8 mUnk_36;
    /* 37 */ u8 mUnk_37[0xd];
    /* 44 */ u32 mUnk_44[0xf0];
    /* 404 */ Unk02096248 mUnk_0404;
    /* 428 */ u8 mUnk_0428[0x1800];
    /* 1c28 */ void *mUnk_1c28;
    /* 1c2c */ void *mUnk_1c2c;
    /* 1c30 */ Unk0202c330 mUnk_1c30;
    /* 1c58 */ Unk0202c330 mUnk_1c58;
    /* 1c80 */ Unk0202ba08B *mUnk_1c80;
    /* 1c84 */ void *mUnk_1c84;
    /* 1c88 */ UnkStruct_0208802cB *mUnk_1c88[22];
    /* 1ce0 */ u8 mUnk_1ce0[0x804];
};

class UnkStruct_020878ac : public UnkStruct_0208802c {
public:
    UnkStruct_020878ac(s32 *a);
    virtual ~UnkStruct_020878ac();
    s32 func_020878ac();
    void func_020878cc();
    s32 func_020878e0();

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ UnkStruct_0202c2e0 mUnk_24e8;
    /* 2510 */ UnkStruct_0208e818 mUnk_2510;
};

class UnkStruct_02087a38 : public UnkStruct_0208802c {
public:
    UnkStruct_02087a38(s32 *a);
    virtual ~UnkStruct_02087a38();
    s32 func_02087a38();
    void func_02087a68();
    s32 func_02087a7c();

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ UnkStruct_0202c2e0 mUnk_24e8;
    /* 2510 */ UnkStruct_0208eebc mUnk_2510;
    /* 2580 */ UnkStruct_0208e818 mUnk_2580;
    /* 33d8 */ UnkStruct_0208fbf8 mUnk_33d8;
    /* 40a0 */ u8 mUnk_40a0;
    /* 40a1 */ u8 mUnk_40a1;
    /* 40a2 */ u8 mUnk_40a2;
};

// callees without a header yet
Unk02096248B *func_020b2118(u32 a);

u32 func_0201cf50();
extern "C" void DC_FlushRange(const void *a, u32 b);

extern UnkStruct_020e89dc data_020e89dc[];
extern UnkStruct_020ea990 data_020ea990;
extern u8 data_020eb550[];
extern u8 data_020eb568[];
extern Unk020b6714 *data_020f5008;
