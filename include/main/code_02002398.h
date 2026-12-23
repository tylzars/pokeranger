#pragma once

#include "types.h"
#include "main/code_02006fb8.h"
#include "main/code_020585a8.h"
#include "main/code_02005c60.h"
#include "main/code_0200568c.h"
#include "main/code_02045bc0.h"
#include "main/code_02007048.h"
#include "main/code_020075cc.h"
#include "main/code_0206a318.h"

struct PaletteAnim;
class Character;
class Control;
struct ScriptThread;
struct ObjDescEntry;
struct HitArea;
class Map;
struct CharacterMgr;

void SetAllCharacterGreenOutlines(CharacterMgr *mgr, s32 marked);
void ClearAllCharacterOutlines(CharacterMgr *mgr);
void UpdateOutlinePalettes(CharacterMgr *mgr);

inline MapColl::MapColl(s32 a) {
    mDisabled = 0;
    mMap = NULL;
    mUnroundedRadius = a;
    mRadius = AdjustProbeRadius(*this, a);
    mCollisionMask.mCollision = 6;
    mCollisionMask.mTerrain = 0;
    mHit = 0;
    mStuck = 0;
    mHitCollision.mCollision = 0;
    mHitCollision.mTerrain = 0;
}

inline void MapColl::SetRadius(s32 radius) {
    mUnroundedRadius = radius;
    mRadius = AdjustProbeRadius(*this, radius);
}

// Character::mCharacterFlags
#define CHARACTER_FLAG_NEAR_VIEW 1
#define CHARACTER_FLAG_ALWAYS_UPDATE 2
#define CHARACTER_FLAG_DELETE_REQUESTED 4
#define CHARACTER_FLAG_IN_PLAY 0x10
#define CHARACTER_FLAG_KIND_OUTLINE 0x20
#define CHARACTER_FLAG_CYAN_OUTLINE 0x40
#define CHARACTER_FLAG_ORANGE_OUTLINE 0x80
#define CHARACTER_FLAG_GREEN_OUTLINE 0x100
#define CHARACTER_FLAG_PURPLE_OUTLINE 0x200
#define CHARACTER_FLAG_ANIM_ADVANCES 0x400
#define CHARACTER_FLAG_ANIM_UPDATES 0x800
#define CHARACTER_FLAG_TURN_ENABLED 0x1000
#define CHARACTER_FLAG_HIDDEN_BY_STATE 0x2000
#define CHARACTER_FLAG_SCRIPT_HIDDEN 0x4000
#define CHARACTER_FLAG_HIDDEN 0x8000
#define CHARACTER_FLAG_MAP_TINT0_DISABLED 0x10000
#define CHARACTER_FLAG_MAP_TINT3_DISABLED 0x20000
#define CHARACTER_FLAG_DRAW_OVER_COVER 0x100000
#define CHARACTER_FLAG_NOT_SHOWN_ON_MAP 0x200000
#define CHARACTER_FLAG_ALWAYS_ON_SCREEN 0x800000
#define CHARACTER_FLAG_NOT_REMOVABLE 0x1000000
#define CHARACTER_FLAG_OUT_OF_VIEW 0x2000000
#define CHARACTER_FLAGS_OUTLINES                                                                                       \
    (CHARACTER_FLAG_KIND_OUTLINE | CHARACTER_FLAG_CYAN_OUTLINE | CHARACTER_FLAG_ORANGE_OUTLINE |                       \
     CHARACTER_FLAG_GREEN_OUTLINE | CHARACTER_FLAG_PURPLE_OUTLINE)
