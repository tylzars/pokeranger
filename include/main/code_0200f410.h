#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02014158.h"

struct Unk02003260A;
struct Unk02003260C;
struct Unk02003260D;
struct Unk0201a654B;
struct Unk0201a654C;
struct Unk02059db8B;
struct Unk020f1898;
struct Unk020f18b4C;
struct Unk020f18b4E;

struct Unk02012ef4E {
    Unk02012ef4E();
    /* 0x00 */ u8 mUnk_00[0x34];
};

extern Unk020f1898 *data_020f1898;

typedef struct Unk020f18b4B {
    /* 00 */ Unk020f18b4E *mUnk_00;
    /* 04 */ Unk0201a654C *mUnk_04;
    /* 08 */ Unk0201a654B *mUnk_08;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ Unk020f18b4C *mUnk_14;
    /* 18 */ u8 mUnk_18[0x4];
    /* 1c */ Unk02059db8B *mUnk_1c;
    /* 20 */ Unk02003260M *mUnk_20;
    /* 24 */ u8 mUnk_24[0x6];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
} Unk020f18b4B;

void func_020138e8(void);

struct Unk020dc87c {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ u16 mUnk_14[6];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ u16 mUnk_24;
};

struct Unk020dc730 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
};

struct Unk020dcd54 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 mUnk_04[16];
};

extern const Unk020dcd54 data_020dcd54[];

s32 func_02013f6c(UnkStruct_02007bc4 *a);
s32 func_02013fdc(UnkStruct_02007bc4 *a);
s32 func_02014038(UnkStruct_02007bc4 *a);

#include "main/code_020027b8.h"

struct Unk0201233cE {
    MapFgmHandle mUnk_00[2];
};

extern u8 data_020e4e20[];
extern u8 data_020e4fc4[];
extern u8 data_020e4fdc[];
extern u8 data_020e5004[];

s32 func_02012ac0(UnkStruct_02007bc4 *a);
void func_02012c44(UnkStruct_02007bc4 *a);
void func_02012c50(UnkStruct_02007bc4 *a);
s32 func_02013f80(UnkStruct_02007bc4 *a);

#include "main/code_02003260.h"

struct Unk020140ac {
    /* 0x000 */ u8 pad_000[0x3cc];
    /* 0x3cc */ s32 mUnk_3cc;
    /* 0x3d0 */ u8 pad_3d0[0x48];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 pad_41c[0x278];
    /* 0x694 */ u8 mUnk_694;
    /* 0x695 */ u8 pad_695[0x13];
    /* 0x6a8 */ s32 mUnk_6a8;
};

void func_020140ac(Unk02003260A *a, s32 b);

#include "main/code_02002398.h"

class Player : public Character {
public:
    virtual ~Player();
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e0();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_020022f4();
    virtual void func_020022f8(s32 a);
    virtual s32 func_02005668();
    virtual Unk02007048B **func_020023fc();
    virtual s32 func_0200240c();
    virtual Vec3 func_02002434();
    virtual void func_02002458(s32 a, s32 b, s32 c);
    virtual void func_020024b0();
    virtual s32 func_020024cc();
    virtual void func_020024e4();
    virtual void func_020024f8(s32 a);
    virtual s32 func_02002524();
    virtual void func_v2(CollCommon *a);
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);

    Player(Unk02003260D *b, Unk02003260C *c);

    /* 480 */ s32 mUnk_480;
    /* 484 */ s32 mUnk_484;
    /* 488 */ s32 mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ PlayerPad mUnk_490;
    /* 4d4 */ Unk02012ef4E mUnk_4d4;
    /* 508 */ MapFgmHandle mUnk_508[2];
    /* 548 */ u8 pad_548[0x8];
    /* 550 */ Unk02003260O *mUnk_550;
    /* 554 */ Unk02003260M *mUnk_554;
    /* 558 */ s16 mUnk_558;
    /* 55a */ s16 mUnk_55a;
    /* 55c */ u8 pad_55c[0x4];
    /* 560 */ s32 mUnk_560;
    /* 564 */ u8 pad_564[0x10];
    /* 574 */ Unk02007048B *mUnk_574[31];
    /* 5f0 */ s32 mUnk_5f0;
    /* 5f4 */ u8 pad_5f4[0x26];
    /* 61a */ u16 mUnk_61a;
    /* 61c */ u8 pad_61c[0x54];
    /* 670 */ s32 mUnk_670;
    /* 674 */ s32 mUnk_674;
    /* 678 */ s32 mUnk_678;
    /* 67c */ u8 pad_67c[0x87];
    /* 703 */ u8 mUnk_703;
};

#include "main/code_02003e88.h"
#include "main/code_020054e0.h"
#include "main/code_020b132c.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_020070c8.h"
#include "main/code_020071f8.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_02064440.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"

struct Unk0200f410 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ const char *mUnk_04;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

void func_020104e4(Unk02003260I *a);
void func_02010514(Unk02003260I *a);
void func_02010534(Unk02003260I *a);

#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020051a8.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200e998.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058510.h"
#include "main/code_0206549c.h"

s32 func_02010c5c(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c);
s32 func_02010f7c(Unk02003260A *a);
s32 func_02010fa8();
void func_02010fb0(Unk02003260A *a, s32 b);
void func_02010fd8();
s32 func_02010fdc(s32 a);
s32 func_02011004(Unk02003260A *a);

#include "main/code_020b126c.h"
#include "code_020c1734.h"

struct Unk020117bcA {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u8 pad_04[0x2];
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 pad_08[0x4];
};
