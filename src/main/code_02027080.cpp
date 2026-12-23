#include "main/code_02027080.h"
#include "main/code_02023168.h"

// Spawns the effect of a capture line mode number; numbers without one spawn nothing
void SpawnCaptureLineTypeEffect(CaptureLine *captureLine, Unk02003260A *character, Vec3 *position, s32 type, s32 e) {
    s32 effectId = 0;
    switch (type) {
        case 2:
            effectId = 0x163;
            break;
        case 4:
            effectId = 0x164;
            break;
        case 7:
            effectId = 0x165;
            break;
        case 9:
            effectId = 0x166;
            break;
        case 10:
            effectId = 0x167;
            break;
        case 11:
            effectId = 0x168;
            break;
        case 14:
            effectId = 0x169;
            break;
        case 12:
            effectId = 0x16a;
            break;
        case 13:
            effectId = 0x16b;
            break;
        case 16:
            effectId = 0x16c;
            break;
        case 0:
            effectId = 0x16d;
            break;
    }
    if (effectId != 0) {
        func_02023634(captureLine, character, effectId, position, type, e);
    }
}
