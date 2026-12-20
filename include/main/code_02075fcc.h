#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_0202c330.h"
#include "main/code_0208eebc.h"

class Unk020f4724B;

extern void *data_020e9918[];
extern u8 data_020eafe8[];
extern u8 data_020eaffc[];
extern u8 data_020e93a4[];
extern u8 data_020e93a5[];
extern const u8 *data_020e9514[];

void func_02076424(void *a);
void func_02076508(void *a, s32 b);
void func_020765e0(void *a, s32 b);
void func_0207675c(void *a);
void func_02076984(void *a);
void func_02076adc(void *a);
void func_02076dd0(void *a, u16 b, u16 c, u8 d);

class UnkStruct_02076100 : public UnkStruct_02071058 {
public:
    UnkStruct_02076100(s32 *a);
    virtual ~UnkStruct_02076100();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a);
    virtual void func_v12(s32 a);
    virtual void func_v13(s32 a);
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25(s32 a);

    /* 0042 */ u8 pad_0042[0xac2];
    /* 0b04 */ Unk02096248 mUnk_0b04;
    /* 0b28 */ u8 pad_0b28[0x800];
    /* 1328 */ s32 mUnk_1328;
    /* 132c */ Unk0202c330 mUnk_132c;
    /* 1354 */ UnkStruct_0208eebc mUnk_1354;
    /* 13c4 */ UnkStruct_0208eebc mUnk_13c4;
    /* 1434 */ s32 mUnk_1434;
    /* 1438 */ s32 mUnk_1438;
    /* 143c */ s32 mUnk_143c;
    /* 1440 */ s32 mUnk_1440;
    /* 1444 */ u8 pad_1444[0x4c];
    /* 1490 */ s32 mUnk_1490;
    /* 1494 */ s32 mUnk_1494;
    /* 1498 */ s32 mUnk_1498;
    /* 149c */ s32 mUnk_149c;
    /* 14a0 */ u8 mUnk_14a0;
    /* 14a1 */ u8 pad_14a1[3];
};
