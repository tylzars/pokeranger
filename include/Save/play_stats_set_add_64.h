#pragma once

#include "types.h"
#include "Save/play_stats_get.h"

void AddSignedStat64(PlayStats *stats, u32 statId, s64 delta);
s64 GetSignedStat64(PlayStats *stats, u32 statId);
void AddStat64(PlayStats *stats, u32 statId, s32 delta);
void SetStat64(PlayStats *stats, u32 statId, u64 value);
