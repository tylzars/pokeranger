#include "main/code_020448bc.h"
#include "main/code_02003260.h"
#include "main/code_020148d4.h"
#include "main/code_02065784.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"

#pragma thumb on

s32 GetFirstPartyStillFrames() {
    return gGameData->mParties[0].mStillFrames;
}

void StartMapShake(s32 pattern) {
    StartShakePattern(&gMapMgr->mCurrentMap->mScreenShake, pattern);
}

void RemovePartyCharacter(s32 party, Pokemon *character) {
    RemoveMemberCharacter(&gGameData->mParties[party], (Unk02003260A *) character);
}

s32 GetPartyMemberCount(s32 party) {
    return gGameData->mParties[party].mMemberCount;
}
