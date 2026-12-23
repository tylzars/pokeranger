#include "Pokemon/turn_first_test.h"
#include "Pokemon/hit_rate.h"

#pragma thumb on

BOOL Pokemon::ShouldTurnFirst() {
    return mRecord->mTurnsFirst;
}
