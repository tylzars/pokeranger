#include "Camera/map_camera.h"
#include "Math/vector_arithmetic.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "fixed_vector_operations.h"
#include "Character/character_handle_set.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Camera/camera.h"

#pragma thumb on

MapCamera::MapCamera() {
    mEnabled = FALSE;
    mGoalCharacter.mCharacter = NULL;
    ResetMapCamera();
}

MapCamera::~MapCamera() {}

void MapCamera::ResetMapCamera() {
    mOffset.x = 0;
    mOffset.y = 0;
    mOffset.z = 0;
    mViewScale = 0x1000;
    mGoalKind = 0;
    mBlendFrames = 0;
    mBlendFrameCount = 0;
    mUnk_94 = 0;
    mUnk_98 = 0;
    mUnk_9c = 0;
    mUnk_a0 = 0;
    Vec3 zero;
    SetVec(&zero, 0, 0, 0);
    Vec3 upVector;
    SetVec(&upVector, 0, 0xb50, -0xb50);
    CopyPosition(&mCamera.mUpVector, &upVector);
    mLookAt.x = zero.x;
    mLookAt.y = zero.y;
    mLookAt.z = zero.z;
    AdvanceLookAt();
}

Vec3Result GetCameraLookAt(MapCamera *camera) {
    Vec3 point;
    VEC_Add(&camera->mLookAt, &camera->mOffset, &point);
    return (Vec3Result &) point;
}

#pragma thumb on

static inline void CopyBoundsPoint(Vec3 *dest, Vec3 source) {
    dest->x = source.x;
    dest->y = source.y;
    dest->z = source.z;
}

// Keeps the look-at point half a screen inside the map's edges; no clamp without a map.
Vec3Result GetCameraLookAtInMap(MapCamera *camera, Map *map) {
    Vec3 point = GetCameraLookAt(camera);
    Vec3 low;
    Vec3 high;
    if (map) {
        CopyBoundsPoint(&low, map->mOrigin);
        CopyBoundsPoint(&high, map->mSize);
        AddToVec(&high, low);
        low.x += 0x10000;
        low.z += 0xc000;
        high.x -= 0x10000;
        high.z -= 0xc000;
        if (point.x < low.x) {
            point.x = low.x;
        } else if (point.x > high.x) {
            point.x = high.x;
        }
        if (point.z < low.z) {
            point.z = low.z;
        } else if (point.z > high.z) {
            point.z = high.z;
        }
    }
    return (Vec3Result &) point;
}

#pragma thumb on

void MapCamera::PlaceInMap(Map *map) {
    Vec3 lookAt = GetCameraLookAtInMap(this, map);
    lookAt.x &= 0xfffffe00;
    lookAt.z &= 0xfffffe00;
    s32 scale = mViewScale;
    if (scale != 0x1000) {
        lookAt.x -= scale << 4;
        lookAt.z += scale * 12;
    } else {
        lookAt.x -= 0x10000;
        lookAt.z += 0xc7d0;
    }
    Vec3 position = lookAt;
    position.y += 0x100000;
    position.z += 0x100000;
    SetCameraPosition(&mCamera, &position);
    CopyPosition(&mCamera.mLookAt, &lookAt);
}

// Moves the look-at to the camera's goal, blending from the start point while a blend runs.
void MapCamera::AdvanceLookAt() {
    if (mEnabled == 0) {
        return;
    }
    s32 x;
    s32 y;
    s32 z;
    switch (mGoalKind) {
        case CAMERA_GOAL_PARTY: {
            Party *party = &gGameData->mParties[mSourceOrGoalX];
            Vec3 *partyPosition = &party->mCameraGoal;
            x = partyPosition->x;
            y = partyPosition->y;
            z = partyPosition->z;
            break;
        }
        case CAMERA_GOAL_POINT:
            x = mSourceOrGoalX;
            y = mGoalY;
            z = mGoalZ;
            break;
        case CAMERA_GOAL_POINTER: {
            Vec3 *point = mFollowedPoint;
            x = point->x;
            y = point->y;
            z = point->z;
            break;
        }
        case CAMERA_GOAL_CHARACTER:
            if (IsCharacterHandleValid(&mGoalCharacter) != FALSE) {
                Vec3 *position = GetCharacterHandlePosition(&mGoalCharacter);
                x = position->x;
                y = position->y;
                z = position->z;
            } else {
                x = mLookAt.x;
                y = mLookAt.y;
                z = mLookAt.z;
            }
            break;
    }
    if (mBlendFrames < mBlendFrameCount) {
        Vec3 blended;
        blended.x = x;
        blended.y = y;
        blended.z = z;
        mBlendFrames = mBlendFrames + 1;
        s32 weight = (mBlendFrames << 12) / mBlendFrameCount;
        SubtractVec(&blended, &mStartLookAt);
        ScaleVec(&blended, weight);
        AddCopyToVec(&blended, mStartLookAt);
        x = blended.x;
        y = blended.y;
        z = blended.z;
    } else {
        mBlendFrameCount = 0;
        mBlendFrames = mBlendFrameCount;
    }
    mLookAt.x = x;
    mLookAt.y = y;
    mLookAt.z = z;
}

BOOL MapCamera::SetupMapView(Map *map) {
    if (mEnabled == 0) {
        return FALSE;
    }
    s32 top = 0x11750;
    s32 bottom = 0x7d0;
    s32 left = 0;
    s32 right = 0x20000;
    s32 scale = mViewScale;
    if (scale != 0x1000) {
        top = MUL_FIXED12_ROUNDED(scale, 0x11750);
        bottom = MUL_FIXED12_ROUNDED(scale, 0x7d0);
        right = MUL_FIXED12_ROUNDED(scale, 0x20000);
        left = 0;
    }
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = top;
    mCamera.mBottom = bottom;
    mCamera.mFovSinOrLeft = left;
    mCamera.mFovCosOrRight = right;
    PlaceInMap(map);
    return mCamera.SetupView();
}

void MapCamera::ReleaseMapView() {
    if (mEnabled != 0) {
        mCamera.ReleaseView();
    }
}

void MapCamera::FollowLocalParty(s32 frameCount) {
    FollowParty(gGameData->mLocalPlayerIndex, frameCount);
}

void MapCamera::LookAtPoint(Vec3 *point, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_POINT;
    mSourceOrGoalX = point->x;
    mGoalY = point->y;
    mGoalZ = point->z;
    mStartLookAt.x = mLookAt.x;
    mStartLookAt.y = mLookAt.y;
    mStartLookAt.z = mLookAt.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowPoint(Vec3 *point, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_POINTER;
    mFollowedPoint = point;
    mStartLookAt.x = mLookAt.x;
    mStartLookAt.y = mLookAt.y;
    mStartLookAt.z = mLookAt.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowParty(s32 partyIndex, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_PARTY;
    mSourceOrGoalX = partyIndex;
    mStartLookAt.x = mLookAt.x;
    mStartLookAt.y = mLookAt.y;
    mStartLookAt.z = mLookAt.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowCharacter(Character *character, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_CHARACTER;
    SetCharacterHandle(&mGoalCharacter, character);
    mStartLookAt.x = mLookAt.x;
    mStartLookAt.y = mLookAt.y;
    mStartLookAt.z = mLookAt.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}
