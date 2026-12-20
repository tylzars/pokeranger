#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_02084888.h"

struct Unk0207e554B;
struct Unk0207e554C;

struct Unk02083c0c {
    Unk02083c0c() : mUnk_00(0), mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_10(0), mUnk_14(1) {}
    ~Unk02083c0c();

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk0207e554C *mUnk_04;
    /* 08 */ Unk0207e554B *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
};

s32 func_02083bac(Unk02083c0c *a, s32 b);
s32 func_02083be0(Unk02083c0c *a, s32 b);
BOOL func_02083c0c(Unk02083c0c *a, s32 b);
void func_020845ac(UnkStruct_02085060 *a, s32 b, s32 c);

extern u8 data_020eb340[];
extern u8 data_020eb35c[];
extern u8 data_020eb36c[];
extern u8 data_020eb388[];
extern u8 data_020eb398[];
extern u8 data_020eb3b0[];
extern u8 data_020eb3c4[];
extern u8 data_020eb3dc[];
extern u8 data_020eb3ec[];

class UnkStruct_020837b4 : public UnkStruct_02071058 {
public:
    UnkStruct_020837b4(const Unk020737c8D &a);
    virtual ~UnkStruct_020837b4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20(s32 a, s32 b);
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual void func_v29() = 0;
    virtual void func_v30() = 0;
    virtual void func_v31() = 0;
    virtual void func_v32() = 0;

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044;
    /* 0048 */ u8 pad_0048[0x1188];
    /* 11d0 */ u32 mUnk_11d0;
    /* 11d4 */ u8 pad_11d4[0x1630];
    /* 2804 */ Unk02096248 mUnk_2804;
    /* 2828 */ u8 pad_2828[0x1cee];
    /* 4516 */ u8 pad_4516[0xb12];
    /* 5028 */ void *mUnk_5028;
    /* 502c */ void *mUnk_502c;
    /* 5030 */ void *mUnk_5030;
    /* 5034 */ void *mUnk_5034;
    /* 5038 */ Unk0202c330 mUnk_5038;
    /* 5060 */ Unk0202c330 mUnk_5060;
    /* 5088 */ Unk0202c330 mUnk_5088;
    /* 50b0 */ Unk0202c330 mUnk_50b0;
    /* 50d8 */ UnkStruct_0208eebc mUnk_50d8;
    /* 5148 */ s32 mUnk_5148;
    /* 514c */ Unk02083c0c mUnk_514c;
    /* 5164 */ UnkStruct_0208e818 mUnk_5164;
    /* 5fbc */ u8 mUnk_5fbc;
    /* 5fbd */ u8 mUnk_5fbd;
};

class UnkStruct_02084328 : public UnkStruct_02085060, public UnkStruct_0201d69c {
public:
    UnkStruct_02084328(s32 *a);
    virtual ~UnkStruct_02084328();
    void func_0208405c();
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();

    /* 7070 */ UnkStruct_0208fbf8 mUnk_7070;
};
