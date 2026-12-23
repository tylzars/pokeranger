#include "Pokemon/no_action_time.h"
#include "Pokemon/hit_rate.h"

#pragma thumb on

u16 Pokemon::GetNoActionTime() {
    return mRecord->mNoActionTime;
}
