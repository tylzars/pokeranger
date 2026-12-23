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

PokemonDataTable *gPokemonDataTable;

#pragma thumb on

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
