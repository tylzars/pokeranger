#pragma once

#include "types.h"

struct HitArea;
struct Unk020655e0;
class UnkStruct_020346f0;

class Unk0202e094B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 04 */ u8 mUnk_04;
};

s32 CollidePokemonWithHitAreas(UnkStruct_020346f0 *pokemon);
void ApplyPokemonHitArea(UnkStruct_020346f0 *pokemon, HitArea *area);
void RunTowardHitSource(UnkStruct_020346f0 *pokemon, Unk020655e0 *area, UnkStruct_020346f0 *source);
