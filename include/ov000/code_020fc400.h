#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02064648.h"
#include "main/code_02097f74.h"
#include "main/code_020aee8c.h"
#include "main/code_02088c34.h"
#include "main/code_02098ad4.h"
#include "main/code_0207208c.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_020b7ac8.h"
#include "main/code_02003260.h"

class Unk020f4724B;

struct Unk020fdb7cB;
class UnkStruct_021017fc;

void func_ov000_020fcb50(s32 a, s32 b);
void func_ov000_020fc9cc();

class UnkStruct_020fc7f8 : public UnkStruct_0201f360 {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fc7f8();
    virtual ~UnkStruct_020fc7f8();
};

class UnkStruct_020fdb7c {
public:
    UnkStruct_020fdb7c *func_ov000_020fdb7c();
    UnkStruct_020fdb7c *func_ov000_020fdb38();
    void func_ov000_020fca74(s32 a);
    s32 func_ov000_020fca78();
    void func_ov000_020fca7c(s32 a);
    void func_ov000_020fca84();
    void func_ov000_020fca8c();

    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ UnkStruct_021017fc *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 pad_10[0x4];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

struct Unk020fdb7cC {
    Unk020fdb7cC() {
        ((UnkStruct_020fdb7c *) this)->func_ov000_020fdb7c();
    }
    ~Unk020fdb7cC() {
        ((UnkStruct_020fdb7c *) this)->func_ov000_020fdb38();
    }

    /* 00 */ u8 pad_00[0x30];
};

class UnkStruct_020fc400 : public UnkStruct_020fc7f8 {
public:
    UnkStruct_020fc400();
    virtual ~UnkStruct_020fc400();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    void func_ov000_020fc20c();
    void func_ov000_020fc26c(s32 a, s32 b);
    void func_ov000_020fc298(s32 a, s32 b);
    void func_ov000_020fc334();
    s32 func_ov000_020fc344();

    /* 034 */ UnkStruct_02064648 mUnk_34;
    /* 03c */ UnkStruct_0202b57c mUnk_3c;
    /* 08c */ Unk020f4fd0 mUnk_8c;
    /* 090 */ UnkStruct_02097f74 mUnk_90;
    /* 0c0 */ Unk020f4754B mUnk_c0;
    /* 12c */ Unk020fdb7cC mUnk_12c;
    /* 15c */ UnkStruct_020636ac mUnk_15c;
    /* 194 */ Unk020f4724B *mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

extern s32 data_ov000_0210178c;
