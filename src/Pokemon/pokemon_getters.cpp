#include "Pokemon/pokemon_data.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_relocate.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "file_open_read_and_seek.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/waza_icon_count.h"

#pragma thumb on

BOOL Pokemon::CanCollideWithPlayer() {
    return TRUE;
}

s32 Pokemon::GetShapeScale() {
    return 0x1000;
}

template <> void HSN::ObjLink<Pokemon>::AddToList() {
    AddToListEnd();
}

s32 Pokemon::GetLineTypeExtraValue() {
    return mRecord->mCaptureParams->mLineTypeExtraValue;
}

s32 Pokemon::GetLineTypeValue() {
    return mRecord->mCaptureParams->mLineTypeValue;
}

s32 Pokemon::GetWazaLevel() {
    return mRecord->mFieldParams->mWazaLevel;
}

u32 Pokemon::GetWazaKind() {
    return mRecord->mFieldParams->mWazaKind;
}

void Pokemon::SetHeading(s32 heading) {
    mCharacterHeading = heading;
    mHeading = heading;
}

s32 Pokemon::GetHeading() {
    return mHeading;
}

ObjDescEntry **Pokemon::GetObjDescs() {
    return &mStandDesc;
}

s32 Pokemon::GetSpawnMapId() {
    return mSpawnMapId;
}

s32 Pokemon::GetSpawnId() {
    return mSpawnId;
}

s32 Pokemon::GetCharacterPartyIndex() {
    return mPartyIndex;
}

s32 Pokemon::GetNameNo() {
    if (mRecord != NULL) {
        return mRecord->mSpeciesNo;
    }
    return 1;
}

s32 Pokemon::GetNoInKind() {
    if (mRecord != NULL) {
        return mRecord->mSpeciesNo;
    }
    return 0;
}

s32 Pokemon::GetCharacterKind() {
    if (mKind == POKEMON_KIND_FIELD) {
        return CHARACTER_KIND_FIELD_POKEMON;
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        return CHARACTER_KIND_FOLLOWER;
    }
    return CHARACTER_KIND_OTHER;
}
