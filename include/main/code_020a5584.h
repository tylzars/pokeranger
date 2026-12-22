#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02005fe8.h"

struct Unk020067acC {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

class ScriptControlRandomDir : public ControlTurn {
public:
    ScriptControlRandomDir() : ControlTurn(0x3244, 0x3244) {
        mUnk_20 = 1;
        mUnk_24 = 0;
    }
    virtual ~ScriptControlRandomDir() {}
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b);

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 pad_21[0x3];
    /* 24 */ s32 mUnk_24;
};

class ScriptControlLookPlayer : public ControlTurnChar {
public:
    ScriptControlLookPlayer() : ControlTurnChar(0, 0x3244, 0) {
        mUnk_29 = 0;
        mUnk_2a = 0;
    }
    virtual ~ScriptControlLookPlayer() {}
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b);

    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
};

class ScriptControlRandomWalk : public ControlWalk {
public:
    static void *operator new(unsigned long a);
    ScriptControlRandomWalk(Unk020067acB *a);
    virtual ~ScriptControlRandomWalk() {}
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b, s32 c);
    virtual s32 func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);

    /* 5c */ u8 mUnk_5c;
    /* 5d */ u8 pad_5d[0x3];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

struct Unk020a5c54;
struct Unk020f4fb0;

struct Unk020a5938 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mUnk_04;
};

s32 func_020a5938(Vec3 *a, s32 b);
u8 func_020a59ac(Unk020f4fb0 *a, u8 *b, s32 c);
void func_020a59d4(Unk020f4fb0 *a);
s32 func_020a5a10(Unk020f4fb0 *a, u32 b);
void func_020a5a50(Unk020f4fb0 *a);
Unk020f4fb0 *func_020a5b24(Unk020f4fb0 *a);
Unk020f4fb0 *func_020a5b44(Unk020f4fb0 *a);
void func_020a5b90(u32 a);
void func_020a5c0c(Unk020a5c54 *a, s32 b);

extern Unk020f4fb0 *data_020f4fb0;
