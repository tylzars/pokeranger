#include "main/code_02042b5c.h"
#include "main/code_0203f27c.h"

#pragma thumb on

BOOL Pokemon::ShouldTurnFirst() {
    return mRecord->mTurnsFirst;
}
