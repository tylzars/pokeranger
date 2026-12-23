#include "Mission/mission_load_and_play_stats.h"
#include "types.h"
#include "Mission/mission_data_and_triggers.h"
#include "Map/map_bg.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "processor_copy_and_fill_loops.h"
#include "string_length_count.h"
#include "Character/character_mgr.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/play_stats.h"
#include "Mission/mission_file_load.h"
#include "Character/spawns_from_character.h"
#include "Map/spawn_slot.h"
#include "Yakumono/yakumono.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_talk.h"

s32 ConvertWalkedDistance(s64 value) {
    s64 result = (value >> 9) / 32;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

s32 ConvertRiddenDistance(s64 value) {
    s64 result = (value >> 9) / 48;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

// First step from the total line length stat to the number shown.
s32 ConvertLineLength(s64 value) {
    return (u64) ((value >> 12) * 62) / 0xa00;
}

void ClearStoredPlayStats(StoredPlayStats *stored) {
    MI_CpuFill8(stored, 0, sizeof(*stored));
    stored->mIsWritten = 0;
}

void SavePlayStats(PlayStats *stats, SaveData *save) {
    RefreshAllTotalStats(stats);
    save->mPlayStats.mIsWritten = 1;
    MI_CpuCopy8(stats, &save->mPlayStats.mStatValues, sizeof(save->mPlayStats.mStatValues));
    MI_CpuCopy8(stats->mAssistStats, &save->mPlayStats.mAssistStats, sizeof(save->mPlayStats.mAssistStats));
    MI_CpuCopy8(stats->mZukanStats, &save->mPlayStats.mZukanStats, sizeof(save->mPlayStats.mZukanStats));
    MI_CpuCopy8(stats->mMapStats, &save->mPlayStats.mMapStats, sizeof(save->mPlayStats.mMapStats));
    MI_CpuCopy8(stats->mUnk_4c4, &save->mPlayStats.mUnk_4c8, sizeof(save->mPlayStats.mUnk_4c8));
}

void LoadPlayStats(PlayStats *stats, SaveData *save) {
    MI_CpuCopy8(&save->mPlayStats.mStatValues, stats, sizeof(save->mPlayStats.mStatValues));
    MI_CpuCopy8(&save->mPlayStats.mAssistStats, stats->mAssistStats, sizeof(save->mPlayStats.mAssistStats));
    MI_CpuCopy8(&save->mPlayStats.mZukanStats, stats->mZukanStats, sizeof(save->mPlayStats.mZukanStats));
    MI_CpuCopy8(&save->mPlayStats.mMapStats, stats->mMapStats, sizeof(save->mPlayStats.mMapStats));
    MI_CpuCopy8(&save->mPlayStats.mUnk_4c8, stats->mUnk_4c4, sizeof(save->mPlayStats.mUnk_4c8));
    RefreshAllTotalStats(stats);
}
