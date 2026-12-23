#include "main/code_02008c90.h"
#include "main/code_0201dba4.h"
#include "itcm/code_01ff8a34.h"
#include "main/code_0201a104.h"
#include "main/code_0201b854.h"
#include "main/code_0200f410.h"
#include "types.h"
#include "main/code_020054e0.h"
#include "main/code_020051a8.h"
#include "main/code_0201c21c.h"
#include "main/code_020148d4.h"
#include "main/code_02007960.h"
#include "main/code_0200783c.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_0205683c.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"
#include "main/code_02047210.h"
#include "main/code_020651f8.h"
#include "main/code_020147d4.h"
#include "main/code_02002398.h"
#include "main/code_0200568c.h"
#define MAP_CHANGE_AXIS_LIMIT 0xb50
#define MAP_CHANGE_HEADING_TOLERANCE 0x430
#include "main/code_02001afc.h"

#pragma thumb off

static inline BOOL IsMovingInEntryDirection(u8 direction, s32 moveY, s32 moveX, s32 heading) {
    s32 difference;
    if (direction == 0) {
        if (moveX < 0) {
            moveX = -moveX;
        }
        if (moveX < MAP_CHANGE_AXIS_LIMIT && moveY > MAP_CHANGE_AXIS_LIMIT) {
            difference = -heading;
            if (difference > 0x3244) {
                difference += -0x6488;
            } else if (difference < -0x3244) {
                difference += 0x6488;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 2) {
        if (moveY < 0) {
            moveY = -moveY;
        }
        if (moveY < MAP_CHANGE_AXIS_LIMIT && moveX > MAP_CHANGE_AXIS_LIMIT) {
            difference = -0x1922 - heading;
            if (difference > 0x3244) {
                difference += -0x6488;
            } else if (difference < -0x3244) {
                difference += 0x6488;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 4) {
        if (moveX < 0) {
            moveX = -moveX;
        }
        if (moveX < MAP_CHANGE_AXIS_LIMIT && moveY < -MAP_CHANGE_AXIS_LIMIT) {
            difference = 0x3244 - heading;
            if (difference > 0x3244) {
                difference += -0x6488;
            } else if (difference < -0x3244) {
                difference += 0x6488;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 6) {
        if (moveY < 0) {
            moveY = -moveY;
        }
        if (moveY < MAP_CHANGE_AXIS_LIMIT && moveX < -MAP_CHANGE_AXIS_LIMIT) {
            difference = 0x1922 - heading;
            if (difference > 0x3244) {
                difference += -0x6488;
            } else if (difference < -0x3244) {
                difference += 0x6488;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    }
    return FALSE;
}

static inline void SetPartyPositionFromVec(Party *party, const Vec3 &position) {
    party->mPosition.x = position.x;
    party->mPosition.y = position.y;
    party->mPosition.z = position.z;
}

static inline Vec3 FloorCharacterVecToPixel(const Vec3 &vec) {
    Vec3 floored;
    floored.x = vec.x & -0x200;
    floored.y = vec.y & -0x200;
    floored.z = vec.z & -0x200;
    return floored;
}

static inline void SetPartyCameraGoal(Party *party, const Vec3 &position) {
    party->mCameraGoal.x = position.x;
    party->mCameraGoal.y = position.y;
    party->mCameraGoal.z = position.z;
}

static inline Party *GetCharacterPlayerParty(s32 index) {
    return &gGameData->mParties[index];
}

static inline void AddCharacterVecCopy(Vec3 *vec, const Vec3 &value) {
    Vec3 copy;
    copy = value;
    AddToVec(vec, &copy);
}

static inline void SubtractCharacterVecCopy(Vec3 *vec, const Vec3 &value) {
    Vec3 copy;
    copy = value;
    SubtractFromVec(vec, &copy);
}

static inline void SetFlooredPartyCameraGoal(Unk02003260A *character, const Vec3 &position) {
    SetPartyCameraGoal(&gGameData->mParties[character->mUnk_558], FloorCharacterVecToPixel(position));
}

static inline PartyMember *GetCharacterPartyMember(Party *party, s32 index) {
    return &party->mMembers[index];
}

enum Unk02009b68E { Unk02009b68E_0 };

void UnkStruct_02007bc4::func_0200a03c() {
    UpdateBillboardDirection(&mUnk_68c);
    if (mUnk_6b8.mBillboard != NULL) {
        UpdateBillboardDirection(&mUnk_6b8);
    }
    if (mUnk_60e != 0) {
        return;
    }
    if (mUnk_48c == 2 && mUnk_5f0 == 1 && ((Pokemon *) this)->func_020043d8() == 0) {
        return;
    }
    AdvanceBillboardAnimator(&mUnk_68c);
    if (mUnk_6b8.mBillboard != NULL) {
        AdvanceBillboardAnimator(&mUnk_6b8);
    }
    mUnk_680 = mUnk_67c;
}

// Step after movement: a player's position and distance go to the party and play stats; a follower is recalled when
// due.
void UpdateCharacterAfterMove(Unk02003260A *character) {
    Vec3 position;
    UnkStruct_02007bc4 *actor;
    actor = (UnkStruct_02007bc4 *) character;
    if (ShouldSkipUpdate(actor) != 0) {
        return;
    }
    ((Character *) character)->Character::func_020045c0();
    if (character->mUnk_60e != 0) {
        return;
    }
    if (character->mUnk_48c == 1) {
        position = *character->vfunc_130();
        SetPartyPositionFromVec(&gGameData->mParties[character->mUnk_558], position);
        s32 state = character->mUnk_5f0;
        if (state != 11 && state != 13 && state != 62) {
            if (state == 41 || state == 43 || state == 45 || state == 47 || state == 46 || state == 37) {
                position.z = position.z - position.y;
                position.y = 0;
                Vec3 origin = GetMapOrigin(&character->mUnk_2f8);
                Vec3 mapEnd;
                mapEnd = GetMapSize(&character->mUnk_2f8);
                AddCharacterVecCopy(&mapEnd, origin);
                if (position.z < origin.z + 0x800) {
                    position.z = origin.z + 0x800;
                } else if (position.z > mapEnd.z - 0x800) {
                    position.z = mapEnd.z - 0x800;
                }
            } else if ((u32) (state - 34) > 1) {
                position.y = 0;
            } else {
                CopyVec(&position, &character->mUnk_738);
            }
            s32 length = VEC_Mag(&character->mUnk_744);
            if (length > 0) {
                s32 newLength = length - 0x200;
                if (newLength < 0) {
                    newLength = 0;
                }
                ResizeVec(&character->mUnk_744, newLength);
                if (newLength > 0) {
                    AddToVec(&position, &character->mUnk_744);
                }
            }
            SetFlooredPartyCameraGoal(character, position);
        }
        if (character->mUnk_464 != NULL) {
            return;
        }
        Vec3 *previous = &character->mUnk_390;
        Vec3 moved;
        moved = *previous;
        SubtractCharacterVecCopy(&moved, *character->vfunc_130());
        s32 distance = GetVecLengthXZ(&moved);
        if (distance <= 0) {
            return;
        }
        s32 rideKind = character->mUnk_750;
        switch (rideKind) {
            case 1:
            case 2:
                AddSignedStat64(gPlayStats, 0x14000002, (s64) distance);
                break;
            case 0: {
                u8 hasFlag = character->mUnk_4a8;
                AddSignedStat64(gPlayStats, 0x14000000, (s64) distance);
                if (hasFlag != 0) {
                    AddSignedStat64(gPlayStats, 0x14000001, (s64) distance);
                }
                break;
            }
        }
    } else if (character->mUnk_48c == 2) {
        if (actor->vfunc_18c() == 255 || character->mUnk_464 != NULL || ((Pokemon *) character)->func_020043d8() != 0) {
            character->mUnk_55e = MEMBER_RECALL_DELAY_FRAMES;
            return;
        }
        if (character->mUnk_55e != 0) {
            character->mUnk_55e = character->mUnk_55e - 1;
        }
        if (character->mUnk_55e != 0) {
            return;
        }
        Unk02009b68E stateId = (Unk02009b68E) character->mUnk_5f0;
        if (gPlayerStateFlags[stateId].mFlags[14] == 0) {
            return;
        }
        UnkStruct_02007bc4 *player = GetPlayerCharacter(&gGameData->mParties[character->mUnk_558]);
        if (player == NULL) {
            return;
        }
        if (func_02013f80(player) == 0) {
            return;
        }
        s32 recalledIndex = actor->vfunc_18c();
        RecallMember(&GetCharacterPlayerParty(character->mUnk_558)->mMembers[recalledIndex]);
        s32 returnedIndex = actor->vfunc_18c();
        ReturnRecalledMember(GetCharacterPartyMember(GetCharacterPlayerParty(character->mUnk_558), returnedIndex),
                             player->vfunc_130());
        character->mUnk_55e = MEMBER_RECALL_DELAY_FRAMES;
    }
}

// Draw alpha, 0..30: cut to a third while hits are ignored, flickering back to full as that time runs out.
s32 GetCharacterDrawAlpha(Unk02003260A *character) {
    s32 alpha;
    BOOL isDimmed;
    u16 timer;
    alpha = character->mUnk_41f;
    if (character->mUnk_615 != 0) {
        isDimmed = TRUE;
        timer = character->mUnk_618;
        if (timer < 30) {
            if ((character->mUnk_608 & 1) == 0) {
                isDimmed = FALSE;
            }
        } else if (timer < 60) {
            if ((character->mUnk_608 & 3) == 0) {
                isDimmed = FALSE;
            }
        }
        if (isDimmed != 0) {
            alpha = (((alpha * 10) << 12) / 30) >> 12;
        }
    }
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha > 30) {
        alpha = 30;
    }
    return alpha;
}

s32 ModeBase::func_v94(s32 a) {
    return 0;
}

s32 ModeMgr::func_v94(s32 a) {
    if (mUnk_00064 == NULL) {
        return NULL;
    }
    return mUnk_00064->func_v94(a);
}

// Sweeps a move against walls, shifting to the free side of a wall that faces -z. TRUE when it hit.
BOOL MoveAndSlideToFreeSide(UnkStruct_02007bc4 *character, Vec3 pos, Vec3 target, Vec3 *result) {
    Vec3 start = pos;
    Vec3 sweepEnd;
    Vec3 normal;
    Vec3 direction;
    Vec3 cross;
    s32 height;
    BOOL blocked;
    s32 tries;
    s32 distance;
    s32 j;
    sweepEnd = target;
    height = sweepEnd.y;
    blocked = FALSE;
    if (SetProbeCurrentMap(&character->mUnk_2fc) != 0) {
        tries = blocked;
        while (SweepProbeAgainstWalls(&character->mUnk_2fc, &start, &sweepEnd) != 0) {
            blocked = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = pos;
                CopyVec(&sweepEnd, &startCopy);
                break;
            }
            Vec3 hitPos = character->mUnk_2fc.mHitPos;
            start = hitPos;
            HitNormal hitNormal = GetHitNormal(&character->mUnk_2fc);
            normal = hitNormal;
            Vec3 reflectPos = character->mUnk_2fc.mReflectPos;
            direction = reflectPos;
            Vec3 fromCopy;
            fromCopy = start;
            SubtractFromVec(&direction, &fromCopy);
            distance = VEC_Mag(&direction);
            if (distance == 0) {
                Vec3 stuckPos;
                stuckPos = start;
                CopyVec(&sweepEnd, &stuckPos);
                break;
            }
            direction.y = 0;
            direction.x = 0;
            direction.z = 0x1000;
            Vec3 crossTemp;
            crossTemp = normal;
            VEC_CrossProduct(&crossTemp, &direction, &crossTemp);
            cross = crossTemp;
            j = VEC_Mag(&cross);
            ScaleVec(&direction, -0x1000);
            if (normal.z <= -0xf9c) {
                j = FindFreeSide(character, &start, &direction);
                if (j == 0) {
                    Vec3 blockedPos;
                    blockedPos = start;
                    CopyVec(&sweepEnd, &blockedPos);
                } else {
                    Vec3 shiftPos;
                    shiftPos = start;
                    CopyVec(&sweepEnd, &shiftPos);
                    sweepEnd.x = start.x + (s32) (((s64) j * distance + 0x800) >> 12);
                }
            } else {
                if (j == 0) {
                    if (FindSidestepDirection(&character->mUnk_2fc, &start, &direction, &direction) != 0) {
                        Vec3 sideResult;
                        Vec3 sideStart;
                        Vec3 sideStep;
                        Vec3 sideDirection;
                        sideDirection = direction;
                        sideStep = *ScaleVec(&sideDirection, distance);
                        sideStart = start;
                        sideResult = *AddToVec(&sideStart, &sideStep);
                        CopyVec(&sweepEnd, &sideResult);
                    } else {
                        Vec3 lastPos;
                        lastPos = start;
                        CopyVec(&sweepEnd, &lastPos);
                        break;
                    }
                } else {
                    Vec3 slideCrossCopy;
                    Vec3 slideCross;
                    Vec3 slideResult;
                    Vec3 slideStart;
                    Vec3 slideStep;
                    Vec3 slideDirection;
                    NormalizeVec(&cross);
                    slideCross = cross;
                    VEC_CrossProduct(&slideCross, &normal, &slideCross);
                    slideCrossCopy = slideCross;
                    CopyVec(&direction, &slideCrossCopy);
                    NormalizeVec(&direction);
                    slideDirection = direction;
                    slideStep = *ScaleVec(&slideDirection, distance);
                    slideStart = start;
                    slideResult = *AddToVec(&slideStart, &slideStep);
                    CopyVec(&sweepEnd, &slideResult);
                }
            }
            tries++;
        }
        NopMapCollProbe(&character->mUnk_2fc);
    }
    sweepEnd.y = height;
    *result = sweepEnd;
    return blocked;
}

// Keeps the last three positions, dropping the oldest.
void PushRecentPosition(UnkStruct_02007bc4 *character, Vec3 *position) {
    s32 i;
    u8 count;
    if (character->mUnk_48c != 1) {
        return;
    }
    count = *(u8 *) &character->mUnk_55a;
    if (count != 0 && position->x == ((RecentPosition *) ((u8 *) character + 0x55c))[count - 1].mX &&
        position->z == ((RecentPosition *) ((u8 *) character + 0x55c))[count - 1].mZ) {
        return;
    }
    if (count < 3) {
        ((RecentPosition *) ((u8 *) character + 0x55c))[count].mX = position->x;
        ((RecentPosition *) ((u8 *) character + 0x55c))[*(u8 *) &character->mUnk_55a].mZ = position->z;
        *(u8 *) &character->mUnk_55a = *(u8 *) &character->mUnk_55a + 1;
        return;
    }
    for (i = 0; i < 2; i++) {
        ((RecentPosition *) ((u8 *) character + 0x55c))[i].mX =
            ((RecentPosition *) ((u8 *) character + 0x55c))[i + 1].mX;
        ((RecentPosition *) ((u8 *) character + 0x55c))[i].mZ =
            ((RecentPosition *) ((u8 *) character + 0x55c))[i + 1].mZ;
    }
    ((RecentPosition *) ((u8 *) character + 0x55c))[2].mX = position->x;
    ((RecentPosition *) ((u8 *) character + 0x55c))[2].mZ = position->z;
}

BOOL PopRecentPosition(UnkStruct_02007bc4 *character, Vec3 *position) {
    if (*(u8 *) &character->mUnk_55a == 0) {
        return FALSE;
    }
    *(u8 *) &character->mUnk_55a = *(u8 *) &character->mUnk_55a - 1;
    position->x = ((RecentPosition *) ((u8 *) character + 0x55c))[*(u8 *) &character->mUnk_55a].mX;
    position->z = ((RecentPosition *) ((u8 *) character + 0x55c))[*(u8 *) &character->mUnk_55a].mZ;
    position->y = 0;
    return TRUE;
}

BOOL PushPlayerOutOfCharacters(UnkStruct_02007bc4 *character, Vec3 *newPosition, Vec3 *pushedPosition) {
    if (character->mUnk_48c == 1) {
        if (PushOutOfCharacters((CollCommon *) &character->mUnk_2b8, newPosition, pushedPosition) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void UnkStruct_02007bc4::func_020090d8() {
    BOOL flag;
    s32 state;
    s32 collision;
    BOOL skipsCollision;
    BOOL isStill;
    BOOL isSameXz;
    BOOL check;
    BOOL isMember;
    Vec3 *position;
    if (mUnk_48c == 2) {
        UpdateNpcWallPass(this);
    }
    mUnk_612 = 0;
    if (ShouldSkipUpdate(this) != 0) {
        return;
    }
    if (mUnk_60e != 0) {
        return;
    }
    position = vfunc_130();
    mUnk_390.x = position->x;
    mUnk_390.y = position->y;
    mUnk_390.z = position->z;
    Vec3 oldPos = *vfunc_130();
    Vec3 nextPos = ComputeCharacterNextPos(this);
    Vec3 wantedPos = nextPos;
    Vec3 resultPos;
    Vec3 pushedPos;
    Vec3 recentPos;
    mUnk_613 = PushPlayerOutOfCharacters(this, &nextPos, &wantedPos);
    flag = FALSE;
    if (mUnk_48c == 2) {
        skipsCollision = TRUE;
        isStill = FALSE;
        isSameXz = FALSE;
        check = FALSE;
        isMember = vfunc_18c() != 255 ? TRUE : FALSE;
        if (isMember == 0) {
            if (oldPos.x == wantedPos.x) {
                check = TRUE;
            }
        }
        if (check != 0) {
            if (oldPos.z == wantedPos.z) {
                isSameXz = TRUE;
            }
        }
        if (isSameXz != 0) {
            if (oldPos.y == wantedPos.y) {
                isStill = TRUE;
            }
        }
        if (isStill == 0) {
            check = FALSE;
            isMember = vfunc_18c() != 255 ? TRUE : FALSE;
            if (isMember != 0) {
                if (mUnk_564 != 0) {
                    check = TRUE;
                }
            }
            if (check == 0) {
                skipsCollision = FALSE;
            }
        }
        if (skipsCollision != 0) {
            flag = TRUE;
        }
    }
    if (flag != 0) {
        MoveWithoutCollision(&mUnk_2fc, &oldPos, &wantedPos, &resultPos);
    } else {
        state = mUnk_5f0;
        if (state == 1 || state == 3 || state == 4 || state == 5 || state == 6 || state == 7 || state == 8 ||
            state == 0x34 || state == 0x35 || state == 0x36 || state == 0x37 || (u32) (state - 19) <= 2) {
            collision =
                GetProbeCollisionBitsAt(&mUnk_2fc, &oldPos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
            collision = (collision & MAP_ATTR_FLOW) != 0 ? collision : 0;
            if ((collision & MAP_ATTR_FLOW) != 0) {
                mUnk_612 = MoveAndSlideAlongWalls(&mUnk_2fc, &oldPos, &wantedPos, &resultPos);
            } else {
                mUnk_612 = MoveAndSidestepAtWalls(&mUnk_2fc, &oldPos, &wantedPos, &resultPos);
            }
        } else if (state == 46 || state == 23 || (u32) (state - 48) <= 2) {
            mUnk_612 = MoveAndStopAtHit(&mUnk_2fc, &oldPos, &wantedPos, &resultPos);
        } else if (state == 63) {
            mUnk_612 = MoveAndSlideToFreeSide(this, oldPos, wantedPos, &resultPos);
        } else {
            MoveWithoutCollision(&mUnk_2fc, &oldPos, &wantedPos, &resultPos);
        }
    }
    flag = PushPlayerOutOfCharacters(this, &oldPos, &pushedPos);
    if (mUnk_612 != 0 && (mUnk_613 != 0 || flag != 0)) {
        if (oldPos.x == nextPos.x && oldPos.z == nextPos.z && PopRecentPosition(this, &recentPos) != 0) {
            resultPos.x = recentPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = recentPos.z;
        } else {
            resultPos.x = oldPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = oldPos.z;
        }
    } else if (flag == 0) {
        PushRecentPosition(this, &resultPos);
    }
    enum Unk020090d8A { Unk020090d8A_0 };
    Unk020090d8A stateId = (Unk020090d8A) mUnk_5f0;
    if (gPlayerStateFlags[stateId].mFlags[2] != 0) {
        if (TryPassTriggersAndMapEntries(this, &oldPos, &resultPos) == 0) {
            resultPos.x = oldPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = oldPos.z;
        }
    }
    mUnk_384 = resultPos.x;
    mUnk_388 = resultPos.y;
    mUnk_38c = resultPos.z;
}

s32 ModeBase::func_v13(s32 a, s32 b, s32 c) {
    return 0;
}

s32 ModeMgr::func_v13(s32 a, s32 b, s32 c) {
    if (mUnk_00064 == NULL) {
        return 0;
    }
    return mUnk_00064->func_v13(a, b, c);
}

// Runs move triggers and map entries for a player's move; FALSE when one of them stops the move.
BOOL TryPassTriggersAndMapEntries(UnkStruct_02007bc4 *character, Vec3 *oldPos, Vec3 *newPos) {
    s32 moveY;
    s32 moveX;
    Map *map;
    u8 mayChangeMap;
    u8 mayChangeKind100;
    u8 fireTriggers;
    s32 entryIndex;
    Unk020519ccM *entry;
    s32 heading;
    BOOL isEntryDirection;
    map = character->mUnk_2f8;
    if (character->mUnk_48c != 1) {
        return TRUE;
    }
    if (character->mUnk_464 != NULL) {
        return TRUE;
    }
    mayChangeMap = gPlayerStateFlags[character->mUnk_5f0].mFlags[4];
    mayChangeKind100 = gPlayerStateFlags[character->mUnk_5f0].mFlags[5];
    fireTriggers = gPlayerStateFlags[character->mUnk_5f0].mFlags[3];
    if (CheckMoveTriggers(gMissionState, character->mUnk_558, map, oldPos, newPos, fireTriggers) != 0) {
        return FALSE;
    }
    if (map != NULL) {
        if (IsProbeCellOverridden(&character->mUnk_2fc, oldPos) == 0) {
            entryIndex = GetMapCollEntryIndexAt(oldPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mUnk_08 != 0x69 && entry->mUnk_0b != 0x69) {
                    moveY = GetCharacterMoveY(character);
                    moveX = GetCharacterMoveX(character);
                    heading = character->vfunc_138();
                    isEntryDirection = IsMovingInEntryDirection(entry->mUnk_09, moveY, moveX, heading);
                    if (isEntryDirection != 0) {
                        if (mayChangeMap == 0) {
                            return FALSE;
                        }
                        return data_020f18c8->vfunc_13(character->mUnk_558, map->mUnk_04, entryIndex);
                    }
                }
            }
        }
        if (IsProbeCellOverridden(&character->mUnk_2fc, newPos) == 0) {
            entryIndex = GetMapCollEntryIndexAt(newPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mUnk_08 == 0x69 || entry->mUnk_0b == 0x69) {
                    if (GetVariable(gMissionState, 0x100000) > 0) {
                        if (mayChangeMap != 0) {
                            data_020f18c8->vfunc_13(character->mUnk_558, map->mUnk_04, entryIndex);
                        }
                        return FALSE;
                    }
                } else if (entry->mUnk_09 == 8) {
                    if (mayChangeMap != 0 || (mayChangeKind100 != 0 && entry->mUnk_08 == 100)) {
                        return data_020f18c8->vfunc_13(character->mUnk_558, map->mUnk_04, entryIndex) != 0 ? TRUE
                                                                                                           : FALSE;
                    }
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}
