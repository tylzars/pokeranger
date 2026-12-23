#include "Party/party_and_map_shake_calls.h"
#include "Character/character_mgr.h"
#include "Save/game_data.h"
#include "Camera/shake_pattern_start.h"
#include "Player/player_data.h"
#include "Player/player_states_and_movement.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"

#pragma thumb on

s32 GetFirstPartyStillFrames() {
    return gGameData->mParties[0].mStillFrames;
}

void StartMapShake(s32 pattern) {
    StartShakePattern(&gMapMgr->mCurrentMap->mScreenShake, pattern);
}

void RemovePartyCharacter(s32 party, Pokemon *character) {
    RemoveMemberCharacter(&gGameData->mParties[party], character);
}

s32 GetPartyMemberCount(s32 party) {
    return gGameData->mParties[party].mMemberCount;
}
