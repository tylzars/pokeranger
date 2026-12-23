#pragma once

#include "types.h"

struct HitArea;
struct Unk020655e0;
class Pokemon;

class Unk0202e094B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 04 */ u8 mKindBits;
};

s32 CollidePokemonWithHitAreas(Pokemon *pokemon);
void ApplyPokemonHitArea(Pokemon *pokemon, HitArea *area);
void RunTowardHitSource(Pokemon *pokemon, Unk020655e0 *area, Pokemon *source);
