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

enum ProbeFlag { PROBE_FLAG_OFF, PROBE_FLAG_ON };

enum MapHeightValue { MAP_HEIGHT_ZERO };

#pragma thumb off

// Where a character will be next frame, with its velocity, flow push and the map's edges applied.
Vec3 ComputeCharacterNextPos(Player *character) {
    Vec3 position;
    Vec3 velocity;
    Vec3 push;
    Vec3 kept;
    Vec3 pushDir;
    s32 speed;
    s32 pushLength;
    ProbeFlag flowLocked;
    ProbeFlag onFlow;
    MapCamera *camera;
    s32 pointX;
    s32 pointY;
    s32 pointZ;
    s32 mapParamFlag;
    MapParams *mapParam;

    position = *character->GetPosition();
    speed = character->mMoveSpeed;
    velocity = character->mVelocity;
    if (VEC_Mag(&velocity) > 0) {
        ResizeVec(&velocity, speed);
    }
    // On some maps one ride follows the camera and not its own velocity.
    if (character->mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        mapParam = (character->mAccessMap)->mParams;
        mapParamFlag = mapParam != NULL ? mapParam->mUseRide4 != 0 : FALSE;
        if (mapParamFlag != 0) {
            camera = gModeMgr->GetCamera(character->mPartyIndex);
            if (character->mCameraLookAtSet == 0) {
                Vec3Result firstViewPos = GetCameraLookAtInMap(camera, character->mAccessMap);
                character->mCameraLookAtX = firstViewPos.x;
                character->mCameraLookAtY = firstViewPos.y;
                character->mCameraLookAtZ = firstViewPos.z;
            }
            Vec3Result viewPos = GetCameraLookAtInMap(camera, character->mAccessMap);
            velocity.z = 0;
            velocity.y = 0;
            velocity.x = 0;
            pointX = viewPos.x;
            pointY = viewPos.y;
            pointZ = viewPos.z;
            Vec3 cameraTarget;
            Vec3Result cameraTargetResult = GetCameraLookAt(camera);
            cameraTarget = cameraTargetResult;
            CopyVec(&position, &cameraTarget);
            character->mCameraLookAtX = pointX;
            character->mCameraLookAtY = pointY;
            character->mCameraLookAtZ = pointZ;
            character->mCameraLookAtSet = 1;
        }
    }
    if ((character->mControl == NULL || (character->mCharacterFlags & CHARACTER_FLAG_FLOW_UNDER_CONTROL) != 0) &&
        character->mKind == PLAYER_CHARACTER_PLAYER) {
        Vec3Result flowPush = GetFlowPushAt(*character, character->GetPosition(), character->mTerrainEnabled);
        push = flowPush;
        pushLength = VEC_Mag(&push);
        flowLocked = PROBE_FLAG_OFF;
        onFlow = PROBE_FLAG_OFF;
        if (pushLength > 0) {
            if (GetProbeFlowBits(*character, &position) & MAP_ATTR_FLOW) {
                onFlow = PROBE_FLAG_ON;
            }
        }
        // A locked flow takes away the character's own movement.
        if (onFlow != 0) {
            if (IsFlowLockedAt(*character, &position) != FALSE) {
                flowLocked = PROBE_FLAG_ON;
            }
        }
        if (flowLocked != 0) {
            velocity.z = 0;
            velocity.y = 0;
            velocity.x = 0;
        }
        if (pushLength > 0) {
            if (speed > pushLength) {
                AddToVec(&velocity, push);
            } else {
                // When the push is not the weaker, the movement loses as much speed as it has along the push.
                kept = velocity;
                if (VEC_Mag(&kept) > 0) {
                    pushDir = push;
                    NormalizeVec(&pushDir);
                    speed = VEC_DotProduct(&kept, &pushDir);
                    if (speed < 0) {
                        speed = -speed;
                    }
                    ResizeVec(&kept, speed);
                    Vec3 rest;
                    Vec3 velocityCopy;
                    velocityCopy = velocity;
                    rest = *SubtractFromVec(&velocityCopy, kept);
                    CopyVec(&kept, &rest);
                }
                Vec3 total;
                Vec3 keptCopy;
                keptCopy = kept;
                total = *AddToVec(&keptCopy, push);
                CopyVec(&velocity, &total);
            }
        }
    }
    AddToVec(&position, velocity);
    position.y = position.y + character->mVerticalVelocity;
    if (position.y < 0) {
        position.y = 0;
    }
    if (character->mAccessMap != NULL) {
        const Vec3 &mapOrigin = GetMapOrigin(&character->mAccessMap);
        pointX = mapOrigin.x;
        MapHeightValue originY = (MapHeightValue) mapOrigin.y;
        pointZ = mapOrigin.z;
        Vec3 corner;
        Vec3 mapSize;
        mapSize = GetMapSize(&character->mAccessMap);
        corner.x = pointX;
        corner.y = originY;
        corner.z = pointZ;
        Vec3 *farCorner = AddToVec(&corner, mapSize);
        s32 maxX = farCorner->x;
        s32 maxZ = farCorner->z;
        if (position.x < pointX) {
            position.x = pointX;
        } else if (position.x > maxX - 1) {
            position.x = maxX - 1;
        }
        if (position.z < pointZ) {
            position.z = pointZ;
        } else if (position.z > maxZ - 1) {
            position.z = maxZ - 1;
        }
    }
    return position;
}
