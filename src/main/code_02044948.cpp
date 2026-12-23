#include "main/code_02044948.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02021cc0.h"
#include "main/code_02047210.h"

#pragma thumb on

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
