#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct Unk02095d48;

typedef struct Unk02095d48B {
    /* 00 */ Unk020b5214B *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ signed char *mUnk_10;
    /* 14 */ struct Unk02095d48 *mUnk_14;
    /* 18 */ struct Unk02095d48B *mUnk_18;
    /* 1c */ struct Unk02095d48B *mUnk_1c;
} Unk02095d48B;

typedef struct Unk02095d48 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk02095d48B *mUnk_04;
    /* 08 */ Unk02095d48B *mUnk_08;
} Unk02095d48;

void func_02095d48(Unk02095d48 *p, Unk02095d48B *q);
void func_02095d7c(Unk02095d48 *p, Unk02095d48B *q);
void func_02095da0(Unk02095d48 *p, Unk02095d48B *q);
void func_02095dd4(Unk02095d48 *p, Unk02095d48B *q);

typedef struct Unk02095ff4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02095ff4B;

typedef struct Unk02095ff4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x1c];
} Unk02095ff4C;

typedef struct Unk02095ff4 {
    /* 0000 */ u8 pad_0000[0xa3c];
    /* 0a3c */ Unk02095ff4C mUnk_0a3c[128];
    /* 1a3c */ Unk02095ff4B mUnk_1a3c[128];
} Unk02095ff4;

Unk02095ff4B *func_02095ff4(Unk02095ff4 *p);
Unk02095ff4C *func_0209602c(Unk02095ff4 *p);

class Unk02095df8 {
public:
    virtual s32 func_v0();

    /* 0x04 */ Unk02095d48B *mUnk_04;
    /* 0x08 */ Unk02095d48B *mUnk_08;
    /* 0x0c */ Unk020b5214 mUnk_0c;
    /* 0x1c */ Unk020b5214 mUnk_1c;
    /* 0x2c */ Unk020b5214 mUnk_2c;
};

void func_02095df8(Unk02095df8 *a, Unk02095d48B *b);
Unk02095ff4B *func_02095e3c(Unk02095df8 *a, signed char *b, s32 c, u32 d);

class ObjPlttVramMgrBase;

struct Unk02096064B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[8];
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u8 pad_10[4];
    /* 14 */ ObjPlttVramMgrBase *mUnk_14;
    /* 18 */ u8 pad_18[8];
};

struct Unk02096064C {
    /* 00 */ ObjPlttVramMgrBase *mUnk_00;
    /* 04 */ u32 mUnk_04;
};

class ObjPlttVramMgrBase {
public:
    ObjPlttVramMgrBase();
    ~ObjPlttVramMgrBase() {}
    virtual s32 func_v0() = 0;

    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ s32 mUnk_0008;
    /* 000c */ Unk020b5214 mUnk_000c;
    /* 001c */ Unk020b5214 mUnk_001c;
    /* 002c */ Unk020b5214 mUnk_002c;
    /* 003c */ Unk020b5214B mUnk_003c[128];
    /* 0a3c */ Unk02096064B mUnk_0a3c[128];
    /* 1a3c */ Unk02096064C mUnk_1a3c[128];
};

struct Unk020961bc {
    /* 0x00 */ Unk02095df8 *mUnk_00;
    /* 0x04 */ Unk02095d48B *mUnk_04;
};

Unk020961bc *func_020961bc(Unk020961bc *a);

Unk02095d48B *func_02096208(Unk02095d48B *a);
