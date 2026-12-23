#pragma once

#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_handle_struct.h"
#include "Camera/map_camera_class.h"

class TPTarget;
class TPTargetMgr;

void UnlinkTPTarget(TPTargetMgr *list, TPTarget *node);
void LinkTPTarget(TPTargetMgr *list, TPTarget *node);

// TPTarget::mTouchShape
#define TOUCH_SHAPE_ROUND 0
#define TOUCH_SHAPE_RECT 1
#define TOUCH_SHAPE_CUSTOM 2
class Character;

void SetTouchListed(TPTarget &object, BOOL listed);

// TPTarget::mTouchFlags: in the manager's list, can be touched, taken by the menu key, taken by a point ahead
#define TOUCH_TARGET_FLAG_LISTED 1
#define TOUCH_TARGET_FLAG_TOUCHABLE 2
#define TOUCH_TARGET_FLAG_MENU_KEY 4
#define TOUCH_TARGET_FLAG_KEY_AHEAD 8
// An object the stylus can touch.
class TPTarget {
public:
    TPTarget();
    virtual ~TPTarget();
    virtual void SetTouchOwner(Character *owner);
    virtual Character *GetTouchOwner();
    virtual BOOL ContainsPoint(s32 touchX, s32 touchY) {
        return FALSE;
    }
    virtual void UpdateTouchArea() {}
    virtual BOOL TryTouch(s32 playerIndex, s32 mode) {
        return FALSE;
    }

    /* 04 */ TPTarget *mNextTPTarget;
    /* 08 */ TPTarget *mPrevTPTarget;
    /* 0c */ u8 mTouchFlags;
    /* 0d */ u8 pad_0d[0x3];
    /* 10 */ s32 mTouchShape;
    /* 14 */ s32 mTouchPriority;
    /* 18 */ s32 mScreenX;
    /* 1c */ s32 mScreenY;
    /* 20 */ s32 mTouchDepth;
    union {
        /* 24 */ s32 mTouchExtent;
        struct {
            /* 24 */ s16 mTouchExtentX;
            /* 26 */ s16 mTouchExtentY;
        };
    };
};

class TPTargetCharacter : public TPTarget {
public:
    TPTargetCharacter() {
        mTouchOwner = NULL;
    }
    virtual void SetTouchOwner(Character *owner) {
        mTouchOwner = owner;
    }
    virtual Character *GetTouchOwner() {
        return mTouchOwner;
    }

    /* 28 */ Character *mTouchOwner;
};

class PlayerTouchState {
public:
    PlayerTouchState();
    ~PlayerTouchState();

    /* 00 */ u8 mKeyTouchLatch;
    /* 01 */ u8 mDragStarted;
    /* 02 */ u8 mTouchBlockLatch;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mDragEnabled;
    /* 05 */ u8 mDragVisible;
    /* 06 */ u8 mPriorityEnabled[7];
    /* 0d */ u8 pad_0d[3];
    /* 10 */ s32 mPriorityLimit;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 pad_17;
    /* 18 */ HSN::CameraStd mCamera;
    /* 5c */ Vec3 mUnk_5c;
    /* 68 */ Vec3 mUnk_68;
    /* 74 */ TPTarget *mPressedObject;
    /* 78 */ CharacterHandle mPressedHandle;
    /* 80 */ s32 mKeyTouchX;
    /* 84 */ s32 mKeyTouchY;
    /* 88 */ u32 mBlockedHeldKeys;
};

class TPTargetMgr {
public:
    TPTargetMgr();
    virtual ~TPTargetMgr();
    virtual void StartDrag(s32 index);
    virtual void SetHoldAfterDrag(s32 playerIndex, u8 holdAfterDrag);
    virtual void StopDrag(s32 playerIndex);
    virtual void FinishDrag(s32 playerIndex);
    virtual void SetDragLocked(s32 playerIndex, BOOL isLocked);
    virtual void SetDragStartPoint(s32 playerIndex, Vec3 *point);
    virtual void SetDragEndPoint(s32 playerIndex, Vec3 *point);
    virtual void DrawDrag(s32 playerIndex);
    virtual void NopAfterPlayerTouch(s32 playerIndex);
    virtual void SetDragHidden(s32 playerIndex, BOOL isHidden);
    virtual s32 OnTouchPressed(s32 player, ScreenPoint *point, TPTarget *target);
    virtual BOOL OnTouchReleased(s32 player, TPTarget *target);
    virtual BOOL OnTouchDown(s32 player, TPTarget *target);

    void UpdatePlayerTouch(s32 player);

    /* 04 */ TPTarget *mHead;
    /* 08 */ PlayerTouchState mPlayerStates[1];
};

BOOL DispatchTouch(TPTargetMgr *mgr, s32 player, ScreenPoint *point, u32 pressed, u32 down, u32 released,
                   u8 ignorePoint, u8 aheadSearch);
BOOL IsPlayerTouchAllowed(TPTargetMgr *mgr, s32 player);
BOOL IsPlayerMenuOpenAllowed(TPTargetMgr *mgr, s32 player);
BOOL GetScreenPointAhead(s32 partyIndex, ScreenPoint *outPoint, s32 distance);
TPTarget *FindTouchedObject(TPTargetMgr *mgr, ScreenPoint *point, s32 mode, s32 player, BOOL ignorePoint,
                            u8 aheadSearch);

BOOL IsPriorityAllowed(TPTargetMgr &mgr, s32 player, s32 priority);
BOOL IsDragVisible(TPTargetMgr *mgr, s32 player);
s32 GetPriorityLimit(TPTargetMgr &mgr, s32 player);
void SetPriorityLimit(TPTargetMgr &mgr, s32 player, s32 limit);
void SetDragVisible(TPTargetMgr &mgr, s32 player, BOOL visible);
BOOL IsDragEnabled(TPTargetMgr *mgr, s32 player);
void SetDragEnabled(TPTargetMgr &mgr, s32 player, BOOL enabled);
void DrawTouchDrag(TPTargetMgr &mgr);
void UpdateTouch(TPTargetMgr &mgr);
