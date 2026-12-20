#pragma once

#include "types.h"
#include "main/code_0202ba08.h"
#include "main/code_02070808.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"

struct Unk020295fc;
struct Unk020737c8B;
class Unk0208fc40;
class UnkStruct_020737c8;
class UnkStruct_02074ad4;

extern u8 data_020ea3fc[];
extern u8 data_020ead74[];
extern u8 data_020ead94[];
extern u8 data_020eadb4[];
extern u8 data_020eadd4[];
extern u8 data_020eadf4[];
extern u8 data_020eae1c[];
extern u8 data_020eae30[];
extern u8 data_020eae50[];
extern u8 data_020eae68[];
extern u8 data_020eae88[];
extern u8 data_020eaea0[];
extern u8 data_020eaec0[];
extern u8 data_020eaed8[];
extern u8 data_020eaef0[];
extern u8 data_020eaf00[];
extern u8 data_020eaf1c[];

void func_02072d54(UnkStruct_020737c8 *a);
void func_02072f14(UnkStruct_020737c8 *a);
void func_020731a0(UnkStruct_020737c8 *a, s32 b);
void func_020732d8(UnkStruct_020737c8 *a);
void func_020732fc(UnkStruct_020737c8 *a);
void func_02073320(UnkStruct_020737c8 *a);
void func_020734f4(UnkStruct_020737c8 *a);
void func_020735e8(UnkStruct_020737c8 *a);
void func_02073e00(UnkStruct_02074ad4 *a, int b);
void func_02073e3c(UnkStruct_02074ad4 *a);

class UnkStruct_02020470 {
public:
    UnkStruct_02020470();
    virtual ~UnkStruct_02020470();
};

class UnkStruct_02071058 : public UnkStruct_02020470 {
public:
    UnkStruct_02071058(const Unk020737c8D &a) : mUnk_0014(a), mUnk_0038(0), mUnk_003c(0), mUnk_0040(0) {}
    virtual ~UnkStruct_02071058() {}

    /* 04 */ UnkStruct_020b7ac8 mUnk_0004;
    /* 14 */ Unk020737c8D mUnk_0014;
    /* 38 */ s32 mUnk_0038;
    /* 3c */ s32 mUnk_003c;
    /* 40 */ u16 mUnk_0040;
};

class UnkStruct_020737c8 : public UnkStruct_02071058, public UnkStruct_0201d69c {
public:
    s32 func_020717f8(u16 a, u16 b);
    UnkStruct_020737c8(const Unk020737c8D &a);
    virtual ~UnkStruct_020737c8();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9();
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
    virtual void func_v26();
    virtual void func_v27();

    /* 0050 */ UnkStruct_020b7ac8 mUnk_0050;
    /* 0060 */ u8 pad_0060[0x4400];
    /* 4460 */ Unk02096248 mUnk_4460;
    /* 4484 */ u8 pad_4484[0x92];
    /* 4516 */ u8 pad_4516[0x176e];
    /* 5c84 */ u8 mUnk_5c84[0x1000];
    /* 6c84 */ u8 pad_6c84[0x800];
    /* 7484 */ void *mUnk_7484;
    /* 7488 */ void *mUnk_7488;
    /* 748c */ void *mUnk_748c;
    /* 7490 */ void *mUnk_7490;
    /* 7494 */ void *mUnk_7494;
    /* 7498 */ Unk0202ba08 mUnk_7498;
    /* 74c0 */ Unk0202ba08 mUnk_74c0;
    /* 74e8 */ Unk0202ba08 mUnk_74e8;
    /* 7510 */ Unk0202ba08 mUnk_7510;
    /* 7538 */ void *mUnk_7538;
    /* 753c */ void *mUnk_753c;
    /* 7540 */ void *mUnk_7540;
    /* 7544 */ void *mUnk_7544;
    /* 7548 */ void *mUnk_7548;
    /* 754c */ void *mUnk_754c;
    /* 7550 */ void *mUnk_7550;
    /* 7554 */ void *mUnk_7554;
    /* 7558 */ s32 mUnk_7558;
    /* 755c */ s32 mUnk_755c;
    /* 7560 */ void *mUnk_7560;
    /* 7564 */ s32 mUnk_7564;
    /* 7568 */ s32 mUnk_7568;
    /* 756c */ s32 mUnk_756c;
    /* 7570 */ Unk0208fc40 *mUnk_7570[6];
    /* 7588 */ Unk020295fc *mUnk_7588[6];
    /* 75a0 */ Unk0208fc40 *mUnk_75a0;
    /* 75a4 */ Unk0208fc40 *mUnk_75a4[2];
    /* 75ac */ Unk020295fc *mUnk_75ac;
    /* 75b0 */ Unk020295fc *mUnk_75b0;
    /* 75b4 */ void *mUnk_75b4;
    /* 75b8 */ u8 pad_75b8[0x11];
    /* 75c9 */ u8 mUnk_75c9;
    /* 75ca */ u8 pad_75ca[0x2];
    /* 75cc */ u8 mUnk_75cc;
    /* 75cd */ u8 pad_75cd[0x1b];
    /* 75e8 */ void *mUnk_75e8;
    /* 75ec */ Unk020737c8B *mUnk_75ec;
    /* 75f0 */ u8 mUnk_75f0[0x50];
    /* 7640 */ u8 mUnk_7640;
    /* 7641 */ u8 pad_7641[0x3];
    /* 7644 */ s32 mUnk_7644;
    /* 7648 */ s16 mUnk_7648;
    /* 764a */ u8 mUnk_764a;
    /* 764b */ u8 mUnk_764b;
    /* 764c */ u8 mUnk_764c;
    /* 764d */ u8 mUnk_764d;
    /* 764e */ u8 mUnk_764e;
};

struct Unk020737c8B {
    /* 00 */ signed char mUnk_00;
    /* 01 */ signed char mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};
