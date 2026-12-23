#include "main/code_0202c408.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0203f27c.h"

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
