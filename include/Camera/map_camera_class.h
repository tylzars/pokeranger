#pragma once

#include "types.h"
#include "fixed_vector_operations.h"
#include "Character/character_handle_struct.h"
#include "Graphics/zsort_and_polygon_attr.h"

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
    void FollowCharacter(Character *character, s32 frameCount);
    void FollowParty(s32 partyIndex, s32 frameCount);
    void FollowPoint(Vec3 *point, s32 frameCount);
    void LookAtPoint(Vec3 *point, s32 frameCount);
    void FollowLocalParty(s32 frameCount);
    void ReleaseMapView();
    BOOL SetupMapView(Map *map);
    void AdvanceLookAt();
    void PlaceInMap(Map *map);
    void ResetMapCamera();

    /* 00 */ ZSortCamera mCamera;
    /* 60 */ u8 mEnabled;
    /* 61 */ u8 pad_61[0x3];
    /* 64 */ Vec3 mLookAt;
    /* 70 */ Vec3 mStartLookAt;
    /* 7c */ Vec3 mOffset;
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
