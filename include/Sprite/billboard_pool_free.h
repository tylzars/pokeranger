#pragma once

#include "types.h"
#include "Sprite/billboard_pool_alloc.h"

// Returns a billboard's slot to the pool and destroys the billboard.
void FreeBillboard(BillboardPool *pool, Billboard *billboard);
