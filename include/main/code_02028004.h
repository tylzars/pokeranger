#pragma once

#include "types.h"

class Unk02022808M;
class Unk02022808N;
#include "main/code_02007048.h"
#include "main/code_0206fa70.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_02007354.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02027f94.h"
#include "main/code_020438f4.h"
#include "main/code_020b1064.h"

class UnkStruct_02028c3c : public Unk02007048 {
public:
    UnkStruct_02028c3c();
    virtual ~UnkStruct_02028c3c();
};

struct Unk02027124C {
    Unk02027124C();
    ~Unk02027124C();

    /* 0x000 */ s32 mUnk_000;
    /* 0x004 */ UnkStruct_020346f0 *mUnk_004;
    /* 0x008 */ u32 mUnk_008a : 3;
    u32 mUnk_008b : 3;
    u32 mUnk_008c : 6;
    u32 mUnk_008d : 8;
    u32 mUnk_008e : 12;
    /* 0x00c */ u16 mUnk_00c;
    /* 0x00e */ s16 mUnk_00e;
    /* 0x010 */ s32 mUnk_010a : 10;
    u32 mUnk_010b : 22;
    /* 0x014 */ s32 mUnk_014;
    /* 0x018 */ s32 mUnk_018;
    /* 0x01c */ UnkStruct_02028c3c mUnk_01c[4];
    /* 0xadc */ UnkStruct_02028c3c mUnk_adc;
    /* 0xd8c */ UnkStruct_02028c3c mUnk_d8c;
};

struct Unk02028004 {
    Unk02028004();
    ~Unk02028004();

    /* 0x00 */ Unk02007048B *mUnk_00;
    /* 0x04 */ Unk02007048B *mUnk_04;
    /* 0x08 */ Unk02007048B *mUnk_08;
    /* 0x0c */ Unk02007048B *mUnk_0c;
    /* 0x10 */ void *mUnk_10;
    /* 0x14 */ void *mUnk_14;
    /* 0x18 */ void *mUnk_18;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u16 mUnk_1e;
    /* 0x20 */ Unk02027124C mUnk_20[8];
};

struct Unk0202817cC {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ u8 mUnk_0c;
};

struct Unk0202817cB {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ Unk0202817cC *mUnk_30;
};

struct Unk0202817c {
    /* 0x000 */ u8 pad_000[0x4b8];
    /* 0x4b8 */ Unk0202817cB *mUnk_4b8;
};

extern u8 data_020e642c[];
extern u8 data_020e6434[];
extern u8 data_020e6440[];

struct Unk02028d70 {
    /* 0x00 */ u8 pad_00[0x30];
};

// Declared here until the code that defines them is added.
Unk02028004 *func_02028b1c(Unk02028004 *a);
void func_0206fb14(Unk0206fa94 *a);
void func_02002970(void *a);
void func_0202904c(Unk02028d70 *a);
void func_02029078(Unk02028d70 *a);

Unk02022808M *func_02028004(Unk02022808M *a);
Unk02022808N *func_02028020(Unk02022808N *a);
void func_0202803c(Unk02028004 *a);
void func_02028064(Unk02028004 *a, Unk02027124C *b);
void func_020280a4(Unk02028004 *a, Unk02027124C *b, u16 c);
void func_020280dc(Unk02028004 *a, Unk02027124C *b);
void func_020280f8(Unk02028004 *a, Unk02027124C *b);
u8 func_0202817c(Unk0202817c *a);
s32 func_0202818c(Unk02028004 *a, Unk02027124C *b);
s32 func_020281c4(Unk02028004 *a, Unk02027124C *b);
void func_02028228(Unk02028004 *a);
void func_020282c0(Unk02028004 *a, Unk02027124C *b, s32 c);
void func_02028320(Unk02028004 *a);
void func_02028370(Unk02028004 *a, Unk02027124C *b);
u8 func_020284c8(UnkStruct_020346f0 *a);
void func_020284d4(Unk02028004 *a, Unk02027124C *b);
void func_0202857c(Unk02028004 *a, Unk02027124C *b, Vec3 *c, s32 d, u8 e);
void func_02028710(Unk02028004 *a, Unk02027124C *b, s32 c, s32 d);
void func_02028780(Unk02028004 *a, Unk02027124C *b, Vec3 *c, s32 d, u8 e);
s32 func_020287fc(u32 a, s32 b);
void func_02028814(Unk02028004 *a, UnkStruct_020346f0 *b);
void func_020288b0(Unk02028004 *a, UnkStruct_020346f0 *b);
void func_02028924(Unk02028004 *a, Unk02027124C *b, UnkStruct_020346f0 *c, s32 d);
void func_02028a14(Vec3 *a, u32 b, s32 c);
void func_02028a74(Unk02028004 *a, Vec3 *b, UnkStruct_020346f0 *c);
s32 func_02028b14(Unk02028004 *a);
Unk02007048 *func_02028c3c(Unk02007048 *a);
s32 func_02028c7c(u32 a);
void func_02028cd4(const u8 *a, void **b, Unk02007048B **c);
void func_02028d54(Unk02007048 *a);
void func_02028d70(Unk02028d70 *a);
void func_02028d8c(Unk02028d70 *a);
