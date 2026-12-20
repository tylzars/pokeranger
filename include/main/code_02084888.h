#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_02089a2c.h"

class Unk0208fc40;
class Unk020f4724B;

struct UnkStruct_020e9c34 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Unk02084e0cC {
    /* 00 */ u8 *mUnk_00;
};

struct Unk02084e0cB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk02084e0cC *mUnk_04;
    /* 08 */ Unk02084e0cC *mUnk_08;
};

struct Unk02084ec4B {
    /* 00 */ u8 pad_00[0x64];
    /* 64 */ s8 mUnk_64;
};

struct Unk02085324C {
    /* 0000 */ u8 pad_0000[0x20c4];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 mUnk_20e8[0x1000];
    /* 30e8 */ u8 mUnk_30e8[0x800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Unk0202c330 mUnk_38f0;
    /* 3918 */ Unk0202c330 mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
};

extern UnkStruct_020e9c34 data_020e9c34[];
extern void *data_020e9a6c[];
extern void *data_020e9bc8[];
extern void *data_020e9ae0[];
extern void *data_020e9b54[];
extern u8 data_020eb404[];
extern u8 data_020eb424[];
extern u8 data_020eb43c[];
extern u8 data_020eb45c[];
extern u8 data_020eb474[];
extern u8 data_020eb490[];
extern u8 data_020eb4a4[];
extern u8 data_020eb4c4[];

class UnkStruct_02085060 : public UnkStruct_0208a0b4 {
public:
    UnkStruct_02085060(s32 *a);
    virtual ~UnkStruct_02085060();
    void func_02084888();
    void func_02084af8();
    void func_02084df8(u8 a);
    void func_02084e0c();
    s32 func_02084ec4();
    void func_020845f4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;

    /* 4516 */ u8 pad_4516[0x2];
    /* 4518 */ u8 mUnk_4518[0x140];
    /* 4658 */ u8 pad_4658[0x2980];
    /* 6fd8 */ void *mUnk_6fd8;
    /* 6fdc */ void *mUnk_6fdc;
    /* 6fe0 */ Unk0202c330 mUnk_6fe0;
    /* 7008 */ Unk0202c330 mUnk_7008;
    /* 7030 */ void *mUnk_7030;
    /* 7034 */ s32 mUnk_7034;
    /* 7038 */ void *mUnk_7038;
    /* 703c */ void *mUnk_703c[2];
    /* 7044 */ Unk0208fc40 *mUnk_7044[5];
    /* 7058 */ u8 mUnk_7058;
    /* 7059 */ u8 mUnk_7059;
    /* 705a */ u8 mUnk_705a;
    /* 705b */ u8 mUnk_705b;
    /* 705c */ u8 mUnk_705c;
    /* 705d */ u8 pad_705d[0x3];
    /* 7060 */ s32 mUnk_7060;
};

class UnkStruct_02085adc : public UnkStruct_02071058 {
public:
    UnkStruct_02085adc(s32 *a)
        : UnkStruct_02071058(*(Unk020737c8D *) a), mUnk_38e8(0), mUnk_38ec(0), mUnk_38f0(0), mUnk_3918(0),
          mUnk_4798(0, 2), mUnk_4808(0), mUnk_480c(-1), mUnk_4810(0), mUnk_4811(1) {}
    virtual ~UnkStruct_02085adc();
    s32 func_020858b8(u16 a, u16 b);
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26() = 0;

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 mUnk_20e8[0x1000];
    /* 30e8 */ u8 mUnk_30e8[0x800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Unk0202c330 mUnk_38f0;
    /* 3918 */ Unk0202c330 mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
    /* 4812 */ u8 pad_4812[2];
};
