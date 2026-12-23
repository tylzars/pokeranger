#include "Wireless/beacon_buffer_invalidate.h"
#include "cache_flush_and_invalidate.h"

void InvalidateBeaconBuffer(void *buffer) {
    DC_InvalidateRange(buffer, 0xc0);
}

void NopParentTable(ParentTable *table) {}

void NopChildTable(ChildTable *table) {}
