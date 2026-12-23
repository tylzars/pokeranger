#include "Player/player_draw.h"
#include "registers.h"
#include "Player/player_motions.h"
#include "Sprite/billboard.h"
#include "Character/control_stubs_and_toon_table.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Player/player.h"
#include "Collision/map_collision.h"
#include "Effect/effect_handle.h"
#include "Graphics/shadow_settings.h"
#include "types.h"
#include "Collision/map_coll_types.h"
#include "Character/character_mgr.h"
#include "Math/vector_math.h"
#include "Character/character.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Sprite/billboard_draw.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/obj.h"
#include "Math/hardware_divide.h"
#include "Graphics/call_queue.h"
#include "Graphics/texture_vram.h"
#include "Graphics/vram_upload.h"
#include "Camera/map_camera.h"
#include "Map/map_access_queries.h"
#include "Yakumono/yakumono_reactions.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "cache_flush_and_invalidate.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "Map/map_params.h"
#include "Map/map.h"
#include "Yakumono/yakumono.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Mode/mode_mgr.h"

#pragma thumb off

static inline Vec3 FloorVecToPixel(Vec3 *position) {
    Vec3 x;
    x.x = position->x & -0x200;
    x.y = position->y & -0x200;
    x.z = position->z & -0x200;
    return x;
}

static inline Vec3Result GetDrawOffset(Player *character) {
    Vec3Result x;
    x.x = character->mDrawOffsetX;
    x.y = character->mDrawOffsetY;
    x.z = character->mDrawOffsetZ;
    return x;
}

