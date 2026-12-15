#pragma once

#include "types.h"
#include "file_archive_access_7.h"
#include "main/unk_types.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"
#include "main/code_0202b680.h"
#include "main/code_0202b6cc.h"

class UnkStruct_020b7b10 {
public:
    virtual ~UnkStruct_020b7b10();
    virtual void func_v2(s32 a);

    /* 04 */ u8 mUnk_04[0xc];
};

class UnkStruct_02020470 {
public:
    virtual ~UnkStruct_02020470();
};

class UnkStruct_0202025c : public UnkStruct_02020470 {
public:
    s32 func_0202025c();
    s32 func_02020278();

    /* 04 */ UnkStruct_020b7b10 mUnk_04;
};

class UnkStruct_0208802cB {
public:
    virtual ~UnkStruct_0208802cB();
};

struct UnkStruct_0208802cC {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06[0x56];
};

struct UnkStruct_0208802cD {
    /* 00 */ u8 mUnk_00[0xc24];
    /* c24 */ u8 mUnk_0c24[4];
};

struct UnkStruct_020e89dc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e[2];
};

struct UnkStruct_020ea990 {
    /* 00 */ u8 mUnk_00[0x18];
    /* 18 */ s32 mUnk_18;
};

class UnkStruct_0202c2e0 {
public:
    UnkStruct_0202c2e0();
    ~UnkStruct_0202c2e0();

    /* 00 */ u8 mUnk_00[0x28];
};

class UnkStruct_0202a830 {
public:
    UnkStruct_0202a830(s32 a);
    ~UnkStruct_0202a830();

    /* 00 */ u8 mUnk_00[0x4c];
};

class UnkStruct_0208e818 {
public:
    UnkStruct_0208e818() : mUnk_0e00(0x20) {
        mUnk_0e4c = 0;
        mUnk_0e50 = 0;
        mUnk_0e52 = 0;
        mUnk_0e54 = 24;
        mUnk_0e56 = 19;
    }

    /* 000 */ u8 mUnk_00[0xe00];
    /* e00 */ UnkStruct_0202a830 mUnk_0e00;
    /* e4c */ s32 mUnk_0e4c;
    /* e50 */ s16 mUnk_0e50;
    /* e52 */ s16 mUnk_0e52;
    /* e54 */ s16 mUnk_0e54;
    /* e56 */ s16 mUnk_0e56;
};

class UnkStruct_0208eebc {
public:
    UnkStruct_0208eebc(s32 a, s32 b);
    ~UnkStruct_0208eebc();

    /* 00 */ u8 mUnk_00[0x48];
    /* 48 */ UnkStruct_0208802cD *mUnk_48[10];
};

class UnkStruct_0208fffc {
public:
    UnkStruct_0208fffc();

    /* 00 */ u8 mUnk_00[0x6c];
};

class UnkStruct_0208fbf8 {
public:
    UnkStruct_0208fbf8() {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mUnk_0c9c = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = 0;
    }
    ~UnkStruct_0208fbf8();

    /* 000 */ u8 mUnk_00[0xc24];
    /* c24 */ UnkStruct_0208fffc mUnk_0c24;
    /* c90 */ s32 mUnk_0c90;
    /* c94 */ s32 mUnk_0c94;
    /* c98 */ s32 mUnk_0c98;
    /* c9c */ u8 mUnk_0c9c;
    /* ca0 */ s32 mUnk_0ca0;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ s16 mUnk_0ca8;
    /* caa */ s16 mUnk_0caa;
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ s16 mUnk_0cb8;
    /* cba */ s16 mUnk_0cba;
    /* cbc */ s16 mUnk_0cbc;
    /* cbe */ s16 mUnk_0cbe;
    /* cc0 */ u8 mUnk_0cc0;
    /* cc1 */ u8 mUnk_0cc1;
    /* cc4 */ s32 mUnk_0cc4;
};

class UnkStruct_0208802c : public UnkStruct_0202025c {
public:
    UnkStruct_0208802c();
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
    /* 44 */ u8 mUnk_44[0x3c0];
    /* 404 */ u8 mUnk_0404[4];
    /* 408 */ void *mUnk_0408;
    /* 40c */ u16 mUnk_040c;
    /* 40e */ u8 mUnk_040e[0x181a];
    /* 1c28 */ void *mUnk_1c28;
    /* 1c2c */ void *mUnk_1c2c;
    /* 1c30 */ u8 mUnk_1c30[0x28];
    /* 1c58 */ u8 mUnk_1c58[0x2c];
    /* 1c84 */ void *mUnk_1c84;
    /* 1c88 */ UnkStruct_0208802cB *mUnk_1c88[22];
    /* 1ce0 */ u8 mUnk_1ce0[0x804];
};

class UnkStruct_020878ac : public UnkStruct_0208802c {
public:
    UnkStruct_020878ac();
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
    UnkStruct_02087a38();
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
void func_0202a2b8(void *a);
void func_0202c23c(void *a);
void func_02029f10(void *a, s32 b, s32 c);
void func_02029f5c(void *a, s32 b);
s32 func_02029ef4(void *a);
void func_0208e6f4(void *a);
void func_0208e6e0(void *a, s32 b, s32 c);
void func_0208e818(void *a, s32 b);
s32 func_0208e8e8(void *a);
s32 func_0208e8bc(void *a);
void func_0208e938(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void func_0208ea0c(void *a);
s32 func_0208ea70(void *a, u32 b, u32 c);
s32 func_0208eac8(void *a, s32 b);
void func_0208ee58(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_02096468(void *a, void *b);
void func_020965e8(void *a, s32 b, s32 c);
void func_020965f8(void *a, s32 b, s32 c);
void func_02096608(void *a, s32 b, s32 c, s32 d);
void func_02096610(void *a, s32 b, s32 c, void *d);
void func_02096524(void *a);
void func_02096594(void *a, void *b);
void func_02096640(void *a);
void *func_02097f74(void *a, s32 b, u32 c);
void *func_020b2118(u32 a);
u32 func_0201cf50();
void func_0202b688(void *a, void *b);
void func_0202b5c8(void *a, s32 b, s32 c, s32 d, s32 e);
void func_0202b708(void *a, void *b, s32 c, s32 d);
void func_020b5124(void *a);
void func_020b5148(void *a, void *b, u32 c);
void *func_020b4fb0(void *a, void *b);
void func_020b44a0(void *a, void *b, s32 c);
u32 func_020b4554(void *a);
void func_020b45b8(void *a, void *b);
void func_020b46d8(void *a, void *b);
void func_020cbe2c(FSFile *a);
void DC_FlushRange(const void *a, u32 b);
void func_020b6674(void *a, s32 b, void *c, u32 d, u32 e);

extern UnkStruct_020e89dc data_020e89dc[];
extern UnkStruct_020ea990 data_020ea990;
extern u8 data_020eb550[];
extern u8 data_020eb568[];
extern void *data_020f5008;
