#include "main/code_02090d04.h"
#include "main/code_0209442c.h"
#include "main/code_02005400.h"
#include "main/code_020021e8.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e10.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_0200405c.h"
#include "main/code_02091280.h"
#include "main/code_020921a4.h"
#include "main/code_020346f0.h"
#include "main/code_02058084.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020935ec.h"
#include "main/code_02047210.h"
#include "main/code_0206fd84.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_0206549c.h"

#pragma thumb off

BOOL RestoreYakumonoCells(Yakumono *yakumono) {
    Map *map;
    MapCellAttr cell;
    MapMgr *mapMgr;
    Unk0204fc00B *cellOverride;
    Vec3 *position;
    s32 i;
    if (yakumono->mListHead == NULL) {
        return FALSE;
    }
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mCellRectKind == 1 && yakumono->mCellOverrides != NULL) {
        map = yakumono->MapAccess::mUnk_00;
        if (map == NULL) {
            mapMgr = gMapMgr;
            position = yakumono->vfunc_08();
            for (i = 0; i < 4; i++) {
                if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(position) != 0) {
                    map = mapMgr->mMaps[i];
                    goto found;
                }
            }
            map = NULL;
        }
    found:
        for (cellOverride = yakumono->mCellOverrides; cellOverride != NULL; cellOverride = cellOverride->mUnk_04) {
            cell.mCollision = cellOverride->mUnk_08;
            cell.mTerrain = cellOverride->mUnk_0a;
            RestoreMapCell(&yakumono->MapColl::mDisabled, map, &cell, cellOverride);
        }
        FreeMapCellOverrides(yakumono->MapAccess::mUnk_00, (Unk0204fc00B *) yakumono->mCellOverrides);
        yakumono->mCellOverrides = NULL;
        return TRUE;
    }
    return FALSE;
}

void Yakumono::func_v2(CollCommon *other) {}

void Yakumono::ApplyHitArea(HitArea *area) {
    if (area != NULL) {
        BOOL isSelfSpawning = FALSE;
        if (mListEntry != 0) {
            if (mListEntry->mAutoReacts != 0) {
                isSelfSpawning = TRUE;
            }
        }
        if (isSelfSpawning != FALSE) {
            if ((mHitTypeBits & area->mKindBits) != 0) {
                StartYakumonoSpawnAction(this);
            }
        }
    }
}

// Loads what the object needs to work with the Pokemon using it and returns where the Pokemon goes.
Vec3 InitYakumonoAbility(Yakumono *yakumono, Pokemon *pokemon) {
    Vec3 scale;
    Billboard *billboard;
    s32 i;
    yakumono->mUnk_69c = pokemon->GetCharacterId();
    for (i = 0; i < 8; i++) {
        yakumono->mAbilityObjDescs[i] = pokemon->func_02005400(gCharacterObjDescNames[i]);
    }
    yakumono->mSecondBillboard = CreateBillboard(gBillboardPool, yakumono->mAbilityObjDescs[0]);
    SetBillboardColor(yakumono->mSecondBillboard, 0x7fff);
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    billboard = yakumono->mSecondBillboard;
    billboard->mScale.x = scale.x;
    billboard->mScale.y = scale.y;
    billboard->mScale.z = scale.z;
    SetBillboardPosition(yakumono->mSecondBillboard, yakumono->vfunc_08());
    yakumono->mSecondBillboard->mPaletteRow = pokemon->mPaletteRow;
    Vec3 userPosition = *yakumono->vfunc_08();
    if (yakumono->mUnk_69c == 47 || yakumono->mUnk_69c == 48) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    } else if (yakumono->mUnk_69c == 96) {
        SetYakumonoAction(yakumono, 28);
        userPosition.z -= 0x3000;
    } else if (yakumono->mUnk_69c == 203) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    }
    return userPosition;
}

void StartYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mUnk_69c == 47 || yakumono->mUnk_69c == 48) {
        SetYakumonoAction(yakumono, 24);
        user->SetPosition(yakumono->vfunc_08());
        SetCharacterHidden(user, 1);
    }
}

BOOL IsYakumonoAbilityDone(Yakumono *yakumono) {
    return IsYakumonoSecondAnimDone(yakumono);
}

void FinishYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mUnk_69c == 47 || yakumono->mUnk_69c == 48) {
        SetAnim(&yakumono->mSecondBillboard->mAnim, yakumono->mSecondBillboard->mData, 1);
        SetYakumonoAction(yakumono, 27);
        SetCharacterHidden(user, 0);
    } else if (yakumono->mUnk_69c == 96 || yakumono->mUnk_69c == 203) {
        SetYakumonoAction(yakumono, 25);
    }
}

void ReleaseYakumonoAbility(Yakumono *yakumono) {
    if (yakumono->mSecondBillboard != NULL) {
        FreeBillboard(gBillboardPool, yakumono->mSecondBillboard);
        yakumono->mSecondBillboard = NULL;
    }
}

MapYakumonoList::MapYakumonoList() {
    mUnk_0000 = NULL;
}

MapYakumonoList::~MapYakumonoList() {
    Yakumono *p;
    while ((p = mUnk_0000) != NULL) {
        delete p;
    }
}

void AdvanceAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mUnk_0000; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->func_020023b8();
    }
    for (yakumono = list->mUnk_0000; yakumono != NULL; yakumono = yakumono->mNext) {
        CheckYakumonoHits(yakumono);
    }
}

void AnimateAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mUnk_0000; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->UpdateAnim();
    }
}

void DrawAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mUnk_0000; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->DrawCharacter();
    }
}

void DrawAllYakumonoShadows(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mUnk_0000; yakumono != NULL; yakumono = yakumono->mNext) {
        DrawYakumonoShadow(yakumono);
    }
}

s32 Yakumono::IsTriggeredByPlayer() {
    return mTriggeredByPlayer;
}

void Yakumono::SetHelpDoneScriptId(s32 scriptId) {
    mUnk_504 = scriptId;
}

Vec3 Yakumono::func_02002434() {
    Vec3 offset;
    SetVec(&offset, 0, 0x5000, 0);
    return offset;
}

ObjDescEntry **Yakumono::GetObjDescs() {
    return (ObjDescEntry **) mObjDescs;
}

s32 Yakumono::GetSpeciesNo() {
    if (mYakumonoData != NULL) {
        return mYakumonoData->mUnk_04;
    }
    return 0;
}

s32 Yakumono::GetNoInKind() {
    if (mListEntry != NULL) {
        return mListEntry->mYakumonoIndex;
    }
    return 0;
}
