#pragma once

#include "types.h"
#include "main/code_02006e80.h"

// Returns a billboard's slot to the pool and destroys the billboard.
void FreeBillboard(BillboardPool *pool, Billboard *billboard);
