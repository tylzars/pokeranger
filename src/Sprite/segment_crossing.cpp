#include "Graphics/obj_palette_vram_mgr.h"
#include "Sprite/capture_and_obj_draw.h"
#include "registers.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Yakumono/yakumono_reactions.h"
#include "Sprite/obj.h"
#include "Sprite/obj_staging_words.h"
#include "Sprite/obj_base.h"
#include "Sprite/obj_matrix.h"
#include "Sprite/obj_mgr_bits.h"
#include "fixed_divide_and_square_root.h"
#include "Graphics/call_queue.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "background_sprite_and_palette_loading.h"

#include "Menu/hp_gauge.h"
#include "Capture/capture_line_class.h"
#include "Math/vector_arithmetic.h"
#include "Effect/flying_effect.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Character/character_mgr.h"
#include "fixed_arctangent.h"
#include "Mode/mode_mgr_classes.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Map/map.h"
#include "Sprite/billboard.h"

#pragma thumb off

// Whether two segments cross; on one level or upright line, also when the second has an end inside the first.
extern "C" BOOL DoesSegmentCross(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY,
                                 s32 otherEndX, s32 otherEndY) {
    s32 deltaX;
    s32 deltaY;
    s32 toStartX;
    s32 toStartY;
    s32 toEndX;
    s32 toEndY;
    s32 sideOrMin;
    s32 sideOrMax;
    s32 otherStartSide;

    deltaX = endX - startX;
    deltaY = endY - startY;
    if (deltaX == 0 && deltaY == 0) {
        return FALSE;
    }
    toStartY = otherStartY - startY;
    toStartX = otherStartX - startX;
    toEndX = otherEndX - endX;
    toEndY = otherEndY - endY;
    sideOrMin = deltaX * toStartY - deltaY * toStartX;
    sideOrMax = deltaX * toEndY - deltaY * toEndX;
    sideOrMax = sideOrMax < 0 ? -1 : 1;
    otherStartSide = sideOrMin < 0 ? -1 : 1;
    if (otherStartSide != sideOrMax) {
        s32 endToStartX, endToStartY, otherDeltaX, otherDeltaY;

        endToStartX = otherStartX - endX;
        endToStartY = otherStartY - endY;
        otherDeltaX = otherEndX - otherStartX;
        otherDeltaY = otherEndY - otherStartY;
        if (otherDeltaX == 0 && otherDeltaY == 0) {
            return FALSE;
        }
        sideOrMin = otherDeltaX * toStartY - otherDeltaY * toStartX;
        sideOrMax = otherDeltaX * endToStartY - otherDeltaY * endToStartX;
        sideOrMax = sideOrMax < 0 ? -1 : 1;
        sideOrMin = sideOrMin < 0 ? -1 : 1;
        if (sideOrMin != sideOrMax) {
            return TRUE;
        }
    } else if (deltaY == 0 && toStartY == 0 && toEndY == 0) {
        if (startX < endX) {
            sideOrMin = startX;
            sideOrMax = endX;
        } else {
            sideOrMin = endX;
            sideOrMax = startX;
        }
        if ((otherStartX > sideOrMin && otherStartX < sideOrMax) || (otherEndX > sideOrMin && otherEndX < sideOrMax)) {
            return TRUE;
        }
    } else if (deltaX == 0 && toStartX == 0 && toEndX == 0) {
        if (startY < endY) {
            sideOrMin = startY;
            sideOrMax = endY;
        } else {
            sideOrMin = endY;
            sideOrMax = startY;
        }
        if ((otherStartY > sideOrMin && otherStartY < sideOrMax) || (otherEndY > sideOrMin && otherEndY < sideOrMax)) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" BOOL ComputeLineCrossPoint(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY,
                                      s32 otherEndX, s32 otherEndY, s32 *outX, s32 *outY) {
    s32 deltaX, deltaY, otherDeltaX, otherDeltaY, toStartX, toStartY, unitY, unitX, distance;

    deltaX = endX - startX;
    deltaY = endY - startY;
    otherDeltaX = otherEndX - otherStartX;
    otherDeltaY = otherEndY - otherStartY;
    toStartX = otherStartX - startX;
    toStartY = otherStartY - startY;
    if (deltaX == 0 && deltaY == 0) {
        return FALSE;
    }
    if (otherDeltaX == 0 && otherDeltaY == 0) {
        return FALSE;
    }
    unitY = otherDeltaY << 12;
    unitX = otherDeltaX << 12;
    distance = FX_Sqrt(MUL_FIXED12_ROUNDED(unitX, unitX) + MUL_FIXED12_ROUNDED(unitY, unitY));
    unitX = DivideFixed(unitX, distance);
    unitY = DivideFixed(unitY, distance);
    distance = DivideFixed(MUL_FIXED12_ROUNDED(deltaY << 12, toStartX << 12) -
                               MUL_FIXED12_ROUNDED(deltaX << 12, toStartY << 12),
                           MUL_FIXED12_ROUNDED(deltaX << 12, unitY) - MUL_FIXED12_ROUNDED(deltaY << 12, unitX));
    *outX = otherStartX + (MUL_FIXED12_ROUNDED(unitX, distance) >> 12);
    *outY = otherStartY + (MUL_FIXED12_ROUNDED(unitY, distance) >> 12);
    return TRUE;
}
