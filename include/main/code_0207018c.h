#pragma once

#include "types.h"
#include "main/code_020aee8c.h"
#include "main/code_0202ad04.h"
#include "main/code_020b7ac8.h"
#include "main/code_02063384.h"
#include "main/code_0208cca4.h"
#include "main/code_02020470.h"

struct Unk020295fc;
class Unk020f4724B;
class UnkStruct_0208ddd4;

struct Unk0207018c {
    /* 0x00 */ u8 pad_00[0xa8];
    /* 0xa8 */ Unk020295fc *mUnk_a8;
};

class Unk020f4724E {
public:
    Unk020f4724E() {
        func_02020474(this);
    }
    ~Unk020f4724E() {
        func_02020470(this);
    }
};

typedef struct Unk020f4724 : public Unk020f4724E {
    Unk020f4724();
    virtual ~Unk020f4724();

    /* 004 */ UnkStruct_020636ac mUnk_004;
    /* 03c */ UnkStruct_0202b57c mUnk_03c;
    /* 08c */ UnkStruct_020b7ac8 mUnk_08c;
    /* 09c */ Unk020f4724B *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ UnkStruct_0208ddd4 *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ Unk02063384 mUnk_0b4;
    /* 204 */ s32 mUnk_204;
    /* 208 */ UnkStruct_0208d038 mUnk_208;
    /* 270 */ u32 mUnk_270[7];
    /* 28c */ u32 mUnk_28c[7];
    /* 2a8 */ u16 mUnk_2a8;
    /* 2aa */ u8 mUnk_2aa;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ s32 mUnk_2ac;
    /* 2b0 */ u16 mUnk_2b0;
    /* 2b2 */ u16 mUnk_2b2;
    /* 2b4 */ u16 mUnk_2b4;
    /* 2b6 */ s16 mUnk_2b6;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ u8 mUnk_2c8;
    /* 2c9 */ u8 mUnk_2c9;
    /* 2ca */ u8 mUnk_2ca;
    /* 2cb */ u8 mUnk_2cb;
    /* 2cc */ u8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 mUnk_2ce;
    /* 2cf */ u8 pad_2cf;
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ signed char mUnk_2dd;
} Unk020f4724;

void func_0207018c(Unk020f4724 *a, s32 b);
