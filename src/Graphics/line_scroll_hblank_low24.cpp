#include "Graphics/shadow_quad_draw.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "registers.h"
#include "Graphics/shadow_mgr.h"
#include "Graphics/shadow_mgr_class.h"
#include "Graphics/geometry_commands.h"

#pragma thumb off

extern "C" void WriteShiftedBgOffset(s32 layer, s32 shiftX, s32 shiftY) {
    u32 x, y;
    switch (layer) {
        case 0:
            GetMainBg0Offset(&x, &y);
            reg_G2_BG0OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 1:
            GetMainBg1Offset(&x, &y);
            reg_G2_BG1OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 2:
            GetMainBg2Offset(&x, &y);
            reg_G2_BG2OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 3:
            GetMainBg3Offset(&x, &y);
            reg_G2_BG3OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 4:
            GetSubBg0Offset(&x, &y);
            reg_G2S_DB_BG0OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 5:
            GetSubBg1Offset(&x, &y);
            reg_G2S_DB_BG1OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 6:
            GetSubBg2Offset(&x, &y);
            reg_G2S_DB_BG2OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 7:
            GetSubBg3Offset(&x, &y);
            reg_G2S_DB_BG3OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
    }
}
