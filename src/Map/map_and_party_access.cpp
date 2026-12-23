#include "Map/map_and_party_access.h"
#include "Map/map.h"
#include "Math/random.h"
#include "Character/character_mgr.h"
#include "types.h"
#include "Capture/capture_line_class.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr.h"
#include "Camera/shake_pattern_start.h"
#include "Player/player_motions.h"

u32 MapRandomBelow(s32 bound) {
    return RandomBelow(&gMapMgr->mRandom, bound);
}

s32 MapRandomSigned(s32 limit) {
    return RandomSigned(&gMapMgr->mRandom, limit);
}

static inline Vec3 GetMapPosAtScreen(Map *field, s32 *screenPos) {
    Vec3 zero;
    Vec3 mapPos;
    if (field != NULL) {
        mapPos.x = field->mOrigin.x + (field->mLookAtInMap.x + ((screenPos[0] - 128) << 9));
        mapPos.y = 0;
        mapPos.z = field->mOrigin.y + (field->mLookAtInMap.z + ((screenPos[1] - 96) << 9));
        return mapPos;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

BOOL GetLineHeadMapPos(Vec3 *outPos) {
    MapMgr *map = gMapMgr;
    Map *field = map->mCurrentMap;
    s32 screenPos[2];
    Vec3 mapPos;
    if (field != NULL && field->mCaptureLine != NULL && GetLineHeadScreenPos(field->mCaptureLine, screenPos) != FALSE) {
        mapPos = GetMapPosAtScreen(map->mCurrentMap, screenPos);
        outPos->x = mapPos.x;
        outPos->y = mapPos.y;
        outPos->z = mapPos.z;
        return TRUE;
    }
    return FALSE;
}

BOOL GetLineTailMapPos(Vec3 *outPos) {
    MapMgr *map = gMapMgr;
    Map *field = map->mCurrentMap;
    s32 screenPos[2];
    Vec3 mapPos;
    if (field != NULL && field->mCaptureLine != NULL && GetLineTailScreenPos(field->mCaptureLine, screenPos) != FALSE) {
        mapPos = GetMapPosAtScreen(map->mCurrentMap, screenPos);
        outPos->x = mapPos.x;
        outPos->y = mapPos.y;
        outPos->z = mapPos.z;
        return TRUE;
    }
    return FALSE;
}

Vec3 *GetPlayerPosition() {
    return &gGameData->mParties[0].mPosition;
}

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
