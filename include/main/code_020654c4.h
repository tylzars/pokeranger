#pragma once

#include "types.h"
#include "main/code_02047210.h"
#include "main/code_0206549c.h"

void CollideHitAreaWithLater(HitArea *area, HitAreaPool *pool);
HitArea *GetNextHitArea(HitArea *area);
