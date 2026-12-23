#include "Sprite/character_and_billboard.h"
#include "Sprite/anim_command_runner.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/obj.h"
#include "Math/hardware_divide.h"
#include "Graphics/call_queue.h"
#include "Graphics/texture_vram.h"
#include "Graphics/vram_upload.h"
#include "Math/vector_resize.h"
#include "Math/vector_arithmetic.h"
#include "Camera/map_camera.h"
#include "Collision/map_collision.h"
#include "Map/map_size_get.h"
#include "Map/map_origin_get.h"
#include "Player/player.h"
#include "Yakumono/yakumono_reactions.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "cache_flush_and_invalidate.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"
#include "Character/character_mgr.h"
#include "Map/map_params.h"
#include "Map/map.h"
#include "Graphics/shadow_settings.h"
#include "Yakumono/yakumono.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Mode/mode_mgr_classes.h"

#pragma thumb off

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

enum ProbeFlag { PROBE_FLAG_OFF, PROBE_FLAG_ON };

enum MapHeightValue { MAP_HEIGHT_ZERO };
