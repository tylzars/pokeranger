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

static inline Map *FindRestoreYakumonoMap(Yakumono *yakumono) {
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

BOOL RestoreYakumonoCells(Yakumono *yakumono) {
    Map *map;
    MapCellAttr cell;
    MapCellOverride *cellOverride;
    if (yakumono->mListHead == NULL) {
        return FALSE;
    }
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mCellRectKind == CELL_RECT_KIND_OVERRIDE &&
        yakumono->mCellOverrides != NULL) {
        map = yakumono->MapAccess::mAccessMap;
        if (map == NULL) {
            map = FindRestoreYakumonoMap(yakumono);
        }
        for (cellOverride = yakumono->mCellOverrides; cellOverride != NULL; cellOverride = cellOverride->mNext) {
            cell.mCollision = cellOverride->mCol;
            cell.mTerrain = cellOverride->mRow;
            yakumono->RestoreMapCell(map, &cell, cellOverride);
        }
        FreeMapCellOverrides(yakumono->MapAccess::mAccessMap, yakumono->mCellOverrides);
        yakumono->mCellOverrides = NULL;
        return TRUE;
    }
    return FALSE;
}

void Yakumono::OnCollide(CollCommon *other) {}

void Yakumono::ApplyHitArea(HitArea *area) {
    if (area != NULL) {
        BOOL isSelfSpawning = FALSE;
        if (mListEntry != NULL) {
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
    yakumono->mAbilityPokemonId = pokemon->GetCharacterId();
    for (i = 0; i < 8; i++) {
        yakumono->mAbilityObjDescs[i] = pokemon->FindPokemonDataFileRefEntry(gCharacterObjDescNames[i]);
    }
    yakumono->mSecondBillboard = CreateBillboard(gBillboardPool, yakumono->mAbilityObjDescs[0]);
    SetBillboardColor(*yakumono->mSecondBillboard, 0x7fff);
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    billboard = yakumono->mSecondBillboard;
    billboard->mScale.x = scale.x;
    billboard->mScale.y = scale.y;
    billboard->mScale.z = scale.z;
    SetBillboardPosition(*yakumono->mSecondBillboard, *yakumono->GetPosition());
    yakumono->mSecondBillboard->mPaletteRow = pokemon->mPaletteRow;
    Vec3 userPosition = *yakumono->GetPosition();
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    } else if (yakumono->mAbilityPokemonId == SPECIES_KABIGON) {
        SetYakumonoAction(yakumono, 28);
        userPosition.z -= 0x3000;
    } else if (yakumono->mAbilityPokemonId == SPECIES_BANEBOO) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    }
    return userPosition;
}

void StartYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetYakumonoAction(yakumono, 24);
        user->SetPosition(yakumono->GetPosition());
        SetCharacterHidden(user, 1);
    }
}

BOOL IsYakumonoAbilityDone(Yakumono *yakumono) {
    return IsYakumonoSecondAnimDone(yakumono);
}

void FinishYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetAnim(&yakumono->mSecondBillboard->mAnim, yakumono->mSecondBillboard->mData, 1);
        SetYakumonoAction(yakumono, 27);
        SetCharacterHidden(user, 0);
    } else if (yakumono->mAbilityPokemonId == SPECIES_KABIGON || yakumono->mAbilityPokemonId == SPECIES_BANEBOO) {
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
    mHead = NULL;
}

MapYakumonoList::~MapYakumonoList() {
    Yakumono *yakumono;
    while ((yakumono = mHead) != NULL) {
        delete yakumono;
    }
}

void AdvanceAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->UpdateCurrentState();
    }
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        CheckYakumonoHits(yakumono);
    }
}

void AnimateAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->UpdateAnim();
    }
}

void DrawAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->DrawCharacter();
    }
}

void DrawAllYakumonoShadows(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        DrawYakumonoShadow(yakumono);
    }
}

BOOL Yakumono::IsTriggeredByPlayer() {
    return mTriggeredByPlayer;
}

void Yakumono::SetHelpDoneScriptId(s32 scriptId) {
    mHelpDoneScriptId = scriptId;
}

Vec3 Yakumono::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, 0x5000, 0);
    return offset;
}

ObjDescEntry **Yakumono::GetObjDescs() {
    return mObjDescs;
}

s32 Yakumono::GetNameNo() {
    if (mYakumonoData != NULL) {
        return mYakumonoData->mNameTextId;
    }
    return 0;
}

s32 Yakumono::GetNoInKind() {
    if (mListEntry != NULL) {
        return mListEntry->mYakumonoIndex;
    }
    return 0;
}
