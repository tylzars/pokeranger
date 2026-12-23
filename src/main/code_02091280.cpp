#include "main/code_02091280.h"
#include "main/code_020921a4.h"
#include "main/code_0209215c.h"
#include "main/code_020346f0.h"
#include "main/code_02048acc.h"
#include "main/code_02004058.h"
#include "main/code_020053c8.h"
#include "main/code_020b132c.h"
#include "main/code_020020d4.h"
#include "main/code_02006e10.h"
#include "main/code_020070c8.h"
#include "main/code_02007010.h"
#include "main/code_02058828.h"
#include "main/code_02006dbc.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_02090c28.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_02006fc8.h"
#include "main/code_02058084.h"
#include "main/code_020951d8.h"
#include "main/code_020567c4.h"
#include "main/code_0201dba4.h"
#include "main/code_02005214.h"

#pragma thumb off

// Returns the met reaction that requires the most for this id; some requirements add amounts up.
YakumonoReaction *AddAndFindYakumonoReaction(Yakumono *yakumono, s32 listId, s32 amount) {
    YakumonoReaction *found;
    s32 foundAmount;
    BOOL isEmpty;
    s32 i;
    s32 j;
    if (yakumono->mYakumonoData != NULL && yakumono->mListEntry != NULL) {
        found = NULL;
        foundAmount = 0;
        for (i = 0; i < 4; i++) {
            YakumonoReaction *reaction = &yakumono->mListEntry->mReactions[i];
            YakumonoRequirement *requirement = &yakumono->mYakumonoData->mRequirements[i];
            isEmpty = TRUE;
            for (j = 0; j < 4; j++) {
                if (requirement->mRequiredAmounts[j].mId != 0) {
                    isEmpty = FALSE;
                    break;
                }
            }

            if (isEmpty == FALSE) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    if (listId == requirement->mRequiredAmounts[k].mId) {
                        if (requirement->mAccumulates != 0) {
                            yakumono->mReactionSpawns[i].mTotals[k] += amount;
                            if (yakumono->mReactionSpawns[i].mTotals[k] >= requirement->mRequiredAmounts[k].mAmount) {
                                if (foundAmount < requirement->mRequiredAmounts[k].mAmount) {
                                    foundAmount = requirement->mRequiredAmounts[k].mAmount;
                                    found = reaction;
                                }
                            }
                        } else {
                            if (amount >= requirement->mRequiredAmounts[k].mAmount) {
                                if (foundAmount < requirement->mRequiredAmounts[k].mAmount) {
                                    foundAmount = requirement->mRequiredAmounts[k].mAmount;
                                    found = reaction;
                                }
                            }
                        }
                    }
                }
            }
        }

        return found;
    }
    return NULL;
}

BOOL Yakumono::TryStartReaction(s32 listId, s32 amount, s32 playerIndex) {
    s32 unused;
    YakumonoReaction *reaction;
    if (mState != YAKUMONO_STATE_REST) {
        return FALSE;
    }
    if (CheckRequirement(listId, amount, TRUE) == -1) {
        gModeMgr->SetHelpMessage(playerIndex, 0x12e0063, this, 0, 0);
        mTriggeredByPlayer = 0;
        return FALSE;
    }
    reaction = AddAndFindYakumonoReaction(this, listId, amount);
    if (reaction != NULL) {
        gModeMgr->RequestHelpDone(playerIndex);
        ClearYakumonoTotals(this);
        StartYakumonoReaction(this, reaction, playerIndex);
        mTriggeredByPlayer = 1;
    } else {
        reaction = FindYakumonoEntryById(this, listId);
        gModeMgr->SetHelpMessage(playerIndex, reaction->mNoReactionMessageId, this, 0, 0);
        mTriggeredByPlayer = 0;
    }
    return TRUE;
}

BOOL Yakumono::StartApproachAction() {
    return TRUE;
}

BOOL Yakumono::HasFinishedApproachAction() {
    if (IsTriggeredByPlayer() != FALSE || mState - YAKUMONO_STATE_REACTION_0 <= 3U) {
        return FALSE;
    }
    return TRUE;
}

