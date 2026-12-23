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
s32 GetDefaultCollisionScale();
s32 GetDefaultCollisionFlag();

inline MapColl::MapColl(s32 a) {
    mDisabled = 0;
    mMap = 0;
    mUnroundedRadius = a;
    mRadius = AdjustProbeRadius(*this, a);
    mCollisionMask.mCollision = 6;
    mCollisionMask.mTerrain = 0;
    mHit = 0;
    mStuck = 0;
    mHitCollision.mCollision = 0;
    mHitCollision.mTerrain = 0;
}

class Character : public CharacterHandleKey,
                  public Billboard,
                  public CollCommon,
                  public MapAccess,
                  public MapColl,
                  public TPTargetCharacter {
public:
    static void operator delete(void *a) {}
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
    virtual s32 GetSpeciesNo();
    virtual s32 GetCharacterPartyIndex();
    virtual void SetCharacterPartyIndex(s32 a);
    virtual s32 TryEnterState(s32 state);
    virtual BOOL TryStartTalkOrScript(s32 a);
    virtual u32 GetWazaKind();
    virtual s32 GetWazaLevel();
    virtual s32 func_02002308(Character *target, s32 slotIndex);
    virtual BOOL func_0200230c();
    virtual BOOL func_02002310();
    virtual BOOL func_02002314();
    virtual BOOL IsTriggeredByPlayer();
    virtual BOOL func_0200231c();
    virtual s32 IsActionPending();
    virtual s32 CheckRequirement(s32 a, u32 b, s32 c);
    virtual BOOL TryStartReaction(s32 a, s32 b, s32 c);
    virtual BOOL func_0200232c();
    virtual BOOL func_02002330();
    virtual BOOL func_02002334();
    virtual s32 func_02002338(Character *target);
    virtual s32 GetReactionValue(s32 a);
    virtual u32 GetLineType();
    virtual s32 GetLineTypeValue();
    virtual s32 GetLineTypeExtraValue();
    virtual s32 IsCaptured();
    BOOL IsInView();
    virtual BOOL IsPointInView(Vec3 *a, s32 b);
    virtual void func_02002350(Vec3 *a, s32 *b);
    virtual Vec3 GetReactionPoint(s32 a);
    virtual Vec3 GetReactionPointOffset(s32 a);
    virtual BOOL HasTargetPoint();
    virtual Vec3 GetTargetPoint();
    virtual void func_020023b8();
    virtual s32 IsControlDone();
    virtual s32 func_020023c0();
    virtual s32 func_020023c4();
    virtual void SetAnimUpdatesEnabled(s32 a);
    virtual void SetHelpDoneScriptId(s32 a);
    virtual s32 GetHelpDoneScriptId();
    virtual ObjDescEntry **GetObjDescs();
    virtual void func_02002400();
    virtual void func_02002404();
    virtual BOOL HasEnteredState115();
    virtual s32 GetMapIconKind();
    virtual BOOL HasMapIcon();
    virtual s32 func_02002410();
    virtual void func_02002414(Vec3 *a, s32 b);
    virtual s32 func_02002418();
    virtual void func_0200241c();
    virtual void func_02002420();
    virtual void func_02002424();
    virtual void func_02002428(Character *a);
    virtual void func_0200242c(Character *a, Vec3 *b);
    virtual void UpdateMoveInput();
    virtual void func_v63(s32 a, s32 b);
    virtual void UpdateCollisionPosition();
    virtual void UpdateMovement();
    virtual void UpdateBillboardPosition();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void Draw();
    virtual BOOL TryTouch(s32 a, s32 b);
    virtual Vec3 func_02002434();
    virtual void SetPosition(Vec3 *a);
    virtual void SetPositionCoords(s32 a, s32 b, s32 c);
    virtual Vec3 *GetPosition();
    virtual void SetHeading(s32 a);
    virtual s32 GetHeading();
    virtual s32 GetShapeExtent();
    virtual Vec3 *GetShapePosition();
    virtual Vec3 *GetShapeVelocity();
    virtual void func_v2(CollCommon *a);
    virtual void ApplyHitArea(HitArea *a);
    virtual void func_020024b0(HitArea *a, Character *b);
    virtual s32 func_020024b4(Character *target);
    virtual s32 StopAndEnterState11();
    virtual s32 RequestSpawnMapChange(s32 a);
    virtual s32 HoldInState13();
    virtual s32 StopAndEnterState14();
    virtual s32 EndStateHoldAndRemove(Character *a);
    virtual s32 EndStateHold(Character *character);
    virtual s32 func_020024d0(Character *target);
    virtual s32 StopAndEnterState17();
    virtual s32 StartLaunchToward(Vec3 *a);
    virtual s32 func_020024dc();
    virtual void func_020024e0(s32 a);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 a);
    virtual s32 GetMemberIndex();
    virtual void SetMemberIndex(s32 a);
    virtual Vec3 GetCellRectCorner(s32 a);
    virtual BOOL IsBusy();
    void ClearPaletteAnim();
    void SetDamageFlash(s32 b);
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
    /* 44c */ Unk0206a318C mCondition8Effect;
    /* 454 */ Unk0206a318C mCondition4Effect;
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
