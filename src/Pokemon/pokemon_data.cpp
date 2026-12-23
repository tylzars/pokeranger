#include "Pokemon/pokemon_data.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Pokemon/waza_icon_count.h"
#include "File/compressible_file.h"

PokemonDataTable *gPokemonDataTable;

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
        return 3;
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        return 4;
    }
    return 0;
}

// Loads the Pokemon, type line and experience files.
PokemonDataTable::PokemonDataTable() {
    CompressibleFile file;
    DataFile parsed;
    u32 size;
    void *buffer;
    gPokemonDataTable = this;
    InitAndOpenFile(&file, "pokemon/pokemon_csv");
    mPokemonCsv = AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mPokemonCsv, 0);
    size = GetFileDataSize(&file);
    buffer = mPokemonCsv;
    ClearDataFile(&parsed);
    LoadDataFileData(&parsed, buffer, size);
    mEntries = (PokemonDataEntry *) FindDataFileEntry(&parsed, "pokemon");
    OpenCompressibleFile(&file, "pokemon/typeline_csv.dat");
    mTypeLines = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mTypeLines, 0);
    OpenCompressibleFile(&file, "pokemon/experience_csv.dat");
    mExperienceData = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mExperienceData, 0);
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

PokemonDataTable::~PokemonDataTable() {
    gPokemonDataTable = NULL;
    FreeBlock(mExperienceData);
    FreeBlock(mTypeLines);
    FreeBlock(mPokemonCsv);
    mEntries = NULL;
}

BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species) {
    if (table->IsExcludedSpecies(species) == FALSE) {
        return TRUE;
    }
    return FALSE;
}

// Species 191 and 193 are left out of follower searches and member counts.
BOOL PokemonDataTable::IsExcludedSpecies(s32 species) {
    if (species == SPECIES_PLUSLE_PARTNER || species == SPECIES_MINUN_PARTNER) {
        return TRUE;
    }
    return FALSE;
}
