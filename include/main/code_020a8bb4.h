#pragma once

#include "types.h"
#include "main/code_02066774.h"

struct Unk020a7828C;
struct Unk020f4fbc;
class UnkStruct_0204774c;
struct UnkStruct_020a7828;

extern char data_020ef204[];
extern char data_020ef1f4[];
extern u8 data_020ef214[];
extern u8 data_020ef228[];
extern u8 data_020ef234[];
extern u8 data_020ef23c[];
extern u8 data_020ef244[];

u32 func_020a8bb4(UnkStruct_020a7828 *a, s32 b);
void func_020a8bf0(UnkStruct_020a7828 *a);
s32 func_020a8c6c(UnkStruct_020a7828 *a, UnkStruct_0204774c *b);
void func_020a8cb4(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c, s32 d);
void func_020a8d10(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c);
void func_020a8d60(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c, s32 d, s32 e, s32 f);
void func_020a8df0(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c);
void func_020a8e64(UnkStruct_020a7828 *a);
void func_020a9110(UnkStruct_020a7828 *a);
Unk020f4fbc *func_020a92b4(Unk020f4fbc *a);
Unk020f4fbc *func_020a92d8(Unk020f4fbc *a);

typedef struct Unk020f4fbcB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk020a7828C *mUnk_04;
    /* 08 */ u8 pad_08[0x2];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 pad_13[0x2];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
} Unk020f4fbcB;

typedef struct Unk020f4fbcE {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcE;

class UnkStruct_020a90fc : public UnkStruct_02066b4c {
public:
    UnkStruct_020a90fc(char *a);
    virtual ~UnkStruct_020a90fc();

    /* 2b8 */ Unk02007048B *mUnk_2b8;
};
