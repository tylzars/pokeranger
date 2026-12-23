#include "main/code_020448bc.h"
#include "main/code_02003260.h"
#include "main/code_02016f20.h"
#include "main/code_02065784.h"
#include "main/code_02017a30.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"

#pragma thumb on

s32 func_02044920() {
    return gGameData->mParties[0].mStillFrames;
}

void func_020448fc(s32 a) {
    StartShakePattern(&data_020f44bc->mUnk_6f2c->mUnk_1948, a);
}

void func_020448d8(s32 a, UnkStruct_020346f0 *b) {
    RemoveMemberCharacter(&gGameData->mParties[a], (Unk02003260A *) b);
}

s32 func_020448bc(s32 a) {
    return gGameData->mParties[a].mMemberCount;
}
