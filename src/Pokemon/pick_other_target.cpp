#include "Pokemon/pick_other_target.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"

#pragma thumb on

// Half of the time, if one is in range of home, heads for a random marked object; otherwise runs ahead.
u16 Pokemon::PickOtherAsTarget() {
    Yakumono *candidates[10];
    s32 count;
    s32 maxDistance;
    s32 distance;
    u32 infoKind;
    YakumonoListEntry *info;
    Yakumono *other;
    Vec3 *position;
    Vec3 *posForZ;

    if (MapRandomBelow(100) < 50) {
        maxDistance = 9999;
        if (mKind == POKEMON_KIND_FIELD) {
            maxDistance = GetHomeAreaExtent();
        }
        count = 0;
        other = mAccessMap->mYakumonoList.mHead;
        for (; other != NULL; other = other->mNext) {
            info = other->mListEntry;
            if (info != NULL) {
                infoKind = info->mTargetPointKind;
            } else {
                infoKind = 0;
            }
            if (infoKind == 2) {
                position = other->GetPosition();
                posForZ = other->GetPosition();
                distance = ComputeLength2D(position->x - mHomePosition.x, posForZ->z - mHomePosition.z);
                if (distance > GetNearDistance() && distance < maxDistance) {
                    candidates[count++] = other;
                    if (count >= 10) {
                        break;
                    }
                }
            }
        }
        if (count > 0) {
            other = candidates[MapRandomBelow(count)];
            if (other->HasTargetPoint()) {
                const Vec3 &target = other->GetTargetPoint();
                mTarget.x = target.x;
                mTarget.y = target.y;
                mTarget.z = target.z;
            } else {
                position = other->GetPosition();
                mTarget.x = position->x;
                mTarget.y = position->y;
                mTarget.z = position->z;
            }
            mTargetSet = TRUE;
            return POKEMON_STATE_MOVE;
        }
    }
    return POKEMON_STATE_RUN_AHEAD;
}