// A spawn reaction override wins over the list entry; without either the value is 1.
s32 Yakumono::GetReactionValue(s32 listId) {
    YakumonoReaction *reaction;
    if (MapAccess::mAccessMap != NULL) {
        switch (GetSpawnReactionOverride(MapAccess::mAccessMap->mSpawnMgr, mSpawnId)) {
            case 0:
                return YAKUMONO_REACTION_VALUE_ABOVE;
            case 1:
                return YAKUMONO_REACTION_VALUE_UPPER_RIGHT;
            case 2:
                return YAKUMONO_REACTION_VALUE_RIGHT;
            case 3:
                return YAKUMONO_REACTION_VALUE_LOWER_RIGHT;
            case 4:
                return YAKUMONO_REACTION_VALUE_BELOW;
            case 5:
                return YAKUMONO_REACTION_VALUE_LOWER_LEFT;
            case 6:
                return YAKUMONO_REACTION_VALUE_LEFT;
            case 7:
                return YAKUMONO_REACTION_VALUE_UPPER_LEFT;
            case 8:
                return 0;
            case 9:
                return YAKUMONO_REACTION_VALUE_ON_SPOT;
            case 10:
                return YAKUMONO_REACTION_VALUE_NEARER_SIDE;
        }
    }
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        return reaction->mReactionValue;
    }
    return YAKUMONO_REACTION_VALUE_ON_SPOT;
}

