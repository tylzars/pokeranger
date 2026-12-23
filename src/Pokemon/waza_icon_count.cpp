#include "Pokemon/waza_icon_count.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Pokemon/hit_rate.h"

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
