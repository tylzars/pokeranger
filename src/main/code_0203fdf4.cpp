#include "main/code_0203fdf4.h"
#include "main/code_0202cb30.h"
#include "main/code_0203f27c.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

void Pokemon::PlayFgmByKind() {
    switch (mRecord->mCaptureParams->mFgmKind) {
        case 0:
            mFgmHandle[0].Play(SE_FLYINGBALL);
            break;
        case 1:
            mFgmHandle[0].Play(SE_FLYINGBALL_HEAVY);
            break;
        case 2:
            mFgmHandle[0].Play(SE_FLYINGBALL_LIGHT);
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
