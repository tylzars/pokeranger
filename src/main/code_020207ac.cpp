#include "main/code_020207ac.h"
#include "main/code_02065244.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_020655e0.h"
#include "main/code_0200889c.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "fixed_vector_math.h"
#include "code_020c1b28.h"

#pragma thumb off

static inline Vec3 GetViewOrigin() {
    Vec3 offset;
    if (data_020f44bc->mUnk_6f2c != NULL) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    return offset;
}

static inline void CopyPosition(Vec3 *dst, Vec3 *src) {
    Vec3 copy;
    copy.x = src->x;
    copy.y = src->y;
    copy.z = src->z;
    CopyVec(dst, &copy);
}

// Tests the drawn line against the characters and records where it is hit.
s32 CollideLineWithCharacters(CaptureLine *line) {
    BOOL hit;
    BOOL headHit;
    s32 lastPoint = line->mUnk_1000;
    Vec3 endPos;
    Vec3 startPos;
    Vec3 charPos;
    Vec3 push;
    Vec3 effectPos;
    Vec3 viewOrigin;
    Unk0206a318C effect;
    Pokemon *character;
    s32 strength;
    if (lastPoint < 0) {
        return FALSE;
    }
    hit = FALSE;
    headHit = FALSE;
    viewOrigin = GetViewOrigin();
    SetVec(&endPos, (s16) line->mUnk_0400[lastPoint].mUnk_00, 0, (s16) line->mUnk_0400[lastPoint].mUnk_02);
    SetVec(&startPos, (s16) line->mUnk_0400[0].mUnk_00, 0, (s16) line->mUnk_0400[0].mUnk_02);
    for (character = data_020f44bc->mUnk_6f2c->vfunc_10()->mFirst; character != NULL; character = character->mNext) {
        Vec3 *worldPos;
        s32 radius;
        s32 deltaX;
        s32 deltaZ;
        s32 angle;
        s32 sine;
        if ((character->mCharacterFlags & 16) != 0 && (character->mFlags & COLLISION_FLAG_ENABLED) != 0 &&
            character->mCaptureStarted == 0 && character->IsCapturableNow() != 0) {
            worldPos = character->vfunc_4();
            SetVec(&charPos, (worldPos->x - viewOrigin.x - 0x1000) >> 9, 0,
                   (worldPos->z - worldPos->y - viewOrigin.z - 0x600) >> 9);
            radius = character->vfunc_6() >> 9;
            if (line->mUnk_4c9c == 0 && headHit == 0 && character->mUnk_65e != 0) {
                strength = character->mUnk_6a0 / 10;
                if (line->mUnk_4c94 < strength) {
                    CopyVec(&line->mUnk_4ca0, &endPos);
                    line->mUnk_4cac.x = viewOrigin.x + (endPos.x << 9);
                    line->mUnk_4cac.z = viewOrigin.z + (endPos.z << 9);
                    line->mUnk_4cac.y = 0;
                    line->mUnk_4c94 = strength;
                }
                headHit = TRUE;
                hit = headHit;
            } else {
                deltaX = startPos.x - charPos.x;
                deltaZ = startPos.z - charPos.z;
                if (DoesCircleTouchLine(charPos.x, charPos.z, radius, line->mUnk_0400, line->mUnk_1000) != 0) {
                    if (line->mUnk_e1f8 == 15) {
                        angle = FX_Atan2(deltaX << 12, deltaZ << 12);
                        if (angle >= 0) {
                            sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        } else {
                            sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        }
                        sine = (s16) - (sine << 2 >> 2);
                        if (angle < 0) {
                            angle = -angle;
                        }
                        angle = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                        SetVec(&push, sine, 0, (s16) - (angle << 2 >> 2));
                        character->StartState70WithVelocity(&push);
                        worldPos = character->vfunc_4();
                        effectPos.x = worldPos->x;
                        effectPos.y = worldPos->y;
                        effectPos.z = worldPos->z;
                        SetEffectHandle(&effect, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &effectPos,
                                                             0, 0, 0xffff, 0, 0, 6));
                    } else {
                        character->RequestLineHitReaction();
                    }
                    if (line->mUnk_4c9c == 0 && character->mLineHitIgnored == 0) {
                        if (line->mUnk_4c94 == 0) {
                            CopyVec(&line->mUnk_4ca0, &charPos);
                            CopyPosition(&line->mUnk_4cac, character->vfunc_4());
                        }
                        if (character->mUnk_06 == 2) {
                            strength = character->mUnk_6a0 / 10;
                            if (line->mUnk_4c94 < strength) {
                                CopyVec(&line->mUnk_4ca0, &charPos);
                                CopyPosition(&line->mUnk_4cac, character->vfunc_4());
                                line->mUnk_4c94 = strength;
                            }
                        }
                        hit = TRUE;
                    }
                }
            }
        }
    }
    return hit;
}

static inline Vec3 GetViewOriginOf(MapMgr *mapMgr) {
    Vec3 offset;
    if (mapMgr->mUnk_6f2c != NULL) {
        return mapMgr->mUnk_6f2c->mUnk_19ec;
    }
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    return offset;
}

// The same test against the circles placed on the map.
s32 CollideLineWithHitAreas(CaptureLine *line) {
    BOOL hit;
    MapMgr *mapMgr;
    Vec3 viewOrigin;
    Vec3 worldPos;
    Vec3 screenPos;
    HitAreaList *areas;
    HitArea *area;
    s32 x;
    s32 z;
    if (line->mUnk_1000 < 0) {
        return FALSE;
    }
    hit = FALSE;
    mapMgr = data_020f44bc;
    viewOrigin = GetViewOriginOf(mapMgr);
    x = viewOrigin.x;
    z = viewOrigin.z;
    areas = &mapMgr->mUnk_6f2c->mUnk_0798.mActiveList;
    for (area = areas->mHead; area != NULL; area = GetNextHitArea(area)) {
        if ((area->mFlags & 1) != 0 && (area->mTargetMask & 1) != 0) {
            s32 strength;
            worldPos.x = area->mPosX;
            worldPos.y = area->mPosY;
            worldPos.z = area->mPosZ;
            SetVec(&screenPos, (worldPos.x - x - 0x1000) >> 9, 0, (worldPos.z - worldPos.y - z - 0x600) >> 9);
            if (DoesCircleTouchLine(screenPos.x, screenPos.z, area->mScaledExtent >> 9, line->mUnk_0400,
                                    line->mUnk_1000) != 0) {
                if (line->mUnk_4c9c == 0) {
                    if (line->mUnk_4c94 == 0) {
                        CopyVec(&line->mUnk_4ca0, &screenPos);
                        CopyVec(&line->mUnk_4cac, &worldPos);
                    }
                    strength = FX_DivS32(area->mStrength, 10);
                    if (line->mUnk_4c94 < strength) {
                        CopyVec(&line->mUnk_4ca0, &screenPos);
                        CopyVec(&line->mUnk_4cac, &worldPos);
                        line->mUnk_4c94 = strength;
                    }
                    hit = TRUE;
                }
                if (IsHitEffectKept((Unk020655e0 *) area) == 0) {
                    RequestHitAreaRemoval(areas, area);
                }
            }
        }
    }
    return hit;
}
