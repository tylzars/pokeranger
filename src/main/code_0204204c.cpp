#include "main/code_0204204c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02007bc4.h"
#include "main/code_02058084.h"

#pragma thumb on

// Effect left behind while moving on the ground.
void UnkStruct_020346f0::SpawnFootstepEffect() {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C largeHandle;
    Unk0206a318C smallHandle;
    Unk0206a318C middleHandle;
    func_020b1468(&position, forX->x, 0, forZ->z + 3);
    if (IsLargeSize() != 0) {
        SpawnPlainEffect(&largeHandle, this, 0x5a, &position, NULL, NULL, 0xffff);
    } else if (IsSmallSize() != 0) {
        SpawnPlainEffect(&smallHandle, this, 0x59, &position, NULL, NULL, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x59, &position, NULL, NULL, 0xffff);
    }
}

// Part 0, 1 or 2 of one effect sequence, sized to the object.
EffectHandleResult UnkStruct_020346f0::SpawnSizedEffectPart(int part) {
    EffectHandleResult result;
    Vec3 offset;
    Vec3 position;
    Vec3 *source;
    func_020b1468(&offset, 0, mUnk_3ac, 1);
    source = vfunc_76();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    result.mUnk_00 = 0;
    result.mUnk_04 = 0;
    if (IsLargeSize() != 0) {
        if (part == 0) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf7, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else if (part == 1) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf8, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf9, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        }
    } else if (IsSmallSize() != 0) {
        if (part == 0) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf1, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else if (part == 1) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf2, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf3, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        }
    } else {
        if (part == 0) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf4, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else if (part == 1) {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf5, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        } else {
            Unk0206a318C handle;
            SpawnPlainEffect(&handle, this, 0xf6, &position, NULL, &offset, 0xffff);
            result.mUnk_00 = handle.mUnk_00;
            result.mUnk_04 = handle.mUnk_04;
        }
    }
    return result;
}

void UnkStruct_020346f0::func_020421ec() {
    Vec3 *forX = vfunc_76();
    Vec3 *forY = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C handle;
    func_020b1468(&position, forX->x, forY->y, forZ->z + 2);
    SpawnPlainEffect(&handle, this, 0x9b, &position, NULL, NULL, 0xffff);
}

void UnkStruct_020346f0::SpawnEffectPairBelow() {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C firstHandle;
    Unk0206a318C secondHandle;
    func_020b1468(&position, forX->x, 0, forZ->z + 0x1000);
    SpawnPlainEffect(&firstHandle, this, 0x6f, &position, NULL, NULL, 0xffff);
    SpawnPlainEffect(&secondHandle, this, 0x9a, &position, NULL, NULL, 0xffff);
}

void UnkStruct_020346f0::SpawnEffectPairAt(Vec3 *point) {
    Vec3 position;
    Unk0206a318C firstHandle;
    Unk0206a318C secondHandle;
    func_020b1468(&position, point->x, point->y, point->z + 0x1000);
    SpawnPlainEffect(&firstHandle, this, 0x6f, &position, NULL, NULL, 0xffff);
    SpawnPlainEffect(&secondHandle, this, 0x9a, &position, NULL, NULL, 0xffff);
}

void UnkStruct_020346f0::SpawnTerrainEffect() {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C firstHandle;
    Unk0206a318C secondHandle;
    Unk0206a318C thirdHandle;
    func_020b1468(&position, forX->x, 0, forZ->z + 0x200);
    u32 terrain = GetProbeTerrainAt(&mUnk_2fc, vfunc_76());
    switch (terrain) {
        case 8:
        case 0x10:
            SpawnPlainEffect(&firstHandle, this, 0x6e, &position, NULL, NULL, 0xffff);
            break;
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            SpawnPlainEffect(&secondHandle, this, 0x6b, &position, NULL, NULL, 0xffff);
            break;
        case 0x200:
        case 0x100000:
            SpawnPlainEffect(&thirdHandle, this, 0x9c, &position, NULL, NULL, 0xffff);
            break;
    }
}
