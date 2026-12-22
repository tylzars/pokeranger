#pragma once

#include "types.h"

struct Unk02097f4c {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
};

void func_02097f4c(Unk02097f4c *a, Unk02097f4c *b);

class UnkStruct_02097f74 : public Unk02097f4c {
public:
    UnkStruct_02097f74();
    ~UnkStruct_02097f74();

    /* 2c */ u16 *mUnk_2c;
};

struct Unk020deac8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

struct Unk020debe8 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ const char *mUnk_04;
};

u16 *func_02097f74(UnkStruct_02097f74 *a, s32 b, u32 c);
u16 *func_02097fc4(UnkStruct_02097f74 *a, u32 b, u8 c);
u16 *func_02098000(UnkStruct_02097f74 *a, u32 b, u8 c);

void func_02098084(void *a, u16 **b);
void func_020980fc(void *a, u16 **b, u16 **c);

s32 func_0209814c(void *a, s32 b, s32 c, s32 d, s32 e);

u16 *func_020981dc(void *a, u16 *b, u16 *c, ...);

struct Unk02097f4c;
class UnkStruct_02097f74;

struct Unk020982c0B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[1];
};

struct Unk020982c0C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[400];
};

extern char data_020ed600[];
extern char data_020ed604[];

u32 func_020982c0(Unk02097f4c *a, u32 b, u16 *c);
u16 *func_02098350(UnkStruct_02097f74 *a, Unk020982c0B *b, s32 c);
u32 func_0209836c(Unk02097f4c *a, u32 b, u16 *c);
u16 *func_02098448(Unk02097f4c *a, u16 *b, u16 *c);

s32 func_02098814(void *a, s32 b);

u16 *func_02098900(void *a, u16 *b, u16 *c);

u16 *func_02098914(void *a, u16 *b, u16 *c);

struct Unk02097f4c;

void func_0209892c(Unk02097f4c *a);

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
    }
};

void func_02098950(Unk02097f4c *a);
void func_02098974(u16 *a, char *b);
const char *func_0209898c(u32 a);
void func_020989b8(u16 *a);
