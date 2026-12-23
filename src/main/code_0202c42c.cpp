#include "main/code_0202c42c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0202cb30.h"
#include "main/code_0203f27c.h"
#include "main/code_020148d4.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_020b44a0.h"

PokemonDataTable *gPokemonDataTable;

#pragma thumb on

static inline BOOL IsPokemonDataFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetPokemonDataFileBytes(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

s32 Pokemon::vfunc_3() {
    return 1;
}

s32 Pokemon::vfunc_7() {
    return 0x1000;
}

template <> void HSN::ObjLink<Pokemon>::func_v5() {
    func_v7();
}

s32 Pokemon::func_02002348() {
    return mRecord->mUnk_30->mUnk_0e;
}

s32 Pokemon::func_02002344() {
    return mRecord->mUnk_30->mUnk_0d;
}

s32 Pokemon::func_02002304() {
    return mRecord->mUnk_2c->mUnk_09;
}

u32 Pokemon::func_02002300() {
    return mRecord->mUnk_2c->mUnk_08;
}

void Pokemon::func_02002494(s32 heading) {
    mCharacterHeading = heading;
    mHeading = heading;
}

s32 Pokemon::func_020024a0() {
    return mHeading;
}

ObjDescEntry **Pokemon::GetObjDescs() {
    return (ObjDescEntry **) &mUnk_4bc;
}

s32 Pokemon::func_020022ec() {
    return mSpawnMapId;
}

s32 Pokemon::GetSpawnId() {
    return mSpawnId;
}

s32 Pokemon::GetCharacterPartyIndex() {
    return mUnk_4b0;
}

s32 Pokemon::func_020022f0() {
    if (mRecord != NULL) {
        return mRecord->mUnk_22;
    }
    return 1;
}

s32 Pokemon::func_020022cc() {
    if (mRecord != NULL) {
        return mRecord->mUnk_22;
    }
    return 0;
}

s32 Pokemon::GetCharacterKind() {
    if (mKind == 0) {
        return 3;
    }
    if (mKind == 1) {
        return 4;
    }
    return 0;
}

// Loads the Pokemon, type line and experience files.
PokemonDataTable *LoadPokemonDataTable(PokemonDataTable *table) {
    CompressibleFile file;
    DataFile parsed;
    u32 size;
    void *buffer;
    gPokemonDataTable = table;
    InitAndOpenFile(&file, "pokemon/pokemon_csv");
    table->mPokemonCsv = AllocBlock(GetPokemonDataFileBytes(&file, 1));
    ReadFileData(&file, table->mPokemonCsv, 0);
    size = GetFileDataSize(&file);
    buffer = table->mPokemonCsv;
    ClearDataFile(&parsed);
    LoadDataFileData(&parsed, buffer, size);
    table->mEntries = (PokemonDataEntry *) FindDataFileEntry(&parsed, "pokemon");
    OpenCompressibleFile(&file, "pokemon/typeline_csv.dat");
    table->mTypeLines = (u8 *) AllocBlock(GetPokemonDataFileBytes(&file, 1));
    ReadFileData(&file, table->mTypeLines, 0);
    OpenCompressibleFile(&file, "pokemon/experience_csv.dat");
    table->mExperienceData = AllocBlock(GetPokemonDataFileBytes(&file, 1));
    ReadFileData(&file, table->mExperienceData, 0);
    if (IsPokemonDataFileOpen(&file)) {
        FS_CloseFile(&file);
    }
    return table;
}

PokemonDataTable *ReleasePokemonDataTable(PokemonDataTable *table) {
    gPokemonDataTable = NULL;
    FreeBlock(table->mExperienceData);
    FreeBlock(table->mTypeLines);
    FreeBlock(table->mPokemonCsv);
    table->mEntries = NULL;
    return table;
}

BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species) {
    if (IsExcludedSpecies(table, species) == 0) {
        return TRUE;
    }
    return FALSE;
}

// Species 191 and 193 are left out of follower searches and member counts.
BOOL IsExcludedSpecies(void *table, s32 species) {
    if (species == 191 || species == 193) {
        return TRUE;
    }
    return FALSE;
}
