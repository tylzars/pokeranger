#include "Pokemon/pokemon_data_table.h"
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

PokemonDataTable *gPokemonDataTable;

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

// Icons to show for a species waza (the move drawn by icon_zukanwaza): kind 7 gives 1 to 3 by level.
s32 GetWazaIconCount(PokemonDataTable *table, s32 species) {
    PokemonFieldParams *record = table->mEntries[species].mRecord->mFieldParams;
    u32 level = record->mWazaLevel;
    if (record->mWazaKind == WAZA_KIND_HEAL) {
        if (level < 6) {
            return 1;
        }
        if (level < 16) {
            return 2;
        }
        return 3;
    }
    return level;
}
