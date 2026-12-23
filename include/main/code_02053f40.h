#pragma once

#include "types.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260G.h"
#include "main/code_020071b0.h"

class Character;
class Map;

// A map camera: eases its look-at toward a party, a point or a character.
#define CAMERA_GOAL_PARTY 1
#define CAMERA_GOAL_POINT 2
#define CAMERA_GOAL_POINTER 3
#define CAMERA_GOAL_CHARACTER 4
#define CAMERA_PROJECTION_PERSPECTIVE 0
#define CAMERA_PROJECTION_ORTHO 2
class MapCamera {
public:
    MapCamera();
    ~MapCamera();
    void FollowCharacter(Character *a, s32 b);
    void FollowParty(s32 a, s32 b);
    void FollowPoint(Vec3 *a, s32 b);
    void LookAtPoint(Vec3 *a, s32 b);
    void FollowLocalParty(s32 a);
    void ReleaseMapView();
    BOOL SetupMapView(Map *a);
    void AdvanceLookAt();
    void PlaceInMap(Map *a);
    void ResetMapCamera();

    /* 00 */ ZSortCamera mCamera;
    /* 60 */ u8 mEnabled;
    /* 61 */ u8 pad_61[0x3];
    /* 64 */ Vec3 mLookAtX;
    /* 70 */ Vec3 mStartLookAtX;
    /* 7c */ Vec3 mOffsetX;
    /* 88 */ s32 mViewScale;
    /* 8c */ s32 mBlendFrames;
    /* 90 */ s32 mBlendFrameCount;
    /* 94 */ s32 mUnk_94;
    /* 98 */ s32 mUnk_98;
    /* 9c */ s32 mUnk_9c;
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mGoalKind;
    union {
        /* a8 */ s32 mSourceOrGoalX;
        /* a8 */ Vec3 *mFollowedPoint;
    };
    /* ac */ s32 mGoalY;
    /* b0 */ s32 mGoalZ;
    /* b4 */ CharacterHandle mGoalCharacter;
};
