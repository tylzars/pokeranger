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

const s32 gDiscAlphaCycle[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0,
};

// Draws the pulsing disc at a Pokemon while its capture ring or shrink ring is visible.
extern "C" void DrawPokemonDisc(Pokemon *pokemon) {
    Vec3 *position;
    s32 posZ, offsetY, posY;
    s32 radius, angle, color, segment, negRadius, tableIndex;
    s32 discY;

    if (pokemon->mCaptureRingVisible != 0 || pokemon->mShrinkRingVisible != 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        position = pokemon->GetPosition();
        posZ = position->z;
        posY = position->y;
        offsetY = pokemon->mRecord->mDrawParams->mRingHeight;
        discY = posY + (offsetY << 9);
        reg_G3_MTX_TRANS = position->x;
        reg_G3_MTX_TRANS = discY;
        reg_G3_MTX_TRANS = posZ;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x120000c0 | ((gDiscAlphaCycle[pokemon->mUpdateFrames & 15] * 2 + 4) << 16);
        radius = (pokemon->mRecord->mDrawParams->mRingRadius << 9) * pokemon->mRingScale >> 12;
        angle = 0;
        if (pokemon->IsCaptured() != FALSE) {
            color = 0x421f;
        } else if (pokemon->mShrinkRingVisible == 0) {
            color = 0x3ff;
        } else {
            color = 0x7e10;
        }
        reg_G3_BEGIN_VTXS = 0;
        negRadius = -radius;
        // Each slice is a triangle shading from a white center to the rim color.
        for (segment = 0; segment < 32; segment++) {
            reg_G3_COLOR = 0x7fff;
            tableIndex = ((angle & 0xffff) >> 4) * 2;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_COLOR = color;
            angle += 0x800;
            reg_G3_VTX_XY = PACK_HALFWORDS(negRadius * gSinCosTable[tableIndex] * 16 >> 16,
                                           radius * gSinCosTable[tableIndex + 1] * 16 >> 16);
            tableIndex = ((angle & 0xffff) >> 4) * 2;
            reg_G3_VTX_XY = PACK_HALFWORDS(negRadius * gSinCosTable[tableIndex] * 16 >> 16,
                                           radius * gSinCosTable[tableIndex + 1] * 16 >> 16);
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

extern "C" void DrawPokemonShadow(Pokemon *pokemon) {
    s32 offsetX, offsetZ;

    if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 && pokemon->mHiddenInObject == 0) {
        Vec3 position = *pokemon->GetPosition();
        offsetX = pokemon->mRecord->mDrawParams->mShadowOffsetX;
        offsetZ = pokemon->mRecord->mDrawParams->mShadowOffsetZ;
        if (pokemon->GetFacing() >= POKEMON_FACING_UP_RIGHT) {
            offsetX = -offsetX;
        }
        offsetX += pokemon->mAnim.mOffsetX >> 8;
        position.y = 0;
        position.x += offsetX << 9;
        position.z += offsetZ << 9;
        pokemon->mShadow.mPosition = position;
        DrawShadowQuad(&pokemon->mShadow);
    }
}
