#pragma once

#include "types.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_02003260G.h"

class UnkStruct_020f18c8;
class UnkStruct_0201f3d0;

extern "C" char SDK_OVERLAY_OV000_ID[];
extern "C" char SDK_OVERLAY_OV001_ID[];
extern "C" char SDK_OVERLAY_OV002_ID[];
extern "C" char SDK_OVERLAY_OV005_ID[];
extern "C" char SDK_OVERLAY_OV006_ID[];
extern "C" char SDK_OVERLAY_OV007_ID[];
extern "C" char SDK_OVERLAY_OV008_ID[];
extern "C" char SDK_OVERLAY_OV009_ID[];
extern "C" char SDK_OVERLAY_OV010_ID[];
extern "C" char SDK_OVERLAY_OV011_ID[];
extern "C" char SDK_OVERLAY_OV012_ID[];
extern "C" char SDK_OVERLAY_OV013_ID[];
extern "C" char SDK_OVERLAY_OV014_ID[];
extern "C" char SDK_OVERLAY_OV015_ID[];

void func_0201f150(UnkStruct_020f18c8 *a, FactoryBase *b);
void func_0201f158(UnkStruct_020f18c8 *a, FactoryBase *b);
void func_0201f15c(UnkStruct_020f18c8 *a);
UnkStruct_0201f3d0 *func_0201f4d4(UnkStruct_0201f3d0 *a);

struct Unk0201f3d0B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0c */ CharacterHandle mUnk_0c;
};

struct Unk020fb90cI {
    /* 00 */ Unk0201f3d0B mUnk_00[8];
};

class UnkStruct_0201f3d0 {
public:
    UnkStruct_0201f3d0();
    UnkStruct_0201f3d0(const UnkStruct_0201f3d0 &a);

    /* 00 */ s16 mPartyIndex;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mPokemonCount;
    /* 08 */ Vec3 mUnk_08;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 mUnk_28;
    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ Unk020fb90cI mPokemon;
};

inline UnkStruct_0201f3d0::UnkStruct_0201f3d0() {
    func_0201f4d4(this);
}
