#include "main/code_0203fdf4.h"
#include "main/code_0202cb30.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void Pokemon::PlayFgmByKind() {
    switch (mRecord->mCaptureParams->mFgmKind) {
        case 0:
            mFgmHandle[0].Play(19);
            break;
        case 1:
            mFgmHandle[0].Play(20);
            break;
        case 2:
            mFgmHandle[0].Play(21);
            break;
    }
}

BOOL Pokemon::IsSpecies230To235() {
    switch (GetCharacterId()) {
        case 230:
        case 231:
        case 232:
        case 233:
        case 234:
        case 235:
            return TRUE;
    }
    return FALSE;
}
