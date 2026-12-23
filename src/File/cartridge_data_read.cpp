#include "File/cartridge_data_read.h"

#pragma thumb off
#define CARTRIDGE_DATA_SIZE_ADDRESS 0x8100000
#define CARTRIDGE_DATA_ADDRESS 0x08100010

u32 gSupportedGameCodes[11] = {0x5a50334a, 0x5a50344a, 0x5a50354a, 0x5a50364a, 0x5a50374a, 0x5a52334a,
                               0x5a52344a, 0x5a52354a, 0x5a52364a, 0x5a52374a, 0};

BOOL IsSupportedGameCode(void) {
    u32 i;
    u32 entry;
    u32 code = GetAgbIdWord();
    u32 swapped =
        ((code & 0xff) << 24) | (((code >> 8) & 0xff) << 16) | (((code >> 16) & 0xff) << 8) | ((code >> 24) & 0xff);
    for (i = 0; i < (entry = gSupportedGameCodes[i]); i++) {
        if (swapped == entry) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsSupportedCartridge(void) {
    InitCartridge();
    if (IsAgbCartridgeExisting() == 0) {
        return FALSE;
    }
    if (GetAgbMakerCode() != 0x3130) {
        return FALSE;
    }
    return IsSupportedGameCode() != FALSE ? 1 : 0;
}

u32 GetCartridgeDataSize(void) {
    u32 size;
    if (IsSupportedCartridge() == FALSE) {
        return 0;
    }
    ReadCartridge32(0x8100000, &size);
    return size;
}

// the cartridge holds a size word, then that much data
BOOL ReadCartridgeData(u8 *dest, s32 size) {
    s32 result;
    if (IsSupportedCartridge() == FALSE) {
        return FALSE;
    }
    if (size == 0) {
        size = GetCartridgeDataSize();
    }
    result = CopyCartridge16(0x08100010, dest, size) != 0 ? 1 : 0;
    if (CTRDG_IsExisting() == 0) {
        return FALSE;
    }
    return result;
}
