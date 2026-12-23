#include "main/code_020426f4.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

// Shows one of two effects for a rate above or below 100 percent.
void UnkStruct_020346f0::SpawnRateEffect(s32 code) {
    Unk0206a318C effectUp;
    Unk0206a318C effectDown;
    Vec3 offset;
    Vec3 position;
    s32 rate;
    if (mKind == 2 && RemapKind(code) != 0x12 && code != 0 && code != 0xb) {
        func_020b1468(&offset, 0, GetEffectHeight(), 0xb);
        position = *vfunc_76();
        rate = GetPercentAgainstKind(code);
        if (rate > 100) {
            SpawnPlainEffect(&effectUp, this, 0x18a, &position, 0, &offset, 0xffff);
        } else if (rate < 100) {
            SpawnPlainEffect(&effectDown, this, 0x18b, &position, 0, &offset, 0xffff);
        }
    }
}

void UnkStruct_020346f0::func_020428ec() {
    Unk0206a318C b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    Vec3 f;
    Vec3 g;
    Vec3 *h = vfunc_76();
    func_020b1468(&f, h->x, 0, vfunc_76()->z);
    SpawnPlainEffect(&b, this, 0x53, &f, 0, 0, 0xffff);
    h = vfunc_76();
    func_020b1468(&g, h->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&c, this, 0x5d, &g, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&d, this, 0x5b, &g, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&e, this, 0x5c, &g, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::func_02042818() {
    Unk0206a318C b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    Unk0206a318C f;
    Unk0206a318C g;
    Vec3 h;
    Vec3 *i = vfunc_76();
    func_020b1468(&h, i->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&b, this, 0x60, &h, 0, 0, 0xffff);
        SpawnPlainEffect(&c, this, 0x63, &h, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&d, this, 0x5f, &h, 0, 0, 0xffff);
        SpawnPlainEffect(&e, this, 0x62, &h, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&f, this, 0x5f, &h, 0, 0, 0xffff);
        SpawnPlainEffect(&g, this, 0x62, &h, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::SpawnNoticeEffect() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mNoticeEffectTimer == 0) {
        if (mUnk_626 != 0 && mUnk_65d != 0) {
            height = GetSizeClassExtent();
        } else {
            height = GetEffectHeight();
        }
        func_020b1468(&offset, 0, height, 6);
        position = *vfunc_76();
        SpawnPlainEffect(&effect, this, 0xbd, &position, 0, &offset, 0xffff);
        mNoticeEffectTimer = 60;
    }
}

void UnkStruct_020346f0::func_02042744() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    func_020b1468(&offset, 0, GetEffectHeight(), 5);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x77, &position, 0, &offset, 0xffff);
}

void UnkStruct_020346f0::func_020426f4() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    func_020b1468(&offset, 0, GetEffectHeight(), 5);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x79, &position, 0, &offset, 0xffff);
}
