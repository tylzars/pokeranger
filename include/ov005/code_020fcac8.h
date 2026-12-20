#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_0201f150.h"
#include "main/code_020b7ac8.h"
#include "main/code_02003260.h"

class UnkStruct_020fca30;

class UnkStruct_020fcf18 {
public:
    UnkStruct_020fcf18(s32 a);
    ~UnkStruct_020fcf18();
    void func_ov005_020fcea0(s32 a);

    /* 00 */ UnkStruct_020b7ac8 mUnk_00;
    /* 10 */ UnkStruct_020fca30 *mUnk_10;
    /* 14 */ UnkStruct_020fca30 *mUnk_14;
    /* 18 */ UnkStruct_020fca30 *mUnk_18;
    /* 1c */ void *mUnk_1c;
    /* 20 */ s8 mUnk_20;
    /* 21 */ s8 mUnk_21;
    /* 22 */ s8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 pad_26[0x2];
};

s32 func_ov005_020fcac8(UnkStruct_020fcf18 *a, u16 *b);

class UnkStruct_020fd1fc : public Unk02007048 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fd1fc(Unk02007048B *a);
    virtual ~UnkStruct_020fd1fc();
};

void func_ov005_020fd03c(UnkStruct_020fd1fc *a);

class UnkStruct_020fd230 : public Unk02007048 {
public:
    UnkStruct_020fd230(u8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_020fd230();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ UnkStruct_020fd1fc *mUnk_2b4;
    /* 2b8 */ UnkStruct_020b7ac8 mUnk_2b8;
    /* 2c8 */ s32 mUnk_2c8;
    /* 2cc */ s8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 pad_2ce[0x2];
    /* 2d0 */ Unk02007048B *mUnk_2d0[4];
};

void func_ov005_020fd08c(UnkStruct_020fd230 *a, s32 b);
void func_ov005_020fd148(UnkStruct_020fd230 *a);
void func_ov005_020fd190(UnkStruct_020fd230 *a);

class UnkStruct_020fd4a8 : public Unk02007048 {
public:
    UnkStruct_020fd4a8(u8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_020fd4a8();

    /* 2b0 */ void *mUnk_2b0;
};

void func_ov005_020fd468(UnkStruct_020fd4a8 *a);
void func_ov005_020fd4a0(UnkStruct_020fd4a8 *a);

class UnkStruct_020fc698 : public UnkStruct_0201f360 {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fc698();
    virtual ~UnkStruct_020fc698();
};
