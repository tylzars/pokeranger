#include "main/code_0202c174.h"

#pragma thumb off

u32 GetBgScreenOffset(u32 background, u32 bgNumber, u32 tileX, u32 tileY) {
    u32 offset = (tileY << 6) + (tileX << 1);
    if (tileY >= 32) {
        offset += 0x800;
    }
    if (tileX >= 32) {
        offset += 0x7c0;
    }
    return offset;
}