Vec3 GetYakumonoReactionOffset(Yakumono *yakumono) {
    Vec3 offset;
    SetVec(&offset, 0, 0, 0);
    if (yakumono->mReaction != NULL) {
        offset.x = yakumono->mReaction->mPointOffsetX << 9;
        offset.y = yakumono->mReaction->mPointOffsetY << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::GetReactionPointOffset(s32 listId) {
    Vec3 offset;
    YakumonoReaction *reaction;
    SetVec(&offset, 0, 0, 0);
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        offset.x = reaction->mPointOffsetX << 9;
        offset.y = reaction->mPointOffsetY << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::GetReactionPoint(s32 listId) {
    Vec3 position;
    Vec3 offset;
    Vec3 *origin = GetPosition();
    position.x = origin->x;
    position.y = origin->y;
    position.z = origin->z;
    offset = GetReactionPointOffset(listId);
    AddToVec(&position, offset);
    return position;
}

Vec3 Yakumono::GetTargetPoint() {
    Vec3 position = *GetPosition();
    if (mListEntry != NULL) {
        position.x += mListEntry->mOffsetX << 9;
        position.y += mListEntry->mOffsetY << 9;
    }
    return position;
}

BOOL Yakumono::TryTouch(s32 playerIndex, s32 mode) {
    Character::TryTouch(playerIndex, mode);
    return TRUE;
}

BOOL Yakumono::TryStartTalkOrScript(s32 playerIndex) {
    return Character::TryStartTalkOrScript(playerIndex);
}

void Yakumono::UpdateTouchArea() {
    ScreenPoint *screenView;
    if (MapAccess::mAccessMap != NULL) {
        ScreenPoint screen = GetMapScreenPosition(&this->MapAccess::mAccessMap, GetPosition());
        s32 x = screen.mX;
        screenView = (ScreenPoint *) (&screen);
        s32 y = screenView->mY;
        s32 offsetX = mDrawDesc->mTouchOffsetX;
        s32 offsetY = mDrawDesc->mTouchOffsetY;
        TPTarget::mScreenX = x + offsetX;
        TPTarget::mScreenY = y - offsetY;
        TPTarget::mTouchDepth = GetPosition()->z;
    }
}

void StartYakumonoReaction(Yakumono *yakumono, YakumonoReaction *reaction, s32 playerIndex) {
    switch (reaction - yakumono->mListEntry->mReactions) {
        case 0:
        default:
            yakumono->mState = YAKUMONO_STATE_REACTION_0;
            break;
        case 1:
            yakumono->mState = YAKUMONO_STATE_REACTION_1;
            break;
        case 2:
            yakumono->mState = YAKUMONO_STATE_REACTION_2;
            break;
        case 3:
            yakumono->mState = YAKUMONO_STATE_REACTION_3;
            break;
    }
    yakumono->mReaction = reaction;
    yakumono->mPlayerIndex = playerIndex;
    if (yakumono->mReaction->mCommands != 0) {
        TryStartYakumonoCommands(yakumono, 1, yakumono->mReaction->mCommands);
    }
    if (yakumono->mReaction->mActionId != 0) {
        SetYakumonoAction(yakumono, yakumono->mReaction->mActionId);
    }
}

void StartYakumonoReactionByIndex(Yakumono *yakumono, s32 reactionIndex, s32 playerIndex) {
    if (yakumono->mState == YAKUMONO_STATE_REST || yakumono->mState == YAKUMONO_STATE_DONE) {
        StartYakumonoReaction(yakumono, &yakumono->mListEntry->mReactions[reactionIndex], playerIndex);
    }
}

BOOL SetYakumonoObjDesc(Yakumono *yakumono, s32 descIndex) {
    s32 i;
    if (SetCharacterObjDesc(yakumono, descIndex) == FALSE) {
        for (i = 0; i < 19; i++) {
            if (yakumono->mObjDescs[i] != NULL) {
                SetCharacterObjDesc(yakumono, i);
                break;
            }
        }
    }
    return TRUE;
}

void SetupYakumonoSecondBillboard(Yakumono *yakumono, s32 descIndex) {
    if (yakumono->mSecondBillboard == 0) {
        if (yakumono->mObjDescs[descIndex] != NULL) {
            yakumono->mSecondBillboard = CreateBillboard(gBillboardPool, yakumono->mObjDescs[descIndex]);
        }
    }
    if (yakumono->mAbilityPokemonId != 0) {
        if (yakumono->mAbilityObjDescs[descIndex] != NULL) {
            SetBillboardDataAndRestart(*yakumono->mSecondBillboard, yakumono->mAbilityObjDescs[descIndex]);
        }
    }
    if (yakumono->mSecondBillboard != NULL) {
        Vec3 scale;
        s32 scaleFactor;
        SetBillboardColor(*yakumono->mSecondBillboard, 0x7fff);
        scaleFactor = yakumono->mDrawDesc->mScalePercent;
        if (scaleFactor == 100) {
            scaleFactor = 0x1000;
        } else {
            scaleFactor = (scaleFactor << 12) / 100;
        }
        SetVec(&scale, scaleFactor << 4, scaleFactor << 4, 0x1000);
        Billboard *billboard = yakumono->mSecondBillboard;
        billboard->mScale.x = scale.x;
        billboard->mScale.y = scale.y;
        billboard->mScale.z = scale.z;
        SetBillboardPosition(*yakumono->mSecondBillboard, *yakumono->GetPosition());
        yakumono->mSecondBillboard->mPaletteRow = yakumono->mPaletteRow;
    }
}

// TRUE when there is no second billboard or its animation is ending.
BOOL IsYakumonoSecondAnimDone(Yakumono *yakumono) {
    Billboard *billboard = yakumono->mSecondBillboard;
    if (billboard == NULL) {
        return TRUE;
    }
    return billboard->mAnim.IsAnimEnding(billboard->mData);
}

void SetYakumonoSecondAnimPaused(Yakumono *yakumono, BOOL paused) {
    Billboard *billboard = yakumono->mSecondBillboard;
    if (billboard == NULL) {
        return;
    }
    if (paused != 0) {
        billboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    } else {
        billboard->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    }
}

// Switches a yakumono to an action, setting its sprite set, heading or second sprite.
void SetYakumonoAction(Yakumono *yakumono, s32 actionId) {
    yakumono->mActionId = actionId;
    yakumono->mFacingMode = FACING_MODE_NONE;
    yakumono->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    if (actionId == 1) {
        SetYakumonoObjDesc(yakumono, 0);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 2) {
        SetYakumonoObjDesc(yakumono, 1);
    } else if (actionId == 3) {
        SetYakumonoObjDesc(yakumono, 2);
        SetupYakumonoSecondBillboard(yakumono, 3);
    } else if (actionId == 4) {
        SetYakumonoObjDesc(yakumono, 4);
    } else if (actionId == 5) {
        SetYakumonoObjDesc(yakumono, 5);
    } else if (actionId == 6) {
        SetYakumonoObjDesc(yakumono, 6);
    } else if (actionId == 7) {
        SetYakumonoObjDesc(yakumono, 7);
    } else if (actionId == 19) {
        SetYakumonoObjDesc(yakumono, 15);
    } else if (actionId == 21) {
        SetYakumonoObjDesc(yakumono, 17);
    } else if (actionId == 10) {
        SetYakumonoObjDesc(yakumono, 8);
    } else if (actionId == 20) {
        SetYakumonoObjDesc(yakumono, 16);
    } else if (actionId == 22) {
        SetYakumonoObjDesc(yakumono, 18);
    } else if (actionId == 8) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 9) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 11) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 12) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 13) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 14) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 15) {
        SetYakumonoObjDesc(yakumono, 11);
    } else if (actionId == 16) {
        SetYakumonoObjDesc(yakumono, 12);
    } else if (actionId == 17) {
        SetYakumonoObjDesc(yakumono, 13);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags |= SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 18) {
        SetYakumonoObjDesc(yakumono, 14);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 23) {
        SetupYakumonoSecondBillboard(yakumono, 0);
    } else if (actionId == 24) {
        SetupYakumonoSecondBillboard(yakumono, 1);
    } else if (actionId == 25) {
        SetupYakumonoSecondBillboard(yakumono, 2);
    } else if (actionId == 26) {
        SetupYakumonoSecondBillboard(yakumono, 2);
    } else if (actionId == 27) {
        SetupYakumonoSecondBillboard(yakumono, 4);
    } else if (actionId == 28) {
        SetupYakumonoSecondBillboard(yakumono, 5);
    } else if (actionId == 29) {
        SetupYakumonoSecondBillboard(yakumono, 6);
    } else if (actionId == 30) {
        SetupYakumonoSecondBillboard(yakumono, 7);
    }
}

