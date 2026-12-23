#include "main/code_0203f224.h"
#include "fixed_vector_math.h"
#include "main/code_0203f27c.h"
#include "main/code_020148d4.h"

// State time for one hit type, scaled by this object's rate for it; 0 for no effect.
s32 UnkStruct_020346f0::GetHitTime(u32 hitType) {
    s32 time = GetHitRate(hitType);
    u32 base;
    if (time == 0) {
        return 0;
    }
    enum Unk0203f224A { Unk0203f224A_0 };
    Unk0203f224A k = (Unk0203f224A) mRecord->mUnk_02;
    base = (gPokemonDataTable->mTypeLines + k)[hitType * 20];
    if (base == 0) {
        return 0;
    }
    time = FX_DivS32(base * time, 100);
    if (hitType != 1) {
        time *= 10;
    }
    if (time == 0) {
        time = 1;
    }
    return time;
}
