#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Graphics/shadow_quad_draw.h"
#include "Graphics/vblank_interrupt.h"
#include "Graphics/line_scroll_mgr.h"
#include "Collision/coll_common.h"
#include "Math/normalize_length_and_rotate.h"
#include "fixed_divide_and_square_root.h"
#include "registers.h"

enum SweepLengthSquared { SWEEP_LENGTH_ZERO };

#pragma thumb off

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
