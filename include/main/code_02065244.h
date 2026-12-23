#pragma once

#include "types.h"
#include "main/code_02047210.h"
#include "main/code_0206549c.h"

void UpdateHitAreas(HitAreaPool *pool);
void SetHitAreaEnabled(HitAreaList *list, s32 areaId, BOOL enabled);
void RequestHitAreaRemoval(HitAreaList *list, HitArea *area);
