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

// TRUE when movement and facing both point the given way; only the four straight directions can pass.
static inline BOOL IsMovingInEntryDirection(u8 direction, s32 moveY, s32 moveX, s32 heading) {
    s32 difference;
    if (direction == 0) {
        if (moveX < 0) {
            moveX = -moveX;
        }
        if (moveX < MAP_CHANGE_AXIS_LIMIT && moveY > MAP_CHANGE_AXIS_LIMIT) {
            difference = -heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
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
            difference = -RADIANS_QUARTER_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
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
            difference = RADIANS_HALF_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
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
            difference = RADIANS_QUARTER_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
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

static inline void SetFlooredPartyCameraGoal(Player *character, const Vec3 &position) {
    SetPartyCameraGoal(&gGameData->mParties[character->mPartyIndex], FloorCharacterVecToPixel(position));
}

static inline PartyMember *GetCharacterPartyMember(Party *party, s32 index) {
    return &party->mMembers[index];
}

void Player::UpdateAnim() {
    UpdateBillboardDirection(&mAnimator);
    if (mRideAnimator.mBillboard != NULL) {
        UpdateBillboardDirection(&mRideAnimator);
    }
    if (mUpdateHeld != 0) {
        return;
    }
    if (mKind == 2 && mState == PLAYER_STATE_REST && IsInView() == FALSE) {
        return;
    }
    AdvanceBillboardAnimator(&mAnimator);
    if (mRideAnimator.mBillboard != NULL) {
        AdvanceBillboardAnimator(&mRideAnimator);
    }
    mPrevMotion = mMotion;
}

// Step after movement: a player's position and distance go to the party and play stats; a follower is recalled when
// due.
void UpdateCharacterAfterMove(Player *character) {
    Vec3 position;
    Player *actor;
    actor = character;
    if (ShouldSkipUpdate(actor) != FALSE) {
        return;
    }
    (character)->Character::UpdateBillboardPosition();
    if (character->mUpdateHeld != 0) {
        return;
    }
    if (character->mKind == 1) {
        position = *character->GetPosition();
        SetPartyPositionFromVec(&gGameData->mParties[character->mPartyIndex], position);
        s32 state = character->mState;
        if (state != 11 && state != PLAYER_STATE_CATCH_HOLD && state != PLAYER_STATE_EXIT_WAIT) {
            if (state == PLAYER_STATE_JUMP_DOWN || state == 43 || state == PLAYER_STATE_FALL ||
                state == PLAYER_STATE_DAMAGE_FALL || state == PLAYER_STATE_DAMAGE || state == PLAYER_STATE_LAUNCH) {
                position.z = position.z - position.y;
                position.y = 0;
                Vec3 origin = GetMapOrigin(&character->mAccessMap);
                Vec3 mapEnd;
                mapEnd = GetMapSize(&character->mAccessMap);
                AddCopyToVec(&mapEnd, origin);
                if (position.z < origin.z + 0x800) {
                    position.z = origin.z + 0x800;
                } else if (position.z > mapEnd.z - 0x800) {
                    position.z = mapEnd.z - 0x800;
                }
            } else if ((u32) (state - PLAYER_STATE_LADDER_UP) > 1) {
                position.y = 0;
            } else {
                CopyVec(&position, &character->mLadderEndPos);
            }
            s32 length = VEC_Mag(&character->mLadderCameraOffset);
            if (length > 0) {
                s32 newLength = length - 0x200;
                if (newLength < 0) {
                    newLength = 0;
                }
                ResizeVec(&character->mLadderCameraOffset, newLength);
                if (newLength > 0) {
                    AddToVec(&position, character->mLadderCameraOffset);
                }
            }
            SetFlooredPartyCameraGoal(character, position);
        }
        if (character->mControl != NULL) {
            return;
        }
        Vec3 *previous = &character->mPrevPos;
        Vec3 moved;
        moved = *previous;
        SubtractVecCopy(&moved, *character->GetPosition());
        s32 distance = GetVecLengthXZ(&moved);
        if (distance <= 0) {
            return;
        }
        s32 rideKind = character->mRideKind;
        switch (rideKind) {
            case PLAYER_RIDE_KIND_DODO:
            case PLAYER_RIDE_KIND_DODORIO:
                AddSignedStat64(gPlayStats, 0x14000002, distance);
                break;
            case PLAYER_RIDE_KIND_NONE: {
                u8 hasFlag = character->mPlayerPad.mSteeredByTouch;
                AddSignedStat64(gPlayStats, 0x14000000, distance);
                if (hasFlag != 0) {
                    AddSignedStat64(gPlayStats, 0x14000001, distance);
                }
                break;
            }
        }
    } else if (character->mKind == 2) {
        if (actor->GetMemberIndex() == 255 || character->mControl != NULL || character->IsInView() != FALSE) {
            character->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
            return;
        }
        if (character->mRecallTimer != 0) {
            character->mRecallTimer = character->mRecallTimer - 1;
        }
        if (character->mRecallTimer != 0) {
            return;
        }
        EnumInt stateId = (EnumInt) character->mState;
        if (gPlayerStateFlags[stateId].mFlags[14] == 0) {
            return;
        }
        Player *player = GetPlayerCharacter(&gGameData->mParties[character->mPartyIndex]);
        if (player == NULL) {
            return;
        }
        if (IsMemberRecallAllowed(player) == FALSE) {
            return;
        }
        s32 recalledIndex = actor->GetMemberIndex();
        RecallMember(&GetCharacterPlayerParty(character->mPartyIndex)->mMembers[recalledIndex]);
        s32 returnedIndex = actor->GetMemberIndex();
        ReturnRecalledMember(GetCharacterPartyMember(GetCharacterPlayerParty(character->mPartyIndex), returnedIndex),
                             player->GetPosition());
        character->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
    }
}

// Draw alpha, 0..30: cut to a third while hits are ignored, flickering back to full as that time runs out.
s32 GetCharacterDrawAlpha(Player *character) {
    s32 alpha;
    BOOL isDimmed;
    u16 timer;
    alpha = character->mAlpha;
    if (character->mInvincible != 0) {
        isDimmed = TRUE;
        timer = character->mInvincibleTimer;
        if (timer < 30) {
            if ((character->mUpdateFrames & 1) == 0) {
                isDimmed = FALSE;
            }
        } else if (timer < 60) {
            if ((character->mUpdateFrames & 3) == 0) {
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

MapCamera *ModeBase::GetCamera(s32 playerIndex) {
    return NULL;
}

MapCamera *ModeMgr::GetCamera(s32 playerIndex) {
    if (mCurrentMode == NULL) {
        return NULL;
    }
    return mCurrentMode->GetCamera(playerIndex);
}

// Sweeps a move against walls, shifting to the free side of a wall that faces -z. TRUE when it hit.
BOOL MoveAndSlideToFreeSide(Player *character, Vec3 pos, Vec3 target, Vec3 *result) {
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
    if (SetProbeCurrentMap(*character) != FALSE) {
        tries = blocked;
        while (SweepProbeAgainstWalls(*character, &start, &sweepEnd) != FALSE) {
            blocked = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = pos;
                CopyVec(&sweepEnd, &startCopy);
                break;
            }
            Vec3 hitPos = character->mHitPos;
            start = hitPos;
            HitNormal hitNormal = GetHitNormal(*character);
            normal = hitNormal;
            Vec3 reflectPos = character->mReflectPos;
            direction = reflectPos;
            Vec3 fromCopy;
            fromCopy = start;
            SubtractFromVec(&direction, fromCopy);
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
                    sweepEnd.x = start.x + MUL_FIXED12_ROUNDED(j, distance);
                }
            } else {
                if (j == 0) {
                    if (FindSidestepDirection(*character, &start, &direction, &direction) != FALSE) {
                        Vec3 sideResult;
                        Vec3 sideStart;
                        Vec3 sideStep;
                        Vec3 sideDirection;
                        sideDirection = direction;
                        sideStep = *ScaleVec(&sideDirection, distance);
                        sideStart = start;
                        sideResult = *AddToVec(&sideStart, sideStep);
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
                    slideResult = *AddToVec(&slideStart, slideStep);
                    CopyVec(&sweepEnd, &slideResult);
                }
            }
            tries++;
        }
        NopMapCollProbe(*character);
    }
    sweepEnd.y = height;
    *result = sweepEnd;
    return blocked;
}

// Keeps the last three positions, dropping the oldest.
void PushRecentPosition(Player *character, Vec3 *position) {
    s32 i;
    u8 count;
    if (character->mKind != 1) {
        return;
    }
    count = character->mRecentPositionCount;
    if (count != 0 && position->x == character->mRecentPositions[count - 1].mX &&
        position->z == character->mRecentPositions[count - 1].mZ) {
        return;
    }
    if (count < 3) {
        character->mRecentPositions[count].mX = position->x;
        character->mRecentPositions[character->mRecentPositionCount].mZ = position->z;
        character->mRecentPositionCount = character->mRecentPositionCount + 1;
        return;
    }
    for (i = 0; i < 2; i++) {
        character->mRecentPositions[i].mX = character->mRecentPositions[i + 1].mX;
        character->mRecentPositions[i].mZ = character->mRecentPositions[i + 1].mZ;
    }
    character->mRecentPositions[2].mX = position->x;
    character->mRecentPositions[2].mZ = position->z;
}

BOOL PopRecentPosition(Player *character, Vec3 *position) {
    if (character->mRecentPositionCount == 0) {
        return FALSE;
    }
    character->mRecentPositionCount = character->mRecentPositionCount - 1;
    position->x = character->mRecentPositions[character->mRecentPositionCount].mX;
    position->z = character->mRecentPositions[character->mRecentPositionCount].mZ;
    position->y = 0;
    return TRUE;
}

BOOL PushPlayerOutOfCharacters(Player *character, Vec3 *newPosition, Vec3 *pushedPosition) {
    if (character->mKind == 1) {
        if (PushOutOfCharacters(*character, newPosition, pushedPosition) != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

// Moves a player one frame, stopping at characters and walls and firing map triggers.
void Player::UpdateMovement() {
    BOOL flag;
    s32 state;
    s32 collision;
    BOOL skipsCollision;
    BOOL isStill;
    BOOL isSameXz;
    BOOL check;
    BOOL isMember;
    Vec3 *position;
    if (mKind == 2) {
        UpdateNpcWallPass(this);
    }
    mHit = 0;
    if (ShouldSkipUpdate(this) != FALSE) {
        return;
    }
    if (mUpdateHeld != 0) {
        return;
    }
    position = GetPosition();
    mPrevPos.x = position->x;
    mPrevPos.y = position->y;
    mPrevPos.z = position->z;
    Vec3 oldPos = *GetPosition();
    Vec3 nextPos = ComputeCharacterNextPos(this);
    Vec3 wantedPos = nextPos;
    Vec3 resultPos;
    Vec3 pushedPos;
    Vec3 recentPos;
    mPushedByCharacter = PushPlayerOutOfCharacters(this, &nextPos, &wantedPos);
    // Walls are skipped for a non-player character standing still outside the party, or a stuck member.
    flag = FALSE;
    if (mKind == 2) {
        skipsCollision = TRUE;
        isStill = FALSE;
        isSameXz = FALSE;
        check = FALSE;
        isMember = GetMemberIndex() != 255 ? TRUE : FALSE;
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
            isMember = GetMemberIndex() != 255 ? TRUE : FALSE;
            if (isMember != 0) {
                if (mPassingWalls != 0) {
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
        MoveWithoutCollision(*this, &oldPos, &wantedPos, &resultPos);
    } else {
        // How walls are handled depends on the state: slide, step around, stop, or ignore them.
        state = mState;
        if (state == PLAYER_STATE_REST || state == PLAYER_STATE_TURN || state == PLAYER_STATE_WALK ||
            state == PLAYER_STATE_RUN || state == PLAYER_STATE_RUN_DECEL || state == PLAYER_STATE_LADDER ||
            state == 8 || state == PLAYER_STATE_ARRIVE_WAIT || state == PLAYER_STATE_WALK_IN || state == 0x36 ||
            state == PLAYER_STATE_SLIDE_IN || (u32) (state - PLAYER_STATE_RIDE_MOUNT) <= 2) {
            collision =
                GetProbeCollisionBitsAt(*this, &oldPos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
            collision = (collision & MAP_ATTR_FLOW) != 0 ? collision : 0;
            if ((collision & MAP_ATTR_FLOW) != 0) {
                mHit = MoveAndSlideAlongWalls(*this, &oldPos, &wantedPos, &resultPos);
            } else {
                mHit = MoveAndSidestepAtWalls(*this, &oldPos, &wantedPos, &resultPos);
            }
        } else if (state == PLAYER_STATE_DAMAGE || state == PLAYER_STATE_RIDE_DAMAGE || (u32) (state - 48) <= 2) {
            mHit = MoveAndStopAtHit(*this, &oldPos, &wantedPos, &resultPos);
        } else if (state == PLAYER_STATE_AUTO_RUN) {
            mHit = MoveAndSlideToFreeSide(this, oldPos, wantedPos, &resultPos);
        } else {
            MoveWithoutCollision(*this, &oldPos, &wantedPos, &resultPos);
        }
    }
    // Squeezed between a wall and a character: stay put, or step back if not moving anyway.
    flag = PushPlayerOutOfCharacters(this, &oldPos, &pushedPos);
    if (mHit != 0 && (mPushedByCharacter != 0 || flag != 0)) {
        if (oldPos.x == nextPos.x && oldPos.z == nextPos.z && PopRecentPosition(this, &recentPos) != FALSE) {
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
    EnumInt stateId = (EnumInt) mState;
    if (gPlayerStateFlags[stateId].mFlags[2] != 0) {
        if (TryPassTriggersAndMapEntries(this, &oldPos, &resultPos) == FALSE) {
            resultPos.x = oldPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = oldPos.z;
        }
    }
    mPos.x = resultPos.x;
    mPos.y = resultPos.y;
    mPos.z = resultPos.z;
}

BOOL ModeBase::RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex) {
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestMapChangeByEntry(playerIndex, mapId, recordIndex);
}

// Runs move triggers and map entries for a player's move; FALSE when one of them stops the move.
BOOL TryPassTriggersAndMapEntries(Player *character, Vec3 *oldPos, Vec3 *newPos) {
    s32 moveY;
    s32 moveX;
    Map *map;
    u8 mayChangeMap;
    u8 mayChangeKind100;
    u8 fireTriggers;
    s32 entryIndex;
    MapCollEntry *entry;
    s32 heading;
    BOOL isEntryDirection;
    map = character->mAccessMap;
    if (character->mKind != 1) {
        return TRUE;
    }
    if (character->mControl != NULL) {
        return TRUE;
    }
    mayChangeMap = gPlayerStateFlags[character->mState].mFlags[4];
    mayChangeKind100 = gPlayerStateFlags[character->mState].mFlags[5];
    fireTriggers = gPlayerStateFlags[character->mState].mFlags[3];
    if (CheckMoveTriggers(gMissionState, character->mPartyIndex, map, oldPos, newPos, fireTriggers) != FALSE) {
        return FALSE;
    }
    if (map != NULL) {
        if (IsProbeCellOverridden(*character, oldPos) == FALSE) {
            entryIndex = GetMapCollEntryIndexAt(oldPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mKind != 0x69 && entry->mVariant != 0x69) {
                    moveY = GetCharacterMoveY(character);
                    moveX = GetCharacterMoveX(character);
                    heading = character->GetHeading();
                    isEntryDirection = IsMovingInEntryDirection(entry->mDirection, moveY, moveX, heading);
                    if (isEntryDirection != 0) {
                        if (mayChangeMap == 0) {
                            return FALSE;
                        }
                        return gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex);
                    }
                }
            }
        }
        if (IsProbeCellOverridden(*character, newPos) == FALSE) {
            entryIndex = GetMapCollEntryIndexAt(newPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mKind == 0x69 || entry->mVariant == 0x69) {
                    if (GetVariable(gMissionState, 0x100000) > 0) {
                        if (mayChangeMap != 0) {
                            gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex);
                        }
                        return FALSE;
                    }
                } else if (entry->mDirection == 8) {
                    if (mayChangeMap != 0 || (mayChangeKind100 != 0 && entry->mKind == 100)) {
                        return gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex) !=
                                       FALSE
                                   ? TRUE
                                   : FALSE;
                    }
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}