// Draws the player each frame: tint, terrain clipping, shadow and any second sprite.
void Player::DrawCharacter() {
    Player *player = this;
    Billboard *secondBillboard;
    Vec3 drawPos;
    EffectHandle terrainEffect;
    u8 blendStrength;
    u16 blendColor;
    u16 paletteWord, billboardColor;
    s32 level;
    s32 mixWeight, g, mixedRed, i, j, k, clipHeightOrState, depthClipHeight;

    if (ShouldSkipUpdate(player) != FALSE) {
        return;
    }
    if ((player->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    paletteWord = player->mColorOffset;
    player->mPaletteBlend.mWhiteWeights = paletteWord;
    player->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    secondBillboard = player->mExtraBillboard;
    if (secondBillboard != NULL) {
        secondBillboard->mPaletteBlend.mWhiteWeights = paletteWord;
        secondBillboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    }
    billboardColor = player->mVertexColor;
    SetBillboardColor(*player, billboardColor);
    if (player->mExtraBillboard != NULL) {
        SetBillboardColor(*player->mExtraBillboard, billboardColor);
    }
    level = player->mColorBlend;
    blendColor = player->mTintColor;
    blendStrength = player->mTintAlpha;
    // Mix an extra whitening into the tint: push the tint colour toward white and keep the stronger weight.
    if (level != 0) {
        mixWeight = (level << 14) / (level + blendStrength);
        i = blendColor & 0x1f;
        k = (31 - i) * mixWeight;
        g = (blendColor & 0x3e0) >> 5;
        clipHeightOrState = (31 - g) * mixWeight;
        j = (blendColor & 0x7c00) >> 10;
        depthClipHeight = (31 - j) * mixWeight;
        mixedRed = i + (k >> 14);
        i = g + (clipHeightOrState >> 14);
        g = j + (depthClipHeight >> 14);
        if (mixedRed > 31) {
            mixedRed = 31;
        } else if (mixedRed < 0) {
            mixedRed = 0;
        }
        if (i > 31) {
            i = 31;
        } else if (i < 0) {
            i = 0;
        }
        if (g > 31) {
            g = 31;
        } else if (g < 0) {
            g = 0;
        }
        blendColor = mixedRed | (i << 5) | (g << 10);
        if (blendStrength > level) {
            blendStrength = blendStrength & 0xff;
        } else {
            blendStrength = level & 0xff;
        }
    }
    player->mPaletteBlend.mTintColor = blendColor;
    player->mPaletteBlend.mTintWeight = blendStrength;
    player->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    secondBillboard = player->mExtraBillboard;
    if (secondBillboard != NULL) {
        secondBillboard->mPaletteBlend.mTintColor = blendColor;
        secondBillboard->mPaletteBlend.mTintWeight = blendStrength;
        secondBillboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    }
    // One collision kind nudges the sprite up on every other pixel row.
    drawPos = *player->GetPosition();
    if ((GetProbeNonFlowCollisionAt(*player, player->GetPosition()) & 8) != 0) {
        if ((drawPos.z / 0x1000 & 1) > 0) {
            drawPos.y += 0x400;
        }
    }
    AddToVec(&drawPos, GetDrawOffset(player));
    Vec3 secondPos = drawPos;
    s32 drawAlpha = GetCharacterDrawAlpha(player);
    s32 useDepth = 1;
    s32 atFullHeight = 0;
    if (player->mRideKind == PLAYER_RIDE_KIND_LAPLACE) {
        useDepth = atFullHeight;
    }
    // Behind ramped terrain or sunk in depth, the sprite's lower part is cut off and the shadow hidden.
    i = GetRampedTerrainHeight(*player, &drawPos);
    j = GetProbeTerrainDepth(*player, &drawPos);
    k = drawPos.y >> 9;
    clipHeightOrState = i - k;
    if (clipHeightOrState > 0) {
        player->mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
        player->mClipHeight = clipHeightOrState;
        player->mShadow.mHidden = 1;
        if (IsAtFullTerrainHeight(*player, &drawPos) != FALSE) {
            atFullHeight = 1;
        }
    } else if (useDepth != 0 && (depthClipHeight = j - k) > 0) {
        player->mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
        player->mClipHeight = depthClipHeight;
        drawPos.y = -(depthClipHeight << 9);
        player->mShadow.mHidden = 1;
    } else {
        // A few states have no shadow.
        player->mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
        clipHeightOrState = player->mState;
        if (clipHeightOrState == PLAYER_STATE_LADDER) {
            player->mShadow.mHidden = 1;
        } else if (clipHeightOrState == PLAYER_STATE_FALL) {
            player->mShadow.mHidden = 1;
        } else if (clipHeightOrState == PLAYER_STATE_HOVER) {
            if ((player->mCollisionBits & MAP_ATTRS_BLOCKED) != 0) {
                player->mShadow.mHidden = 1;
            } else {
                player->mShadow.mHidden = 0;
            }
        } else {
            player->mShadow.mHidden = 0;
        }
    }
    // While the character is at the terrain's full height, a surface effect is kept running.
    if (atFullHeight != 0) {
        if (IsEffectAlive(&player->mSurfaceEffect) == FALSE) {
            SpawnSurfaceEffect(&terrainEffect, player, i, player->mRideKind != PLAYER_RIDE_KIND_NONE);
            player->mSurfaceEffect.mEmitter = terrainEffect.mEmitter;
            player->mSurfaceEffect.mSerial = terrainEffect.mSerial;
        }
    } else {
        if (IsEffectAlive(&player->mSurfaceEffect) != FALSE) {
            StopEffect(&player->mSurfaceEffect);
        }
    }
    if (player->mRideKind != PLAYER_RIDE_KIND_NONE && player->mRideAnimator.mBillboard != NULL) {
        k = secondPos.y >> 9;
        clipHeightOrState = i - k;
        if (clipHeightOrState > 0) {
            player->mExtraBillboard->mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            player->mExtraBillboard->mClipHeight = clipHeightOrState;
            player->mShadow.mHidden = 1;
        } else if (useDepth != 0 && (j -= k) > 0) {
            player->mExtraBillboard->mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            player->mExtraBillboard->mClipHeight = j;
            secondPos.y = -(j << 9);
            player->mShadow.mHidden = 1;
        } else {
            player->mExtraBillboard->mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
        }
    }
    // Fade the shadow with the character.
    level = GetShadowFullAlpha(&player->mShadow) * drawAlpha >> 5;
    if (level > 31) {
        level = 31;
    } else if (level < 0) {
        level = 0;
    }
    player->mShadow.mAlpha = level;
    SetBillboardPosition(*player, FloorVecToPixel(&drawPos));
    if (player->mToonShaded != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable(GetToonTable());
        SetZSortPolygonAttr(*player, 0, 2, 3, 21, drawAlpha, 0);
    } else {
        SetZSortPolygonAttr(*player, 0, 0, 3, 21, drawAlpha, 0);
    }
    DrawOrAddZSort(*player, drawPos.z, 3);
    if (player->mExtraBillboard != NULL) {
        SetBillboardPosition(*player->mExtraBillboard, FloorVecToPixel(&secondPos));
        if (player->mToonShaded != 0) {
            reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
            G3X_SetToonTable(GetToonTable());
            SetZSortPolygonAttr(*player->mExtraBillboard, 0, 2, 3, 21, drawAlpha, 0);
        } else {
            SetZSortPolygonAttr(*player->mExtraBillboard, 0, 0, 3, 21, drawAlpha, 0);
        }
        DrawOrAddZSort(*player->mExtraBillboard, player->GetPosition()->z - 10, 3);
    }
}

static inline Vec3 RoundDownPosition(Vec3 *source) {
    Vec3 rounded;
    rounded.x = source->x & -0x200;
    rounded.y = source->y & -0x200;
    rounded.z = source->z & -0x200;
    return rounded;
}

void DrawCharacterShadow(Player *character) {
    Vec3 position;
    Vec3 freePos;
    Vec3 freePosCopy;
    Vec3 basePos;
    Vec3 ownPos;
    Vec3 offset;

    if (ShouldSkipUpdate(character) != FALSE) {
        return;
    }
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    position.z = 0;
    position.y = 0;
    position.x = 0;
    if (character->mState == PLAYER_STATE_LADDER) {
        if (character->FindFreeSpotBelow(&freePos) != FALSE) {
            freePosCopy = freePos;
            CopyVec(&position, &freePosCopy);
        } else {
            basePos = *character->GetPosition();
            CopyVec(&position, &basePos);
        }
        position.y = 0;
    } else {
        ownPos = *character->GetPosition();
        CopyVec(&position, &ownPos);
        offset.x = character->mDrawOffsetX;
        offset.y = character->mDrawOffsetY;
        offset.z = character->mDrawOffsetZ;
        AddToVec(&position, offset);
        position.y = 0;
    }
    character->mShadow.mPosition = RoundDownPosition(&position);
    DrawShadowQuad(&character->mShadow);
}

#pragma thumb on
