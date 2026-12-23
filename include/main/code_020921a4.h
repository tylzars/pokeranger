#pragma once

#include "types.h"
#include "main/code_02092d04.h"

Unk02092d04L *FindYakumonoEntryById(Yakumono *yakumono, s32 entryId);
void DrawYakumonoShadow(Yakumono *yakumono);
void DrawBillboardOutline(Billboard *billboard, s32 outlinePalette, s32 offset);

void CheckYakumonoHits(Yakumono *yakumono);
