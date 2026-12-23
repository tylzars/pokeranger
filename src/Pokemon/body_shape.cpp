#include "Pokemon/body_shape.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/size_class_extent.h"

#pragma thumb on

// Sets the body offset and radius for the facing and scale, or a zero offset when off.
void Pokemon::SetBodyOffsetAndRadius(BOOL enable) {
    Vec3 offset;
    Vec3 zero;
    s32 yShift;
    s32 x;
    s32 y;
    s32 z;
    s32 scale;
    if (enable != 0) {
        PokemonRecord *record = mRecord;
        x = record->mBodyOffsetX;
        y = record->mBodyOffsetY;
        z = record->mBodyOffsetZ;
        if (GetFacing() >= POKEMON_FACING_UP_RIGHT) {
            x = -x;
        }
        x = (x + (mAnim.mOffsetX >> 8)) << 9;
        yShift = mAnim.mOffsetY >> 8;
        yShift = -yShift;
        y = (y + yShift) << 9;
        z = z << 9;
        if (mGrown != 0) {
            scale = mScale.x / 16;
            mBodyRadius = ((scale * mRecord->mBodyRadius) >> 12) << 9;
            x = (x * scale) >> 12;
            y = (y * scale) >> 12;
            z = (z * scale) >> 12;
        } else {
            mBodyRadius = mRecord->mBodyRadius << 9;
        }
        SetVec(&offset, x, y, z);
        mBodyOffsetX = offset.x;
        mBodyOffsetY = offset.y;
        mBodyOffsetZ = offset.z;
    } else {
        SetVec(&zero, 0, 0, 0);
        mBodyOffsetX = zero.x;
        mBodyOffsetY = zero.y;
        mBodyOffsetZ = zero.z;
        mBodyRadius = GetSizeClassExtent();
    }
}
