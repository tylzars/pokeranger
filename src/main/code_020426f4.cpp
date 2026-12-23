#include "main/code_020426f4.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

// Shows one of two effects for a rate above or below 100 percent.
void UnkStruct_020346f0::SpawnRateEffect(s32 kind) {
    Unk0206a318C effectUp;
    Unk0206a318C effectDown;
    Vec3 offset;
    Vec3 position;
    s32 rate;
    if (mKind == 2 && RemapKind(kind) != 0x12 && kind != 0 && kind != 0xb) {
        SetVec(&offset, 0, GetEffectHeight(), 0xb);
        position = *vfunc_76();
        rate = GetPercentAgainstKind(kind);
        if (rate > 100) {
            SpawnPlainEffect(&effectUp, this, 0x18a, &position, 0, &offset, 0xffff);
        } else if (rate < 100) {
            SpawnPlainEffect(&effectDown, this, 0x18b, &position, 0, &offset, 0xffff);
        }
    }
}

void UnkStruct_020346f0::SpawnEffect53Pair() {
    Unk0206a318C baseHandle;
    Unk0206a318C largeHandle;
    Unk0206a318C smallHandle;
    Unk0206a318C middleHandle;
    Vec3 basePosition;
    Vec3 sizedPosition;
    Vec3 *source = vfunc_76();
    SetVec(&basePosition, source->x, 0, vfunc_76()->z);
    SpawnPlainEffect(&baseHandle, this, 0x53, &basePosition, 0, 0, 0xffff);
    source = vfunc_76();
    SetVec(&sizedPosition, source->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&largeHandle, this, 0x5d, &sizedPosition, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&smallHandle, this, 0x5b, &sizedPosition, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x5c, &sizedPosition, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::SpawnEffect5fPair() {
    Unk0206a318C largeHandle;
    Unk0206a318C largeSecondHandle;
    Unk0206a318C smallHandle;
    Unk0206a318C smallSecondHandle;
    Unk0206a318C middleHandle;
    Unk0206a318C middleSecondHandle;
    Vec3 position;
    Vec3 *source = vfunc_76();
    SetVec(&position, source->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&largeHandle, this, 0x60, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&largeSecondHandle, this, 0x63, &position, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&smallHandle, this, 0x5f, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&smallSecondHandle, this, 0x62, &position, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x5f, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&middleSecondHandle, this, 0x62, &position, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::SpawnNoticeEffect() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mNoticeEffectTimer == 0) {
        if (mUnk_626 != 0 && mHidden != 0) {
            height = GetSizeClassExtent();
        } else {
            height = GetEffectHeight();
        }
        SetVec(&offset, 0, height, 6);
        position = *vfunc_76();
        SpawnPlainEffect(&effect, this, 0xbd, &position, 0, &offset, 0xffff);
        mNoticeEffectTimer = 60;
    }
}

void UnkStruct_020346f0::SpawnEffect77() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x77, &position, 0, &offset, 0xffff);
}

void UnkStruct_020346f0::SpawnEffect79() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x79, &position, 0, &offset, 0xffff);
}
