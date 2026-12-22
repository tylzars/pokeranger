#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "main/code_0200140c.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02003260G.h"
#include "main/code_02029284.h"
#include "main/code_020b7ac8.h"
#include "main/code_02000b88.h"
#include "main/code_020aee8c.h"

struct Unk020aef18D {
    Unk020aef18D() {}

    /* 00 */ Unk020a9b4cB **mUnk_00;
};

struct Unk020aef18G {
    /* 00 */ s8 mUnk_00;
};

class ComWait : public Unk020a9b4cB {
public:
    ComWait(s32 a, s32 b) : Unk020a9b4cB(a), mUnk_08(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mUnk_08;
};

class ComDebug : public Unk020a9b4cB {
public:
    ComDebug(s32 a, u32 *b) : Unk020a9b4cB(a), mUnk_08(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ u32 *mUnk_08;
};

class DemoPen : public ObjBase {
public:
    DemoPen();
    virtual ~DemoPen();

    /* 50 */ void *mUnk_50;
};

void func_020aef18(Vec3 *a);

struct Unk020aed98A : public Vec3 {
    Unk020aed98A() {
        func_020aef18(this);
    }
};

class Unk020aef18B {
public:
    inline Unk020aef18B();
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 00 */ DemoPen mUnk_00;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ Unk020aed98A mUnk_5c;
    /* 68 */ UnkStruct_020636ac mUnk_68;
    /* a0 */ Unk020a9b4cA mUnk_a0;
    /* ac */ Unk020aef18D mUnk_ac;
};

class Unk020aef18E {
public:
    Unk020aef18E(void *a) {
        u32 *l = (u32 *) a;
        mUnk_00 = func_0200140c((u32 *) data_020f1864, (u32 *) &l);
    }
    ~Unk020aef18E() {
        u32 k = mUnk_00;
        func_0200140c((u32 *) data_020f1864, &k);
    }

    /* 00 */ u32 mUnk_00;
};

struct Unk020af558B {
    Unk020af558B() {
        mUnk_00.mUnk_00 = 0;
        mUnk_00.mUnk_04 = 0;
    }

    union {
        /* 00 */ Unk0206a318C mUnk_00;
        /* 00 */ Unk020655e0C mUnk_00_b;
        /* 00 */ Unk0206b4acB mUnk_00_c;
    };
};

struct Unk020af558C : public Unk02003260G {
    Unk020af558C() {
        mUnk_00 = 0;
    }
};

struct Unk020af558A {
    Unk020af558A();
    ~Unk020af558A();

    /* 00 */ Unk020af558B mUnk_00[20];
    /* a0 */ Unk020af558C mUnk_a0;
    /* a8 */ UnkStruct_020b7ac8 mUnk_a8;
    /* b8 */ u32 mUnk_b8;
    /* bc */ s16 mUnk_bc;
    /* be */ u16 mUnk_be;
    /* c0 */ u32 mUnk_c0;
};

struct Unk020aef18C {
    /* 00 */ Unk020aef18B *mUnk_00;
};

extern u8 data_020ef51c[];
extern u8 data_020ef530[];
extern u8 data_020ef56c[];
extern u8 data_020ef54c[];
extern u8 data_020ef55c[];
extern s32 data_020f4fc0;

void func_020aef80(Unk020aef18B *a, s32 b);
void func_020af0d0(Unk020aef18B *a);
s32 func_020af1f8(s32 a, s32 b, s32 c);
Unk020a9b4cA *func_020af21c(Unk020a9b4cA *a);
void func_020af244(Unk020a9b4cA *a, Unk020a9b4cB **b, Unk020a9b4cG c);
void func_020af26c(Unk020a9b4cA *a, u32 b);
Unk020a9b4cA *func_020af304(Unk020a9b4cA *a);
void func_020af32c(Unk020a9b4cA *a, u32 b, Unk020a9b4cB **c);
u32 func_020af418(Unk020a9b4cA *a, u32 b);
void func_020af48c(Unk020a9b4cA *a, u32 b, Unk020a9b4cG c);
void func_020af4c8();
Unk020a9b4cA *func_020af4e4(Unk020a9b4cA *a);
Unk020a9b4cA *func_020af4f4(Unk020a9b4cA *a);
void func_020af51c(Unk020a9b4cA *a, u32 b, Unk020a9b4cG c);
inline void func_020af51c_inline(Unk020a9b4cA *a, u32 b, Unk020a9b4cG c) {
    func_020af51c(a, b, c);
}
void func_020af558(Unk020af558A *a);
s32 func_020af57c(Unk020af558A *a);
s32 func_020af59c(Unk020af558A *a);
void func_020af5cc(Unk020af558A *a, Unk02003260A *b, u32 c);

extern s32 data_020f4fc4;
