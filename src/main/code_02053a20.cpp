#include "main/code_02053a20.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "fixed_vector_math_4.h"
#include "main/code_02007818.h"
#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b494c.h"

#pragma thumb on

MapCamera::MapCamera() {
    mEnabled = FALSE;
    mGoalCharacter.mCharacter = NULL;
    ResetMapCamera();
}

MapCamera::~MapCamera() {}

void MapCamera::ResetMapCamera() {
    mOffsetX.x = 0;
    mOffsetX.y = 0;
    mOffsetX.z = 0;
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
    Vec3 upCopy;
    upCopy.x = upVector.x;
    upCopy.y = upVector.y;
    upCopy.z = upVector.z;
    CopyVec(&mCamera.mUpVector, &upCopy);
    mLookAtX.x = zero.x;
    mLookAtX.y = zero.y;
    mLookAtX.z = zero.z;
    AdvanceLookAt();
}

Vec3Result GetCameraLookAt(MapCamera *camera) {
    Vec3 point;
    VEC_Add(&camera->mLookAtX, &camera->mOffsetX, &point);
    return (Vec3Result &) point;
}

#pragma thumb on

static inline void CopyBoundsPoint(Vec3 *dest, Vec3 source) {
    dest->x = source.x;
    dest->y = source.y;
    dest->z = source.z;
}

Vec3Result GetCameraLookAtInMap(MapCamera *camera, Map *map) {
    Vec3 point = GetCameraLookAt(camera);
    Vec3 low;
    Vec3 high;
    if (map) {
        CopyBoundsPoint(&low, map->mUnk_19ec);
        CopyBoundsPoint(&high, map->mUnk_19f8);
        AddToVec(&high, &low);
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

static inline void CopyLookAtPoint(Vec3 *dest, Vec3 *source) {
    Vec3 copy;
    copy.x = source->x;
    copy.y = source->y;
    copy.z = source->z;
    CopyVec(dest, &copy);
}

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
    CopyLookAtPoint(&mCamera.mLookAt, &lookAt);
}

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
            Vec3 *point = (Vec3 *) mSourceOrGoalX;
            x = point->x;
            y = point->y;
            z = point->z;
            break;
        }
        case CAMERA_GOAL_CHARACTER:
            if (IsCharacterHandleValid(&mGoalCharacter) != 0) {
                Vec3 *position = GetCharacterHandlePosition(&mGoalCharacter);
                x = position->x;
                y = position->y;
                z = position->z;
            } else {
                x = mLookAtX.x;
                y = mLookAtX.y;
                z = mLookAtX.z;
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
        Vec3 start;
        start.x = mStartLookAtX.x;
        start.y = mStartLookAtX.y;
        start.z = mStartLookAtX.z;
        SubtractFromVec(&blended, &start);
        ScaleVec(&blended, weight);
        Vec3 startCopy;
        startCopy.x = mStartLookAtX.x;
        startCopy.y = mStartLookAtX.y;
        startCopy.z = mStartLookAtX.z;
        AddToVec(&blended, &startCopy);
        x = blended.x;
        y = blended.y;
        z = blended.z;
    } else {
        mBlendFrameCount = 0;
        mBlendFrames = mBlendFrameCount;
    }
    mLookAtX.x = x;
    mLookAtX.y = y;
    mLookAtX.z = z;
}

enum Unk02053b5cA { Unk02053b5cA_0 };

BOOL MapCamera::SetupMapView(Map *map) {
    if (mEnabled == 0) {
        return FALSE;
    }
    s32 top = 0x11750;
    s32 bottom = 0x7d0;
    Unk02053b5cA left = (Unk02053b5cA) 0;
    s32 right = 0x20000;
    s32 scale = mViewScale;
    if (scale != 0x1000) {
        top = MUL_FIXED12_ROUNDED(scale, 0x11750);
        bottom = MUL_FIXED12_ROUNDED(scale, 0x7d0);
        right = MUL_FIXED12_ROUNDED(scale, 0x20000);
        left = (Unk02053b5cA) 0;
    }
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = top;
    mCamera.mBottom = bottom;
    mCamera.mFovSinOrLeft = (s32) left;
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
    mStartLookAtX.x = mLookAtX.x;
    mStartLookAtX.y = mLookAtX.y;
    mStartLookAtX.z = mLookAtX.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowPoint(s32 point, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_POINTER;
    mSourceOrGoalX = point;
    mStartLookAtX.x = mLookAtX.x;
    mStartLookAtX.y = mLookAtX.y;
    mStartLookAtX.z = mLookAtX.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowParty(s32 partyIndex, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_PARTY;
    mSourceOrGoalX = partyIndex;
    mStartLookAtX.x = mLookAtX.x;
    mStartLookAtX.y = mLookAtX.y;
    mStartLookAtX.z = mLookAtX.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}

void MapCamera::FollowCharacter(Unk02003260A *character, s32 frameCount) {
    mGoalKind = CAMERA_GOAL_CHARACTER;
    SetCharacterHandle(&mGoalCharacter, character);
    mStartLookAtX.x = mLookAtX.x;
    mStartLookAtX.y = mLookAtX.y;
    mStartLookAtX.z = mLookAtX.z;
    mBlendFrames = 0;
    mBlendFrameCount = frameCount;
    if (mBlendFrameCount == 0) {
        AdvanceLookAt();
    }
}
