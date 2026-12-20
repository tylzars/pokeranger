#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020074ec.h"

struct Unk0206450cB;
struct Unk020f46b0;

s32 func_02066774();
void func_02066784(u32 *a, u32 *b);
void func_020667c8(u32 *a, u32 *b);
void func_0206680c(u32 *a, u32 *b);
void func_02066850(u32 *a, u32 *b);
void func_02066894(u32 *a, u32 *b);
void func_020668d8(u32 *a, u32 *b);
void func_0206691c(u32 *a, u32 *b);
void func_02066960(u32 *a, u32 *b);

class UnkStruct_02066b4c : public Unk02007048 {
public:
    UnkStruct_02066b4c();
    UnkStruct_02066b4c(const void *b, s32 c);
    UnkStruct_02066b4c(char *b);
    virtual ~UnkStruct_02066b4c();

    /* 2b0 */ Unk0206450cB *mUnk_2b0;
    /* 2b4 */ s8 mUnk_2b4;
    /* 2b5 */ u8 mUnk_2b5;
};

void func_020669a4(UnkStruct_02066b4c *a);
u8 func_020669bc(UnkStruct_02066b4c *a);
s8 func_020669c4(UnkStruct_02066b4c *a);
void func_020669d0(UnkStruct_02066b4c *a, s32 b);
void func_020669d8(UnkStruct_02066b4c *a, s32 b);
void func_020669e0(UnkStruct_02066b4c *a);
void func_02066a68(UnkStruct_02066b4c *a);
Unk02007048B *func_02066a88(UnkStruct_02066b4c *a, s32 b);
Unk02007048B *func_02066a98(UnkStruct_02066b4c *a, char *b);
void func_02066aa8(UnkStruct_02066b4c *a, char *b);
void func_02066e70(Unk020f46b0 *a);

class UnkStruct_02066e28 : public UnkStruct_020074ec {
public:
    UnkStruct_02066e28();
    virtual ~UnkStruct_02066e28();
    virtual s32 func_v2();
    virtual s32 func_v3();

    /* 02d */ u8 pad_02d[0x3];
    /* 030 */ s32 mUnk_030;
    /* 034 */ u8 mUnk_034;
    /* 035 */ u8 mUnk_035;
    /* 036 */ u8 pad_036[0xfa];
    /* 130 */ s32 mUnk_130;
    /* 134 */ s32 mUnk_134;
    /* 138 */ s32 mUnk_138;
};
