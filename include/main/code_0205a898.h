#pragma once

#include "types.h"
#include "main/code_020519cc.h"
#include "main/code_0205d2e4.h"

class Unk02040018E;
struct Unk02059db8;
struct Unk02059db8B;
struct Unk02059db8D;
struct Unk02059db8E;
struct Unk02059db8H;
struct Unk0205ed84;
struct Unk020f4738;
class UnkStruct_020346f0;

extern s32 data_020ddb08[];

Vec3 func_0205b12c(s32 a);
Unk02003260A *func_0205a898(Unk02059db8 *a, Unk02040018E *b, s32 c);
Unk02003260A *func_0205abc8(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f);
Unk02003260A *func_0205ac88(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g);
Unk02003260A *func_0205ad54(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h);
Unk02003260A *func_0205ae30(Unk02059db8 *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i);
Unk02003260A *func_0205af0c(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, Unk02059db8E *g);
Unk02003260A *func_0205afc8(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Unk02040018E *d, s32 e);
void func_0205b10c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, UnkStruct_020519cc *d, s32 e);
void *func_0205b154(void *a);
Unk02059db8 *func_0205b184(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8B *c, UnkStruct_020519cc *d, s32 e);
Unk02059db8 *func_0205b38c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8H *c, UnkStruct_020519cc *d, s32 e);
Unk02059db8 *func_0205b3ec(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, UnkStruct_020519cc *d, s32 e);
void func_0205b5cc(Unk02059db8 *a, Unk02059db8E *b, UnkStruct_020519cc *c, s32 d);
void func_0205b5e4(Unk02059db8 *a);
s32 func_0205b5fc(Unk02059db8 *a, UnkStruct_020519cc *b, s32 c, s32 d);
s32 func_0205b654(s32 a);
s32 func_0205b688(s32 a);

class UnkStruct_0205b6a0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205b6a0(Unk02040018E *a);
    virtual ~UnkStruct_0205b6a0();
    void func_0205c70c(s32 a, s32 b);
    UnkStruct_020346f0 *func_0205c7c8(UnkStruct_020346f0 *a, s32 b);
    s32 func_0205b6d4();
    s32 func_0205b6e4();
    s32 func_0205b6f4();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u8 mUnk_84;
    /* 85 */ u8 pad_85[0x3];
    /* 88 */ Unk0205dbd4B mUnk_88[4];
};

class UnkStruct_0205b738 : public UnkStruct_0205dbd4, public UnkStruct_0205bf34 {
public:
    UnkStruct_0205b738(Unk02040018E *a);
    virtual ~UnkStruct_0205b738();
    virtual void func_v4();
};

class UnkStruct_0205bc3c : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205bc3c(Unk02040018E *a, s32 b, s32 c);
    virtual ~UnkStruct_0205bc3c();
    void func_0205ba44();
    void func_0205bafc(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v9(UnkStruct_02053f40 *a, s32 b);
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);

    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ s32 mUnk_94;
    /* 98 */ Unk0205ed84 *mUnk_98;
};

class UnkStruct_0205b798 : public UnkStruct_0205bc3c {
public:
    UnkStruct_0205b798(Unk02040018E *a, s32 b, s32 c, u8 d);
    virtual ~UnkStruct_0205b798();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 9c */ u8 mUnk_9c;
    /* 9d */ u8 pad_9d[0x3];
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
};

extern Unk020f4738 *data_020f4738;
