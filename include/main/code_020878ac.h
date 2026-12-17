#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "file_archive_access_7.h"
#include "main/unk_types.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_0208e818.h"
#include "main/code_020295fc.h"
#include "main/code_02029ee4.h"
#include "main/code_0202b680.h"
#include "main/code_0202b6cc.h"
#include "main/code_0208eac8.h"
#include "main/code_020b6714.h"
#include "main/code_02096248.h"
#include "main/code_020b11c4.h"
#include "main/code_020b4f84.h"
#include "code_020cbe2c.h"
#include "main/code_02096524.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202ba08.h"
#include "main/code_0208fbf8.h"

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
};

class UnkStruct_0202c2e0 : public Unk0202ba08 {
public:
    UnkStruct_0202c2e0();
    ~UnkStruct_0202c2e0();
};

struct Unk0208e938C {
    /* 00 */ u32 mUnk_00;
};

struct Unk0208e938D {
    /* 00 */ Unk0208e938C *mUnk_00;
};

struct Unk0208e938B {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk0208e938D *mUnk_04;
};

class UnkStruct_0208eebc {
public:
    UnkStruct_0208eebc(u16 a, s32 b);
    ~UnkStruct_0208eebc();

    /* 00 */ u16 mUnk_00[0x10];
    /* 20 */ u16 mUnk_20[0x10];
    /* 40 */ Unk0208e938B *mUnk_40;
    /* 44 */ Unk0208e938B *mUnk_44;
    /* 48 */ UnkStruct_0208802cD *mUnk_48[9];
    /* 6c */ s32 mUnk_6c;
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
    /* 44 */ u32 mUnk_44[0xf0];
    /* 404 */ Unk02096248 mUnk_0404;
    /* 428 */ u8 mUnk_0428[0x1800];
    /* 1c28 */ void *mUnk_1c28;
    /* 1c2c */ void *mUnk_1c2c;
    /* 1c30 */ Unk0202c330 mUnk_1c30;
    /* 1c58 */ Unk0202c330 mUnk_1c58;
    /* 1c80 */ u8 pad_1c80[0x4];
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
void func_02029f10(void *a, s32 b, s32 c);
s32 func_02029ef4(void *a);
void func_0208e6e0(void *a, s32 b, s32 c);
void func_0208e818(void *a, s32 b);
void func_0208ee58(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
u16 *func_02097f74(void *a, s32 b, u32 c);
Unk02096248B *func_020b2118(u32 a);
u32 func_0201cf50();
s32 func_020b44a0(void *a, void *b, s32 c);
u32 func_020b4554(void *a);
void DC_FlushRange(const void *a, u32 b);

extern UnkStruct_020e89dc data_020e89dc[];
extern UnkStruct_020ea990 data_020ea990;
extern u8 data_020eb550[];
extern u8 data_020eb568[];
extern Unk020b6714 *data_020f5008;

#include "main/code_0208ea70.h"
#include "main/code_02029f5c.h"
#include "main/code_02096610.h"
#include "main/code_0208e6f4.h"
#include "main/code_020b45b8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_02096594.h"
