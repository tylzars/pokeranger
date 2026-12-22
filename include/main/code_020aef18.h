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

    /* 00 */ Com **mUnk_00;
};

struct Unk020aef18G {
    /* 00 */ s8 mUnk_00;
};

class ComWait : public Com {
public:
    ComWait(s32 a, s32 b) : Com(a), mUnk_08(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mUnk_08;
};

class ComDebug : public Com {
public:
    ComDebug(s32 a, const char *const &b) : Com(a), mUnk_08(b) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ const char *mUnk_08;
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
    /* 68 */ HSN::HeapExpBuf mUnk_68;
    /* a0 */ Unk020a9b4cA mUnk_a0;
    /* ac */ Unk020aef18D mUnk_ac;
};

class Unk020aef18E {
public:
    Unk020aef18E(void *a) {
        UnkStruct_020b2690 *l = (UnkStruct_020b2690 *) a;
        mUnk_00 = func_0200140c(&data_020f1864->mUnk_00, &l);
    }
    ~Unk020aef18E() {
        UnkStruct_020b2690 *k = mUnk_00;
        func_0200140c(&data_020f1864->mUnk_00, &k);
    }

    /* 00 */ UnkStruct_020b2690 *mUnk_00;
};

struct Unk020af558B {
    Unk020af558B() {
        mUnk_00.mUnk_00 = 0;
        mUnk_00.mUnk_04 = 0;
    }

    union {
        /* 00 */ Unk0206a318C mUnk_00;
        /* 00 */ Unk020655e0C mUnk_00_b;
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

void func_020aef80(Unk020aef18B *a, s32 b);
void func_020af0d0(Unk020aef18B *a);
s32 func_020af1f8(s32 a, s32 b, s32 c);
void func_020af558(Unk020af558A *a);
s32 func_020af57c(Unk020af558A *a);
s32 func_020af59c(Unk020af558A *a);
void func_020af5cc(Unk020af558A *a, Unk02003260A *b, u32 c);
