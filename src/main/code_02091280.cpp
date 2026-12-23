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
#include "main/code_02058918.h"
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

#pragma thumb off

// Returns the met reaction that requires the most for this id; some requirements add amounts up.
Unk02092d04L *AddAndFindYakumonoReaction(Yakumono *yakumono, s32 listId, s32 amount) {
    Unk02092d04L *found;
    s32 foundAmount;
    BOOL isEmpty;
    s32 i;
    s32 j;
    if (yakumono->mUnk_490 != NULL && yakumono->mUnk_494 != NULL) {
        found = NULL;
        foundAmount = 0;
        for (i = 0; i < 4; i++) {
            Unk02092d04L *reaction = &yakumono->mUnk_494->mUnk_38[i];
            YakumonoRequirement *requirement = &yakumono->mUnk_490->mUnk_20[i];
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
                            yakumono->mUnk_5d4[i].mUnk_00[k] += amount;
                            if (yakumono->mUnk_5d4[i].mUnk_00[k] >= requirement->mRequiredAmounts[k].mAmount) {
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

s32 Yakumono::func_02002328(s32 listId, s32 amount, s32 playerIndex) {
    s32 r;
    Unk02092d04L *reaction;
    if (mUnk_50c != 1) {
        return 0;
    }
    if (func_02002324(listId, amount, 1) == -1) {
        data_020f18c8->vfunc_32(playerIndex, 0x12e0063, this, 0, 0);
        mUnk_4f2 = 0;
        return 0;
    }
    reaction = AddAndFindYakumonoReaction(this, listId, amount);
    if (reaction != NULL) {
        data_020f18c8->vfunc_67(playerIndex);
        ClearYakumonoTotals(this);
        StartYakumonoReaction(this, reaction, playerIndex);
        mUnk_4f2 = 1;
    } else {
        reaction = FindYakumonoEntryById(this, listId);
        data_020f18c8->vfunc_32(playerIndex, reaction->mUnk_00, this, 0, 0);
        mUnk_4f2 = 0;
    }
    return 1;
}

s32 Yakumono::func_02002314() {
    return 1;
}

s32 Yakumono::func_0200231c() {
    if (func_02002318() != 0 || mUnk_50c - 2 <= 3U) {
        return 0;
    }
    return 1;
}

s32 Yakumono::func_0200233c(s32 listId) {
    Unk02092d04L *reaction;
    if (MapAccess::mUnk_00 != NULL) {
        switch (func_020589d4(MapAccess::mUnk_00->mUnk_19e4, mUnk_516)) {
            case 0:
                return 4;
            case 1:
                return 7;
            case 2:
                return 3;
            case 3:
                return 9;
            case 4:
                return 5;
            case 5:
                return 8;
            case 6:
                return 2;
            case 7:
                return 6;
            case 8:
                return 0;
            case 9:
                return 1;
            case 10:
                return 10;
        }
    }
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        return reaction->mUnk_1c;
    }
    return 1;
}

Vec3 GetYakumonoReactionOffset(Yakumono *yakumono) {
    Vec3 offset;
    SetVec(&offset, 0, 0, 0);
    if (yakumono->mUnk_51c != NULL) {
        offset.x = yakumono->mUnk_51c->mUnk_08 << 9;
        offset.y = yakumono->mUnk_51c->mUnk_0a << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::func_02002374(s32 listId) {
    Vec3 offset;
    Unk02092d04L *reaction;
    SetVec(&offset, 0, 0, 0);
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        offset.x = reaction->mUnk_08 << 9;
        offset.y = reaction->mUnk_0a << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::func_02002354(s32 listId) {
    Vec3 position;
    Vec3 offset;
    Vec3 *origin = vfunc_08();
    position.x = origin->x;
    position.y = origin->y;
    position.z = origin->z;
    offset = func_02002374(listId);
    AddToVec(&position, &offset);
    return position;
}

Vec3 Yakumono::func_02002398() {
    Vec3 position = *vfunc_08();
    if (mUnk_494 != NULL) {
        position.x += mUnk_494->mUnk_16 << 9;
        position.y += mUnk_494->mUnk_18 << 9;
    }
    return position;
}

s32 Yakumono::func_v70(s32 a, s32 b) {
    Character::func_v70(a, b);
    return 1;
}

s32 Yakumono::func_02003e88(s32 a) {
    return Character::func_02003e88(a);
}

void Yakumono::vfunc_14() {
    Unk02040018F *screenView;
    if (MapAccess::mUnk_00 != NULL) {
        Unk02040018F screen = GetMapScreenPosition(&this->MapAccess::mUnk_00, vfunc_08());
        s32 x = screen.mUnk_00;
        screenView = (Unk02040018F *) (&screen);
        s32 y = screenView->mUnk_04;
        s32 offsetX = mUnk_498->mUnk_14;
        s32 offsetY = mUnk_498->mUnk_15;
        TPTarget::mUnk_18 = x + offsetX;
        TPTarget::mUnk_1c = y - offsetY;
        TPTarget::mUnk_20 = vfunc_08()->z;
    }
}

void StartYakumonoReaction(Yakumono *yakumono, Unk02092d04L *reaction, s32 playerIndex) {
    switch (reaction - yakumono->mUnk_494->mUnk_38) {
        case 0:
        default:
            yakumono->mUnk_50c = 2;
            break;
        case 1:
            yakumono->mUnk_50c = 3;
            break;
        case 2:
            yakumono->mUnk_50c = 4;
            break;
        case 3:
            yakumono->mUnk_50c = 5;
            break;
    }
    yakumono->mUnk_51c = reaction;
    yakumono->mUnk_51a = playerIndex;
    if (yakumono->mUnk_51c->mUnk_0c != 0) {
        TryStartYakumonoCommands(yakumono, 1, yakumono->mUnk_51c->mUnk_0c);
    }
    if (yakumono->mUnk_51c->mUnk_10 != 0) {
        SetYakumonoAction(yakumono, yakumono->mUnk_51c->mUnk_10);
    }
}

void StartYakumonoReactionByIndex(Yakumono *yakumono, s32 reactionIndex, s32 playerIndex) {
    if (yakumono->mUnk_50c == 1 || yakumono->mUnk_50c == 6) {
        StartYakumonoReaction(yakumono, &yakumono->mUnk_494->mUnk_38[reactionIndex], playerIndex);
    }
}

BOOL SetYakumonoObjDesc(Yakumono *yakumono, s32 descIndex) {
    s32 i;
    if (func_020053c8(yakumono, descIndex) == 0) {
        for (i = 0; i < 19; i++) {
            if (yakumono->mUnk_650[i] != NULL) {
                func_020053c8(yakumono, i);
                break;
            }
        }
    }
    return TRUE;
}

void SetupYakumonoSecondBillboard(Yakumono *yakumono, s32 descIndex) {
    if (yakumono->mUnk_5c0 == 0) {
        if (yakumono->mUnk_650[descIndex] != NULL) {
            yakumono->mUnk_5c0 = CreateBillboard(gBillboardPool, yakumono->mUnk_650[descIndex]);
        }
    }
    if (yakumono->mUnk_69c != 0) {
        if (yakumono->mUnk_6a0[descIndex] != NULL) {
            SetBillboardDataAndRestart(yakumono->mUnk_5c0, yakumono->mUnk_6a0[descIndex]);
        }
    }
    if (yakumono->mUnk_5c0 != NULL) {
        Vec3 scale;
        s32 scaleFactor;
        SetBillboardColor(yakumono->mUnk_5c0, 0x7fff);
        scaleFactor = yakumono->mUnk_498->mUnk_04;
        if (scaleFactor == 100) {
            scaleFactor = 0x1000;
        } else {
            scaleFactor = (scaleFactor << 12) / 100;
        }
        SetVec(&scale, scaleFactor << 4, scaleFactor << 4, 0x1000);
        Billboard *billboard = yakumono->mUnk_5c0;
        billboard->mUnk_70 = scale.x;
        billboard->mUnk_74 = scale.y;
        billboard->mUnk_78 = scale.z;
        SetBillboardPosition(yakumono->mUnk_5c0, yakumono->vfunc_08());
        yakumono->mUnk_5c0->mUnk_87 = yakumono->mUnk_87;
    }
}

// TRUE when there is no second billboard or its animation is ending.
BOOL IsYakumonoSecondAnimDone(Yakumono *yakumono) {
    Billboard *billboard = yakumono->mUnk_5c0;
    if (billboard == NULL) {
        return TRUE;
    }
    return IsAnimEnding(&billboard->mUnk_2a0, billboard->mUnk_30);
}

void SetYakumonoSecondAnimPaused(Yakumono *yakumono, s32 paused) {
    Billboard *billboard = yakumono->mUnk_5c0;
    if (billboard == NULL) {
        return;
    }
    if (paused != 0) {
        billboard->mUnk_2a0.mFlags |= ANIM_FLAG_PAUSED;
    } else {
        billboard->mUnk_2a0.mFlags &= ~ANIM_FLAG_PAUSED;
    }
}

void SetYakumonoAction(Yakumono *yakumono, s32 actionId) {
    yakumono->mUnk_500 = actionId;
    yakumono->mUnk_404 = 0;
    yakumono->mUnk_2a0.mFlags &= ~ANIM_FLAG_PAUSED;
    if (actionId == 1) {
        SetYakumonoObjDesc(yakumono, 0);
        if (yakumono->mUnk_4f8 != NULL) {
            yakumono->mUnk_4f8->mFlags &= ~4;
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
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(0x1922);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 9) {
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(-6434);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 11) {
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(0x1922);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 12) {
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(-6434);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 13) {
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(0x1922);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 14) {
        yakumono->mUnk_404 = 4;
        yakumono->func_02002494(-6434);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 15) {
        SetYakumonoObjDesc(yakumono, 11);
    } else if (actionId == 16) {
        SetYakumonoObjDesc(yakumono, 12);
    } else if (actionId == 17) {
        SetYakumonoObjDesc(yakumono, 13);
        if (yakumono->mUnk_4f8 != NULL) {
            yakumono->mUnk_4f8->mFlags |= 4;
        }
    } else if (actionId == 18) {
        SetYakumonoObjDesc(yakumono, 14);
        if (yakumono->mUnk_4f8 != NULL) {
            yakumono->mUnk_4f8->mFlags &= ~4;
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
    if (commands == 0) {
        return FALSE;
    }
    func_02095240(&yakumono->mUnk_520, channel, commands, yakumono);
    return TRUE;
}

BOOL TryStartYakumonoAnim(Yakumono *yakumono, s32 channel, s32 animId) {
    if (animId > 0 && animId < 23) {
        AnimChannelCommand *commands = gYakumonoCsv->mAnimList[animId].mCommands;
        if (commands == 0) {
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
    if (yakumono->mUnk_520.mUnk_00[0].mCommand == NULL) {
        return TRUE;
    }
    if (yakumono->mUnk_520.mUnk_00[0].mWaitTimer == -1) {
        s32 commandOp = yakumono->mUnk_520.mUnk_00[0].mCommand->mOp;
        BOOL finished = TRUE;
        if (commandOp != 2 && commandOp != 24) {
            finished = FALSE;
        }
        return finished;
    }
    return FALSE;
}

// Overrides the map cells the object covers.
BOOL OverrideYakumonoCells(Yakumono *yakumono) {
    Unk02003260C *map;
    if ((yakumono->mUnk_418 & 4) != 0) {
        return FALSE;
    }
    if (yakumono->mUnk_480 == NULL) {
        return FALSE;
    }
    if (yakumono->mUnk_494 != NULL && yakumono->mUnk_494->mUnk_23 == 1) {
        map = (Unk02003260C *) yakumono->MapAccess::mUnk_00;
        if (map == NULL) {
            MapMgr *mapMgr = data_020f44bc;
            Vec3 *position = yakumono->vfunc_08();
            s32 i;
            for (i = 0; i < 4; i++) {
                if (mapMgr->mUnk_6f1c[i] != NULL) {
                    if (mapMgr->mUnk_6f1c[i]->vfunc_34(position) != 0) {
                        map = mapMgr->mUnk_6f1c[i];
                        goto found;
                    }
                }
            }
            map = NULL;
        }
    found:
        if (yakumono->mUnk_644 == NULL) {
            Vec3 center = *yakumono->vfunc_08();
            Unk0204fc00B *cellOverride;
            s32 minCellX;
            s32 maxCellX;
            s32 minCellZ;
            s32 maxCellZ;
            s32 cellZ;
            s32 cellX;
            yakumono->mUnk_648.mCollision = yakumono->mUnk_494->mUnk_24;
            yakumono->mUnk_648.mTerrain = yakumono->mUnk_494->mUnk_28;
            minCellX = (center.x + (yakumono->mUnk_494->mUnk_2e << 9)) / 0x1000;
            maxCellX = (center.x + (yakumono->mUnk_494->mUnk_30 << 9)) / 0x1000;
            minCellZ = (center.z - (yakumono->mUnk_494->mUnk_32 << 9)) / 0x1000;
            maxCellZ = (center.z - (yakumono->mUnk_494->mUnk_34 << 9)) / 0x1000;
            yakumono->mUnk_644 =
                func_0204fc00(yakumono->MapAccess::mUnk_00, (maxCellZ - minCellZ + 1) * (maxCellX - minCellX + 1));
            cellOverride = yakumono->mUnk_644;
            for (cellZ = minCellZ; cellZ <= maxCellZ; cellZ++) {
                for (cellX = minCellX; cellX <= maxCellX; cellX++) {
                    cellOverride->mUnk_08 = cellX;
                    cellOverride->mUnk_0a = cellZ;
                    cellOverride->mUnk_0c = &yakumono->mUnk_648;
                    cellOverride = cellOverride->mUnk_04;
                }
            }
        }
        {
            Unk0204fc00B *entry;
            MapCellAttr cell;
            for (entry = yakumono->mUnk_644; entry != NULL; entry = entry->mUnk_04) {
                cell.mCollision = entry->mUnk_08;
                cell.mTerrain = entry->mUnk_0a;
                OverrideMapCell(&yakumono->MapColl::mDisabled, map, &cell, entry);
            }
        }
        return TRUE;
    }
    return FALSE;
}
