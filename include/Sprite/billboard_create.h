#pragma once

#include "types.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sprite/billboard_set_data_restart.h"

Billboard *CreateBillboard(BillboardPool *pool, ObjDescEntry *data);
