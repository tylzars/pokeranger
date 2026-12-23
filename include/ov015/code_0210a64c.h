#pragma once

#include "types.h"

struct ChildTable;
struct ParentTable;

void NopChildTable(ChildTable *table);
void NopParentTable(ParentTable *table);
void InvalidateBeaconBuffer(void *buffer);
