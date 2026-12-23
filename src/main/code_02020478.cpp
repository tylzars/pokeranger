#include "main/code_02020478.h"
#include "main/code_02021cc0.h"
#include "main/code_0206fd84.h"
#include "main/code_020b7ac8.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"

#pragma thumb off

void StartLinePressOrEmptyLoopFgm(CaptureLine *line) {
    line->mUnk_0178[1].func_v2(0x2d);
}

void StartLineReleaseFgm(CaptureLine *line) {
    line->mUnk_0178[1].func_v2(3);
}

void UpdateLineDrawFgm(CaptureLine *line, s32 penX, s32 penY) {
    s32 travelX;
    s32 travelY;
    s32 travel;
    switch (line->mUnk_e1f8) {
        case 16:
            if (line->mUnk_0178[0].IsNotPlayingNumber(0x62) != 0) {
                line->mUnk_0178[0].func_v4(10);
                line->mUnk_0178[0].func_v2(0x62);
            }
            break;

        case 1:
            if (line->mUnk_0178[0].IsNotPlayingNumber(0x6d) != 0) {
                line->mUnk_0178[0].func_v4(10);
                line->mUnk_0178[0].func_v2(0x6d);
            }
            break;

        default:
            if (line->mUnk_0178[0].IsNotPlayingNumber(1) != 0) {
                line->mUnk_0178[0].func_v4(10);
                line->mUnk_0178[0].func_v2(1);
            }
            break;
    }

    line->mUnk_0178[0].func_v10(penX - 0x80);
    travelX = line->mUnk_4c88 - penX;
    if (travelX < 0) {
        travelX = -travelX;
    }
    travelY = line->mUnk_4c8c - penY;
    if (travelY < 0) {
        travelY = -travelY;
    }
    travel = (travelX + travelY) * 3 >> 1;
    if (travel > 30) {
        travel = 30;
    }
    line->mUnk_4c88 = penX;
    line->mUnk_4c8c = penY;
    line->mUnk_4c90 += travel;
    if (line->mUnk_4c90 > 0x3ff) {
        line->mUnk_4c90 = 0x3ff;
    }
    line->mUnk_0178[0].func_v9(line->mUnk_4c90);
    if (line->mUnk_4c90 > 0) {
        line->mUnk_4c90 -= 15;
        if (line->mUnk_4c90 < 0) {
            line->mUnk_4c90 = 0;
        }
    }
}

void StopLineDrawFgm(CaptureLine *line) {
    line->mUnk_0178[0].func_v4(1);
    line->mUnk_0178[0].func_v4(0x6d);
    line->mUnk_0178[0].func_v4(0x62);
    line->mUnk_0178[0].func_v4(10);
}

// Fades out line sound handle 2.
void StopLineFgmHandle2(CaptureLine *line) {
    line->mUnk_0178[2].func_v4(10);
}

void StartLineBreakFgm(CaptureLine *line) {
    StopLineFgmHandle2(line);
    StopLineDrawFgm(line);
    if (line->mUnk_4c94 > 0) {
        if (data_020f4724->mUnk_204 > 0) {
            if (line->mUnk_4c94 <= 6) {
                line->mUnk_0178[3].func_v2(0x3d);
            } else {
                line->mUnk_0178[3].func_v2(0x60);
            }
        } else {
            HSN::FgmHandle handle;
            handle.HSN::FgmHandle::func_v2(0x3e);
        }
    } else {
        line->mUnk_0178[1].func_v2(0x58);
    }
}
