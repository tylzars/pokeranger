#include "Graphics/shadow_quad_draw.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "registers.h"
#include "Graphics/shadow_mgr.h"
#include "Graphics/shadow_mgr_class.h"
#include "Graphics/geometry_commands.h"
#include "Graphics/shape_hit_tests.h"
#include "Graphics/vblank_interrupt.h"
#include "Graphics/line_scroll_mgr.h"
#include "Collision/coll_common.h"
#include "Math/vector_math.h"
#include "fixed_divide_and_square_root.h"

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

extern "C" void ApplySplitLineScroll(s32 line, s32 layer) {
    s32 *offset = &gLineScrollLayers[layer].mOffset;
    s32 shift;
    if (offset[1] < 0) {
        return;
    }
    if (line < 80 || line > 192) {
        shift = offset[0] + 4;
    } else {
        shift = 4 - offset[0];
    }
    if (gLineScrollLayers[layer].mAffine == FALSE) {
        WriteShiftedBgOffset(layer, 0, shift);
    }
}

extern "C" void ApplyLineScrollsAtHBlank(u32 unused) {
    u32 i;
    s32 line;
    IRQ_CHECK_FLAGS |= 2;
    line = reg_GX_VCOUNT;
    if (line < 192) {
        for (i = 0; i < LINE_SCROLL_LAYER_COUNT; i++) {
            switch (GetLineScrollLayerType(i)) {
                case LINE_SCROLL_TYPE_NONE:
                    break;
                case LINE_SCROLL_TYPE_WAVE:
                    ApplyLineScrollWave(line, i);
                    break;
                case LINE_SCROLL_TYPE_SPLIT:
                    ApplySplitLineScroll(line, i);
                    break;
            }
        }
    }
}

#pragma thumb on
