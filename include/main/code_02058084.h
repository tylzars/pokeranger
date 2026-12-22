#pragma once

#include "types.h"
#include "main/code_02058450.h"

struct Unk02058084B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

s32 func_02058084(Unk02058450E *probe, Vec3 *pos);
s32 func_020580d0(Unk02058450E *probe, Vec3 *pos);
s32 GetProbeTerrainHeight(Unk02058450E *probe, Vec3 *pos);
s32 func_02058154(void *probe, Vec3 *pos);
s32 func_02058244(void *probe, Unk02003260C *map, Unk02058450D *cell, Unk0204fc00B *override);
void func_02058298(void *probe, Unk02003260C *map, Unk02058450D *cell, Unk0204fc00B *override);
s32 func_02058338(Vec3 *a);
s32 func_02058360(void *a, Vec3 *b);
s32 func_020583e8(void *a, Vec3 *b, s32 c);
s32 func_020583fc(void *a, Vec3 *b);
