#pragma once

#include "types.h"
#include "Yakumono/yakumono_state_update.h"

YakumonoReaction *FindYakumonoEntryById(Yakumono *yakumono, s32 entryId);
void DrawYakumonoShadow(Yakumono *yakumono);
void DrawBillboardOutline(Billboard *billboard, s32 outlinePalette, s32 offset);

void CheckYakumonoHits(Yakumono *yakumono);
