#pragma once

#include "types.h"
#include "main/code_02001afc.h"

struct Unk020b0e6cB;
struct Unk020b2690B;
class UnkStruct_02000e64;

struct Unk02000b88B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
};

// Declared here until the code that defines them is added.
extern "C" s32 func_020c7510(s32 a, u32 *b);

void main();

extern Unk020b2690B *data_020f1864;

typedef Unk020f187c Unk020f1790;

extern Unk020f1790 data_020f1790;

class UnkStruct_02000e10B {
public:
    UnkStruct_02000e10B();
    ~UnkStruct_02000e10B();

    /* 00 */ s32 mUnk_00;
};

extern s32 data_020f1860;
extern Unk020b0e6cB *data_020f1870;
extern UnkStruct_02000e64 data_020f1740;
