#pragma once

#include "types.h"
#include "main/code_0205d2e4.h"

class Unk02040018E;
class UnkStruct_020346f0;

struct Unk0205b6a0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
};

struct Unk0205c1fcB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
};

struct Unk0205c1fcC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

struct Unk0205ceb0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk0205d34cC {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
};

extern Vec3 data_020ddb40;
extern Unk0205c1fcB data_020ddb4c[];
extern Unk0205c1fcC data_020ddb54[];
extern Unk0205b6a0A data_020ddb5c[];
extern Unk0205d34cC data_020ddb98[];
extern Unk0205ceb0A data_020ddb28[];
extern Unk0205ceb0A data_020ddb30[];
extern Unk0205ceb0A data_020ddb38[];

UnkStruct_020346f0 *func_0205bea8(Unk02040018E *a, Vec3 *b);
UnkStruct_020346f0 *func_0205bfa4(Unk02040018E *a, Vec3 *b);

struct Unk0205d0d4A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

s32 func_0205d0d4(Vec3 *a, Unk0205d0d4A *b, s32 c, Vec3 *d);

struct Unk0205c1fcA {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_0205c1fc : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205c1fc(Unk02040018E *a);
    virtual ~UnkStruct_0205c1fc();
    s32 func_0205c3f4(Vec3 *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();

    /* 80 */ Unk0205c1fcA *mUnk_80;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
};

class UnkStruct_0205cb68 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205cb68(Unk02040018E *a);
    virtual ~UnkStruct_0205cb68();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

class UnkStruct_0205cdb0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205cdb0(Unk02040018E *a);
    virtual ~UnkStruct_0205cdb0();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

class UnkStruct_0205ceb0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205ceb0(Unk02040018E *a);
    virtual ~UnkStruct_0205ceb0();
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ Unk0205d0d4A *mUnk_80;
    /* 84 */ s32 mUnk_84;
};
