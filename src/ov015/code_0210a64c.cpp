#include "ov015/code_0210a64c.h"
#include "code_020c6fb0.h"

void InvalidateBeaconBuffer(void *buffer) {
    DC_InvalidateRange(buffer, 0xc0);
}

void NopParentTable(ParentTable *table) {}

void NopChildTable(ChildTable *table) {}
