#include "main/code_02044948.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02027124.h"
#include "main/code_02022808.h"
#include "main/code_02047210.h"

#pragma thumb on

static inline Vec3 GetMapPosAtScreen(UnkStruct_020f44bc_2 *field, s32 *screenPos) {
    Vec3 zero;
    Vec3 mapPos;
    if (field != NULL) {
        mapPos.x = field->mUnk_19ec.x + (field->mUnk_1a10.x + ((screenPos[0] - 128) << 9));
        mapPos.y = 0;
        mapPos.z = field->mUnk_19ec.y + (field->mUnk_1a10.z + ((screenPos[1] - 96) << 9));
        return mapPos;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

BOOL GetLineHeadMapPos(Vec3 *outPos) {
    MapMgr *map = data_020f44bc;
    UnkStruct_020f44bc_2 *field = map->mUnk_6f2c;
    s32 screenPos[2];
    Vec3 mapPos;
    if (field != NULL && field->mUnk_19e8 != NULL && func_02027668(field->mUnk_19e8, screenPos) != 0) {
        mapPos = GetMapPosAtScreen(map->mUnk_6f2c, screenPos);
        outPos->x = mapPos.x;
        outPos->y = mapPos.y;
        outPos->z = mapPos.z;
        return TRUE;
    }
    return FALSE;
}

BOOL GetLineTailMapPos(Vec3 *outPos) {
    MapMgr *map = data_020f44bc;
    UnkStruct_020f44bc_2 *field = map->mUnk_6f2c;
    s32 screenPos[2];
    Vec3 mapPos;
    if (field != NULL && field->mUnk_19e8 != NULL && func_020275ec(field->mUnk_19e8, screenPos) != 0) {
        mapPos = GetMapPosAtScreen(map->mUnk_6f2c, screenPos);
        outPos->x = mapPos.x;
        outPos->y = mapPos.y;
        outPos->z = mapPos.z;
        return TRUE;
    }
    return FALSE;
}
