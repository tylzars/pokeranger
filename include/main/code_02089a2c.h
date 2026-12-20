#pragma once

#include "types.h"
#include "main/code_020878ac.h"
#include "main/code_0208c1e0.h"

struct Unk020b6714;

class UnkStruct_0208a0b4 : public UnkStruct_0202025c {
public:
    UnkStruct_0208a0b4(s32 *a);
    virtual ~UnkStruct_0208a0b4();

    /* 0014 */ u8 pad_0014[0x4];
    /* 0018 */ s16 mUnk_0018;
    /* 001a */ s16 mUnk_001a;
    /* 001c */ s16 mUnk_001c;
    /* 001e */ s16 mUnk_001e;
    /* 0020 */ u8 pad_0020[0x15];
    /* 0035 */ u8 mUnk_0035;
    /* 0036 */ u8 mUnk_0036;
    /* 0037 */ u8 pad_0037[0xd];
    /* 0044 */ u32 mUnk_0044[0x680];
    /* 1a44 */ u8 pad_1a44[0x3c0];
    /* 1e04 */ Unk02096248 mUnk_1e04;
    /* 1e28 */ u8 mUnk_1e28[0x1800];
    /* 3628 */ void *mUnk_3628;
    /* 362c */ void *mUnk_362c;
    /* 3630 */ Unk0202c330 mUnk_3630;
    /* 3658 */ Unk0202c330 mUnk_3658;
    /* 3680 */ void *mUnk_3680;
    /* 3684 */ void *mUnk_3684;
    /* 3688 */ void *mUnk_3688;
    /* 368c */ Unk020295fc *mUnk_368c[10];
    /* 36b4 */ Unk020295fc *mUnk_36b4;
    /* 36b8 */ Unk020295fc *mUnk_36b8;
    /* 36bc */ UnkStruct_0208e818 mUnk_36bc;
    /* 4514 */ u8 mUnk_4514;
    /* 4515 */ u8 mUnk_4515;
};

void func_02089a2c(UnkStruct_0208a0b4 *a, s32 b, s32 c, u16 d);
void func_02089abc(UnkStruct_0208a0b4 *a);
void func_02089e3c(UnkStruct_0208a0b4 *a);
void func_0208a028(UnkStruct_0208a0b4 *a);
void func_0208a04c(UnkStruct_0208a0b4 *a);

// callees without a header yet
void func_020b66c8(Unk020b6714 *a, s32 b, s32 c, s32 d);

extern u8 data_020eb5f0[];
extern u8 data_020eb60c[];
extern u8 data_020eb620[];
extern u8 data_020eb638[];
extern u8 data_020eb650[];
extern u8 data_020eb668[];
extern u8 data_020eb680[];
extern u8 data_020eb2d8[];
extern u8 data_020eb2f0[];
extern u8 data_020eb690[];
extern u16 data_020e8548[];

class UnkStruct_0208ab34 : public UnkStruct_0208bf1c {
public:
    UnkStruct_0208ab34(s32 *a);
    virtual ~UnkStruct_0208ab34();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
};
