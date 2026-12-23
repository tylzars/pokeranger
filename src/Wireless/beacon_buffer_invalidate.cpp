#include "Wireless/beacon_buffer_invalidate.h"
#include "code_020c6fb0.h"

void InvalidateBeaconBuffer(void *buffer) {
    DC_InvalidateRange(buffer, 0xc0);
}

void NopParentTable(ParentTable *table) {}

void NopChildTable(ChildTable *table) {}