BOOL TryStartYakumonoCommands(Yakumono *yakumono, s32 channel, AnimChannelCommand *commands) {
    if (commands == NULL) {
        return FALSE;
    }
    StartYakumonoCommands(&yakumono->mCommandRunner, channel, commands, yakumono);
    return TRUE;
}

BOOL TryStartYakumonoAnim(Yakumono *yakumono, s32 channel, s32 animId) {
    if (animId > 0 && animId < 23) {
        AnimChannelCommand *commands = gYakumonoCsv->mAnimList[animId].mCommands;
        if (commands == NULL) {
            return FALSE;
        }
        TryStartYakumonoCommands(yakumono, channel, commands);
        return TRUE;
    }
    return FALSE;
}

void StartYakumonoAnim(Yakumono *yakumono, s32 animId) {
    TryStartYakumonoAnim(yakumono, 0, animId);
}

// TRUE when the first command channel has nothing left to run.
BOOL IsYakumonoAnimFinished(Yakumono *yakumono) {
    if (yakumono->mCommandRunner.mChannels[0].mCommand == NULL) {
        return TRUE;
    }
    if (yakumono->mCommandRunner.mChannels[0].mWaitTimer == -1) {
        s32 commandOp = yakumono->mCommandRunner.mChannels[0].mCommand->mOp;
        BOOL finished = TRUE;
        if (commandOp != 2 && commandOp != 24) {
            finished = FALSE;
        }
        return finished;
    }
    return FALSE;
}

static inline Map *FindOverrideYakumonoMap(Yakumono *yakumono) {
    MapMgr *mapMgr = gMapMgr;
    Vec3 *position = yakumono->GetPosition();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

// Overrides the map cells the object covers.
BOOL OverrideYakumonoCells(Yakumono *yakumono) {
    Map *map;
    if ((yakumono->mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
        return FALSE;
    }
    if (yakumono->mListHead == NULL) {
        return FALSE;
    }
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mCellRectKind == CELL_RECT_KIND_OVERRIDE) {
        map = yakumono->MapAccess::mAccessMap;
        if (map == NULL) {
            map = FindOverrideYakumonoMap(yakumono);
        }
        if (yakumono->mCellOverrides == NULL) {
            Vec3 center = *yakumono->GetPosition();
            MapCellOverride *cellOverride;
            s32 minCellX;
            s32 maxCellX;
            s32 minCellZ;
            s32 maxCellZ;
            s32 cellZ;
            s32 cellX;
            yakumono->mCellAttr.mCollision = yakumono->mListEntry->mCellCollision;
            yakumono->mCellAttr.mTerrain = yakumono->mListEntry->mCellTerrain;
            minCellX = (center.x + (yakumono->mListEntry->mCellRectMinX << 9)) / 0x1000;
            maxCellX = (center.x + (yakumono->mListEntry->mCellRectMaxX << 9)) / 0x1000;
            minCellZ = (center.z - (yakumono->mListEntry->mCellRectMinZ << 9)) / 0x1000;
            maxCellZ = (center.z - (yakumono->mListEntry->mCellRectMaxZ << 9)) / 0x1000;
            yakumono->mCellOverrides = AllocMapCellOverrides(yakumono->MapAccess::mAccessMap,
                                                             (maxCellZ - minCellZ + 1) * (maxCellX - minCellX + 1));
            cellOverride = yakumono->mCellOverrides;
            for (cellZ = minCellZ; cellZ <= maxCellZ; cellZ++) {
                for (cellX = minCellX; cellX <= maxCellX; cellX++) {
                    cellOverride->mCol = cellX;
                    cellOverride->mRow = cellZ;
                    cellOverride->mAttr = &yakumono->mCellAttr;
                    cellOverride = cellOverride->mNext;
                }
            }
        }
        {
            MapCellOverride *entry;
            MapCellAttr cell;
            for (entry = yakumono->mCellOverrides; entry != NULL; entry = entry->mNext) {
                cell.mCollision = entry->mCol;
                cell.mTerrain = entry->mRow;
                yakumono->OverrideMapCell(map, &cell, entry);
            }
        }
        return TRUE;
    }
    return FALSE;
}