#define CHARACTER_FLAGS_HIDDEN (CHARACTER_FLAG_HIDDEN_BY_STATE | CHARACTER_FLAG_SCRIPT_HIDDEN | CHARACTER_FLAG_HIDDEN)
// Character::mConditionFlags
#define CONDITION_FLAG_CONDITION8_EFFECT 4
#define CONDITION_FLAG_CONDITION8_HOLD 8
#define CONDITION_FLAG_CONDITION4_EFFECT 0x100
#define CONDITION_FLAG_CONDITION4_HOLD 0x200
#define CONDITION_FLAG_DAMAGE_FLASH 0x1000
#define CONDITION_FLAGS_CONDITION8 (CONDITION_FLAG_CONDITION8_EFFECT | CONDITION_FLAG_CONDITION8_HOLD)
#define CONDITION_FLAGS_CONDITION4 (CONDITION_FLAG_CONDITION4_EFFECT | CONDITION_FLAG_CONDITION4_HOLD)
// Line types of a capture line
#define LINE_TYPE_NORMAL 0
#define LINE_TYPE_KAKUTOU 1
#define LINE_TYPE_DOKU 2
#define LINE_TYPE_JIMEN 3
#define LINE_TYPE_HIKOU 4
#define LINE_TYPE_MUSI 5
#define LINE_TYPE_IWA 6
#define LINE_TYPE_GHOST 7
#define LINE_TYPE_HAGANE 8
#define LINE_TYPE_HONOO 9
#define LINE_TYPE_MIZU 10
#define LINE_TYPE_DENKI 11
#define LINE_TYPE_KUSA 12
#define LINE_TYPE_KOORI 13
#define LINE_TYPE_ESP 14
#define LINE_TYPE_DRAGON 15
#define LINE_TYPE_AKU 16
// mFacing values of a Pokemon
#define POKEMON_FACING_DOWN_LEFT 0
#define POKEMON_FACING_UP_LEFT 1
#define POKEMON_FACING_UP_RIGHT 2
#define POKEMON_FACING_DOWN_RIGHT 3
class Character : public CharacterHandleKey,
                  public Billboard,
                  public CollCommon,
                  public MapAccess,
                  public MapColl,
                  public TPTargetCharacter {
public:
    static void operator delete(void *block) {}
    Character(Map *map);
    virtual ~Character();
    virtual s32 GetCharacterKind();
    virtual s32 GetShownKind();
    virtual s32 GetCharacterId();
    virtual s32 GetSpeciesId();
    virtual s32 GetShownId();
    virtual s32 GetNoInKind();
    virtual s32 GetZukanNo();
    virtual s32 GetPlayerKind();
    virtual s32 GetSpawnId();
    virtual s32 GetSpawnMapId();
    virtual s32 GetNameNo();
    virtual s32 GetCharacterPartyIndex();
    virtual void SetCharacterPartyIndex(s32 partyIndex);
    virtual BOOL TryEnterState(s32 state);
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual u32 GetWazaKind();
    virtual s32 GetWazaLevel();
    virtual BOOL StartApproach(Character *target, s32 slotIndex);
    virtual BOOL HasFinishedApproach();
    virtual BOOL CancelApproach();
    virtual BOOL StartApproachAction();
    virtual BOOL IsTriggeredByPlayer();
    virtual BOOL HasFinishedApproachAction();
    virtual BOOL IsActionPending();
    virtual s32 CheckRequirement(s32 entryId, u32 amount, s32 includeSingle);
    virtual BOOL TryStartReaction(s32 listId, s32 amount, s32 playerIndex);
    virtual BOOL StartForcedLeave();
    virtual BOOL StartForcedLeaveWithEffect();
    virtual BOOL HasFinishedForcedLeave();
    virtual BOOL ShouldDoFieldAction(Character *object);
    virtual s32 GetReactionValue(s32 listId);
    virtual u32 GetLineType();
    virtual s32 GetLineTypeValue();
    virtual s32 GetLineTypeExtraValue();
    virtual BOOL IsCaptured();
    BOOL IsInView();
    virtual BOOL IsPointInView(Vec3 *position, s32 radius);
    virtual void GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale);
    virtual Vec3 GetReactionPoint(s32 listId);
    virtual Vec3 GetReactionPointOffset(s32 listId);
    virtual BOOL HasTargetPoint();
    virtual Vec3 GetTargetPoint();
    virtual void UpdateCurrentState();
    virtual BOOL IsControlDone();
    virtual s32 ReturnCharacterZero();
    virtual s32 ReturnCharacterOne();
    virtual void SetAnimUpdatesEnabled(s32 isSet);
    virtual void SetHelpDoneScriptId(s32 scriptId);
    virtual s32 GetHelpDoneScriptId();
    virtual ObjDescEntry **GetObjDescs();
    virtual void EnterOutOfPlayState();
    virtual void LeaveOutOfPlayState();
    virtual BOOL IsHiddenOutOfPlay();
    virtual s32 GetMapIconKind();
    virtual BOOL HasMapIcon();
    virtual BOOL IsHidden();
    virtual void StartMoveToPointState(Vec3 *position, s32 callCount);
    virtual BOOL IsMovingToPoint();
    virtual void SetRecordEffectState();
    virtual void SetState106();
    virtual void SetState107();
    virtual void SetCarryAwayState(Character *object);
    virtual void SetDeliverState(Character *object, Vec3 *position);
    virtual void UpdateMoveInput();
    virtual void UpdateVelocity();
    virtual void UpdateCollisionPosition();
    virtual void UpdateMovement();
    virtual void UpdateBillboardPosition();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void Draw();
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual Vec3 GetEffectOffset();
    virtual void SetPosition(Vec3 *position);
    virtual void SetPositionCoords(s32 posX, s32 posY, s32 posZ);
    virtual Vec3 *GetPosition();
    virtual void SetHeading(s32 heading);
    virtual s32 GetHeading();
    virtual s32 GetShapeExtent();
    virtual Vec3 *GetShapePosition();
    virtual Vec3 *GetShapeVelocity();
    virtual void func_v2(CollCommon *other);
    virtual void ApplyHitArea(HitArea *area);
    virtual void RunTowardHitSource(HitArea *area, Character *source);
    virtual BOOL StartRiseAwayState(Character *target);
    virtual s32 StopAndEnterState11();
    virtual s32 RequestSpawnMapChange(s32 spawnId);
    virtual s32 HoldInCatchState();
    virtual s32 StopAndEnterDropWaitState();
    virtual s32 EndStateHoldAndRemove(Character *character);
    virtual s32 EndStateHold(Character *character);
    virtual BOOL TryStartPlayerLaunch(Character *target);
    virtual s32 StopAndEnterFallHideState();
    virtual s32 StartLaunchToward(Vec3 *goal);
    virtual s32 func_020024dc();
    virtual void NopCharacter(s32 a);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 captureResult);
    virtual s32 GetMemberIndex();
    virtual void SetMemberIndex(s32 memberIndex);
    virtual Vec3 GetCellRectCorner(s32 index);
    virtual BOOL IsBusy();
    void ClearPaletteAnim();
    void SetDamageFlash(s32 isOn);
    s32 GetMoveInputHeading();

    /* 370 */ Vec3 mCollisionPush;
    /* 37c */ Character *mMgrNext;
    /* 380 */ Character *mMgrPrev;
    /* 384 */ Vec3 mPos;
    /* 390 */ Vec3 mPrevPos;
    /* 39c */ Vec3 mCollisionPos;
    /* 3a8 */ s32 mBodyOffsetX;
    /* 3ac */ s32 mBodyOffsetY;
    /* 3b0 */ s32 mBodyOffsetZ;
    /* 3b4 */ Vec3 mCharacterVelocity;
    /* 3c0 */ s32 mAddedVelocityX;
    /* 3c4 */ s32 mAddedVelocityY;
    /* 3c8 */ s32 mAddedVelocityZ;
    /* 3cc */ s32 mCharacterHeading;
    /* 3d0 */ s32 mCharacterSpeed;
    /* 3d4 */ s32 mVelocityMax;
    /* 3d8 */ s32 mVelocityMin;
    /* 3dc */ s32 mTurnPerFrame;
    /* 3e0 */ s32 mSpeedScale;
    /* 3e4 */ s32 mBodyRadiusScale;
    /* 3e8 */ s32 mBodyRadius;
    /* 3ec */ s32 mViewExtent;
    /* 3f0 */ u8 mAnimWritten;
    /* 3f1 */ u8 mUnk_3f1[3];
    /* 3f4 */ u32 mFacing;
    /* 3f8 */ s32 mAnimation;
    /* 3fc */ s32 mMoveInputX;
    /* 400 */ s32 mMoveInputY;
    /* 404 */ s32 mFacingMode;
    /* 408 */ s32 mOutlineOffset;
    /* 40c */ u16 mColorOffset;
    /* 40e */ u16 mVertexColor;
    /* 410 */ u16 mTintColor;
    /* 412 */ u8 mTintAlpha;
    /* 413 */ u8 pad_413;
    /* 414 */ s32 mUnk_414;
    /* 418 */ u32 mCharacterFlags;
    /* 41c */ u16 mConditionFlags;
    /* 41e */ u8 mMemberIndex;
    /* 41f */ u8 mAlpha;
    /* 420 */ ColorFade mConditionFade;
    /* 434 */ ColorFade mDamageFlashFade;
    /* 448 */ u8 mConditionFrames;
    /* 449 */ u8 mCondition4Frames;
    /* 44a */ u8 mDamageFlashFrames;
    /* 44b */ u8 mEffectsHidden;
    /* 44c */ EffectHandle mCondition8Effect;
    /* 454 */ EffectHandle mCondition4Effect;
    /* 45c */ s32 mDataFileRef;
    /* 460 */ u8 mUnk_460[0x4];
    /* 464 */ Control *mControl;
    /* 468 */ Control *mScriptControl;
    /* 46c */ s32 mTalkScriptId;
    /* 470 */ s32 mTalkMessageId;
    /* 474 */ ScriptThread *mScriptThread;
    /* 478 */ u16 mSpawnCharacterId;
    /* 47a */ u8 pad_47a[0x2];
    /* 47c */ PaletteAnim *mPaletteAnim;
};
