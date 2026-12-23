#include "Capture/capture_line_fgm.h"
#include "Capture/capture_line_class.h"
#include "Menu/menu_screens.h"
#include "Sound/fgm_handle_class.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Sound/sound_mgr.h"

#pragma thumb off

void StartLinePressOrEmptyLoopFgm(CaptureLine *line) {
    line->mFgmHandles[1].Play(SE_PEN_TEST_B);
}

void StartLineReleaseFgm(CaptureLine *line) {
    line->mFgmHandles[1].Play(SE_LINE_STOP);
}

// Runs while a line is drawn: keeps the drawing sound going, panned to the pen and pitched by its speed.
void UpdateLineDrawFgm(CaptureLine *line, s32 penX, s32 penY) {
    s32 travelX;
    s32 travelY;
    s32 travel;
    switch (line->mType) {
        case LINE_TYPE_AKU:
            if (line->mFgmHandles[0].IsNotPlayingNumber(SE_EVILL_PEN02) != FALSE) {
                line->mFgmHandles[0].Stop(10);
                line->mFgmHandles[0].Play(SE_EVILL_PEN02);
            }
            break;

        case LINE_TYPE_KAKUTOU:
            if (line->mFgmHandles[0].IsNotPlayingNumber(SE_GRAP_PEN02) != FALSE) {
                line->mFgmHandles[0].Stop(10);
                line->mFgmHandles[0].Play(SE_GRAP_PEN02);
            }
            break;

        default:
            if (line->mFgmHandles[0].IsNotPlayingNumber(SE_LINE_WRITE) != FALSE) {
                line->mFgmHandles[0].Stop(10);
                line->mFgmHandles[0].Play(SE_LINE_WRITE);
            }
            break;
    }

    line->mFgmHandles[0].SetPan(penX - 0x80);
    travelX = line->mPrevTouchX - penX;
    if (travelX < 0) {
        travelX = -travelX;
    }
    travelY = line->mPrevTouchY - penY;
    if (travelY < 0) {
        travelY = -travelY;
    }
    travel = (travelX + travelY) * 3 >> 1;
    if (travel > 30) {
        travel = 30;
    }
    line->mPrevTouchX = penX;
    line->mPrevTouchY = penY;
    // The pitch level builds up with pen travel and falls off by itself.
    line->mTouchMoveLevel += travel;
    if (line->mTouchMoveLevel > 0x3ff) {
        line->mTouchMoveLevel = 0x3ff;
    }
    line->mFgmHandles[0].SetPitch(line->mTouchMoveLevel);
    if (line->mTouchMoveLevel > 0) {
        line->mTouchMoveLevel -= 15;
        if (line->mTouchMoveLevel < 0) {
            line->mTouchMoveLevel = 0;
        }
    }
}

void StopLineDrawFgm(CaptureLine *line) {
    line->mFgmHandles[0].Stop(1);
    line->mFgmHandles[0].Stop(0x6d);
    line->mFgmHandles[0].Stop(0x62);
    line->mFgmHandles[0].Stop(10);
}

// Fades out line sound handle 2.
void StopLineFgmHandle2(CaptureLine *line) {
    line->mFgmHandles[2].Stop(10);
}

void StartLineBreakFgm(CaptureLine *line) {
    StopLineFgmHandle2(line);
    StopLineDrawFgm(line);
    if (line->mHitStrength > 0) {
        if (gMenuMgr->mHp > 0) {
            if (line->mHitStrength <= 6) {
                line->mFgmHandles[3].Play(SE_DAMAGE05);
            } else {
                line->mFgmHandles[3].Play(SE_DAMAGE_HIGH);
            }
        } else {
            HSN::FgmHandle handle;
            handle.HSN::FgmHandle::Play(SE_DAMAGE06);
        }
    } else {
        line->mFgmHandles[1].Play(SE_LINECUT02);
    }
}
