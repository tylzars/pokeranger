#pragma once

#include "types.h"
#include "Input/tp_target_mgr.h"
#include "Sprite/billboard.h"
#include "Collision/coll_common.h"
#include "Collision/cell_collision_and_radius.h"
#include "Character/character_handle_key.h"
#include "Map/map_access.h"
#include "Graphics/color_fade_class.h"
#include "Effect/effect_handle.h"
#include "Math/vector_math.h"
#include "Math/hardware_divide.h"
#include "fixed_divide_and_square_root.h"
#include "File/data_file_cache.h"

struct PaletteAnim;
class Character;
class Control;
struct ScriptThread;
struct HitArea;
class Map;
struct CharacterMgr;

void SetAllCharacterGreenOutlines(CharacterMgr *mgr, s32 marked);
void ClearAllCharacterOutlines(CharacterMgr *mgr);
void UpdateOutlinePalettes(CharacterMgr *mgr);
void UpdateCharacterTintAndEffects(Character *character);

inline MapColl::MapColl(s32 radius) {
    mDisabled = 0;
    mMap = NULL;
    mUnroundedRadius = radius;
    mRadius = AdjustProbeRadius(*this, radius);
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

// What GetCharacterKind and GetShownKind give
#define CHARACTER_KIND_OTHER 0
#define CHARACTER_KIND_PLAYER 1
#define CHARACTER_KIND_NPC 2
#define CHARACTER_KIND_FIELD_POKEMON 3
#define CHARACTER_KIND_FOLLOWER 4
#define CHARACTER_KIND_YAKUMONO 5
#define CHARACTER_KIND_ITEM 6
// Player::mKind: a party's player, or an NPC
#define PLAYER_CHARACTER_PLAYER 1
#define PLAYER_CHARACTER_NPC 2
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
#define CHARACTER_FLAG_FLOW_UNDER_CONTROL 0x40000
#define CHARACTER_FLAG_DRAW_OVER_COVER 0x100000
#define CHARACTER_FLAG_NOT_SHOWN_ON_MAP 0x200000
#define CHARACTER_FLAG_MAP_ICON7 0x400000
#define CHARACTER_FLAG_ALWAYS_ON_SCREEN 0x800000
#define CHARACTER_FLAG_NOT_REMOVABLE 0x1000000
#define CHARACTER_FLAG_OUT_OF_VIEW 0x2000000
#define CHARACTER_FLAG_NO_NPC_COLLISION 0x40000000
#define CHARACTER_FLAG_MAP_ICON2 0x4000000
#define CHARACTER_FLAG_MAP_ICON4 0x8000000
#define CHARACTER_FLAG_MAP_ICON3 0x10000000
#define CHARACTER_FLAG_MAP_ICON5 0x20000000
#define CHARACTER_FLAGS_OUTLINES                                                                                       \
    (CHARACTER_FLAG_KIND_OUTLINE | CHARACTER_FLAG_CYAN_OUTLINE | CHARACTER_FLAG_ORANGE_OUTLINE |                       \
     CHARACTER_FLAG_GREEN_OUTLINE | CHARACTER_FLAG_PURPLE_OUTLINE)
#define CHARACTER_FLAGS_HIDDEN (CHARACTER_FLAG_HIDDEN_BY_STATE | CHARACTER_FLAG_SCRIPT_HIDDEN | CHARACTER_FLAG_HIDDEN)
// the bits saved with a character in the map state
#define CHARACTER_FLAGS_SAVED 0x1de9e01f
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
// Corners of a character's cell rectangle on screen, for GetCellRectCorner
#define CELL_CORNER_LOWER_LEFT 0
#define CELL_CORNER_UPPER_LEFT 1
#define CELL_CORNER_UPPER_RIGHT 2
#define CELL_CORNER_LOWER_RIGHT 3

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
    virtual s32 GetCharacterKind() {
        return CHARACTER_KIND_OTHER;
    }
    virtual s32 GetShownKind() {
        return GetCharacterKind();
    }
    virtual s32 GetCharacterId() {
        return -1;
    }
    virtual s32 GetSpeciesId() {
        return GetCharacterId();
    }
    virtual s32 GetShownId() {
        return GetCharacterId();
    }
    virtual s32 GetNoInKind() {
        return 0;
    }
    virtual s32 GetZukanNo() {
        return GetNoInKind();
    }
    virtual s32 GetPlayerKind() {
        return 2;
    }
    virtual s32 GetSpawnId() {
        return -1;
    }
    virtual s32 GetSpawnMapId() {
        return 0;
    }
    virtual s32 GetNameNo() {
        return 0;
    }
    virtual s32 GetCharacterPartyIndex() {
        return 1;
    }
    virtual void SetCharacterPartyIndex(s32 partyIndex) {}
    virtual BOOL TryEnterState(s32 state) {
        return FALSE;
    }
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual u32 GetWazaKind() {
        return 0;
    }
    virtual s32 GetWazaLevel() {
        return 1;
    }
    virtual BOOL StartApproach(Character *target, s32 slotIndex) {
        return FALSE;
    }
    virtual BOOL HasFinishedApproach() {
        return TRUE;
    }
    virtual BOOL CancelApproach() {
        return TRUE;
    }
    virtual BOOL StartApproachAction() {
        return FALSE;
    }
    virtual BOOL IsTriggeredByPlayer() {
        return FALSE;
    }
    virtual BOOL HasFinishedApproachAction() {
        return TRUE;
    }
    virtual BOOL IsActionPending() {
        return FALSE;
    }
    virtual s32 CheckRequirement(s32 entryId, u32 amount, BOOL includeSingle) {
        return 0;
    }
    virtual BOOL TryStartReaction(s32 listId, s32 amount, s32 playerIndex) {
        return FALSE;
    }
    virtual BOOL StartForcedLeave() {
        return TRUE;
    }
    virtual BOOL StartForcedLeaveWithEffect() {
        return TRUE;
    }
    virtual BOOL HasFinishedForcedLeave() {
        return TRUE;
    }
    virtual BOOL ShouldDoFieldAction(Character *object) {
        return TRUE;
    }
    virtual s32 GetReactionValue(s32 listId) {
        return 0;
    }
    virtual u32 GetLineType() {
        return 0;
    }
    virtual s32 GetLineTypeValue() {
        return 0;
    }
    virtual s32 GetLineTypeExtraValue() {
        return 0;
    }
    virtual BOOL IsCaptured() {
        return FALSE;
    }
    BOOL IsInView();
    virtual BOOL IsPointInView(Vec3 *position, s32 radius);
    virtual void GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale) {}
    virtual Vec3 GetReactionPoint(s32 listId) {
        return *GetPosition();
    }
    virtual Vec3 GetReactionPointOffset(s32 listId) {
        return *GetPosition();
    }
    virtual BOOL HasTargetPoint() {
        return FALSE;
    }
    virtual Vec3 GetTargetPoint() {
        return *GetPosition();
    }
    virtual void UpdateCurrentState() {
        UpdateCharacterTintAndEffects(this);
    }
    virtual BOOL IsControlDone();
    virtual s32 ReturnCharacterZero() {
        return 0;
    }
    virtual s32 ReturnCharacterOne() {
        return 1;
    }
    virtual void SetAnimUpdatesEnabled(BOOL isSet) {
        if (isSet != 0) {
            mCharacterFlags |= CHARACTER_FLAG_ANIM_UPDATES;
        } else {
            mCharacterFlags &= ~CHARACTER_FLAG_ANIM_UPDATES;
        }
    }
    virtual void SetHelpDoneScriptId(s32 scriptId) {}
    virtual s32 GetHelpDoneScriptId() {
        return 0;
    }
    virtual ObjDescEntry **GetObjDescs() {
        return NULL;
    }
    virtual void EnterOutOfPlayState() {}
    virtual void LeaveOutOfPlayState() {}
    virtual BOOL IsHiddenOutOfPlay() {
        return FALSE;
    }
    virtual s32 GetMapIconKind();
    virtual BOOL HasMapIcon() {
        return FALSE;
    }
    virtual BOOL IsHidden() {
        return FALSE;
    }
    virtual void StartMoveToPointState(Vec3 *position, s32 callCount) {}
    virtual BOOL IsMovingToPoint() {
        return FALSE;
    }
    virtual void SetRecordEffectState() {}
    virtual void SetState106() {}
    virtual void SetState107() {}
    virtual void SetCarryAwayState(Character *object) {}
    virtual void SetDeliverState(Character *object, Vec3 *position) {}
    virtual void UpdateMoveInput() {}
    virtual void UpdateVelocity();
    virtual void UpdateCollisionPosition();
    virtual void UpdateMovement();
    virtual void UpdateBillboardPosition();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void Draw();
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual Vec3 GetEffectOffset() {
        Vec3 offset;
        SetVec(&offset, 0, 0x4000, 0);
        return offset;
    }
    virtual void SetPosition(Vec3 *position) {
        mPos.x = position->x;
        mPos.y = position->y;
        mPos.z = position->z;
    }
    virtual void SetPosition(s32 posX, s32 posY, s32 posZ) {
        mPos.x = posX;
        mPos.y = posY;
        mPos.z = posZ;
    }
    virtual Vec3 *GetPosition() {
        return &mPos;
    }
    virtual void SetHeading(s32 heading) {
        mCharacterHeading = heading;
    }
    virtual s32 GetHeading() {
        return mCharacterHeading;
    }
    virtual s32 GetShapeExtent() {
        return MUL_FIXED12_ROUNDED_S64(mBodyRadius, mBodyRadiusScale);
    }
    virtual Vec3 *GetShapePosition() {
        return &mCollisionPos;
    }
    virtual Vec3 *GetShapeVelocity() {
        return &mCharacterVelocity;
    }
    virtual void OnCollide(CollCommon *other) {}
    virtual void ApplyHitArea(HitArea *area) {}
    virtual void RunTowardHitSource(HitArea *area, Character *source) {}
    virtual BOOL StartRiseAwayState(Character *target) {
        return FALSE;
    }
    virtual BOOL StopAndEnterState11() {
        return FALSE;
    }
    virtual BOOL RequestSpawnMapChange(s32 spawnId) {
        return FALSE;
    }
    virtual BOOL HoldInCatchState() {
        return FALSE;
    }
    virtual BOOL StopAndEnterDropWaitState() {
        return FALSE;
    }
    virtual BOOL EndStateHoldAndRemove(Character *character) {
        return FALSE;
    }
    virtual BOOL EndStateHold(Character *character) {
        return FALSE;
    }
    virtual BOOL TryStartPlayerLaunch(Character *target) {
        return FALSE;
    }
    virtual BOOL StopAndEnterFallHideState() {
        return FALSE;
    }
    virtual BOOL StartLaunchToward(Vec3 *goal) {
        return FALSE;
    }
    virtual s32 ReturnOneUnused() {
        return 1;
    }
    virtual void NopCharacter(s32 a) {}
    virtual void StartCaptureReaction() {}
    virtual void StopCaptureReaction(s32 captureResult) {}
    virtual s32 GetMemberIndex() {
        return mMemberIndex;
    }
    virtual void SetMemberIndex(s32 memberIndex) {
        mMemberIndex = memberIndex;
    }
    virtual Vec3 GetCellRectCorner(s32 index) {
        Vec3 zero;
        SetVec(&zero, 0, 0, 0);
        return zero;
    }
    virtual BOOL IsBusy() {
        return FALSE;
    }
    void ClearPaletteAnim();
    void SetDamageFlash(BOOL isOn);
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
    /* 3f1 */ u8 pad_3f1[3];
    /* 3f4 */ u32 mFacing;
    /* 3f8 */ s32 mAnimId;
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
    /* 460 */ u8 pad_460[0x4];
    /* 464 */ Control *mControl;
    /* 468 */ Control *mScriptControl;
    /* 46c */ s32 mTalkScriptId;
    /* 470 */ s32 mTalkMessageId;
    /* 474 */ ScriptThread *mScriptThread;
    /* 478 */ u16 mSpawnCharacterId;
    /* 47a */ u8 pad_47a[0x2];
    /* 47c */ PaletteAnim *mPaletteAnim;
};

void RefreshCharacterTouchable(Character *character);
void UpdateCharacterInView(Character *character);

s32 GetCharacterMoveX(Character *character);
s32 GetCharacterMoveY(Character *character);

BOOL SetCharacterObjDesc(Character *character, s32 descIndex);

static inline u16 MultiplyColors(s32 first, s32 second) {
    StartDivide((first & 31) * (second & 31), 31);
    EnumInt greenProduct = (EnumInt) (((first & 0x3e0) >> 5) * ((second & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    EnumInt blueProduct = (EnumInt) (((first & 0x7c00) >> 10) * ((second & 0x7c00) >> 10));
    s32 green = GetDivideQuotient();
    s32 blue = FX_DivS32(blueProduct, 31);
    return (blue << 10) | (red | green << 5);
}

s32 GetCharacterOutlinePalette(Character *character);

BOOL IsCharacterOnScreen(Character *character);
void SetCharacterHidden(Character *character, s32 hidden);
void SetCharacterScriptHidden(Character *character, s32 hidden);

void SetCondition4Effect(Character *character, BOOL enabled);

void SetCondition4EffectHold(Character *character, BOOL enabled);

// Facing modes: how many facing animations a sprite has.
#define FACING_MODE_NONE 0
#define FACING_MODE_EIGHT_WAY 1
#define FACING_MODE_SIX_WAY 2
#define FACING_MODE_FOUR_WAY 3
#define FACING_MODE_FOUR_WAY_FROM_PREV 4
#define FACING_MODE_TWO_WAY 5
#define FACING_MODE_SINGLE 6
s32 GetDirectionAnimIndex(u32 prevIndex, s32 heading, u32 directionMode);

s32 GetEightWayAnimIndex(s32 heading);
s32 GetFourWayAnimIndex(s32 heading);
s32 GetSixWayAnimIndex(s32 heading);
s32 GetFourWayAnimIndexFromPrev(u32 prevIndex, s32 heading);

void SetCondition8Effect(Character *character, BOOL enabled);

void SetCondition8EffectHold(Character *character, BOOL enabled);

void AllocBillboardDescTexture(Billboard *billboard, ObjDescEntry **entries, s32 count, BOOL streamed);

struct ObjDescName {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ char *mName;
};

BOOL LoadObjDescEntries(CachedDataFileRef *fileRef, const char *fileName, const ObjDescName *entryNames, s32 count,
                        ObjDescEntry **entries);
void TurnCharacterTowardHeading(Character *character, s32 targetHeading);
void SetCharacterTurnEnabled(Character *character, BOOL enabled);

BOOL LoadBillboardObjDescs(CachedDataFileRef *fileRef, Billboard *billboard, const char *fileName,
                           const ObjDescName *entryNames, s32 count, ObjDescEntry **entries, u8 streamed);

s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius);
s32 FindYakumono(CharacterMgr *mgr, u32 characterId);
s32 FindNpc(CharacterMgr *mgr, u32 characterId);
s32 SpawnNpc(CharacterMgr *mgr, u32 characterId, Vec3 *position);
Character *FindCharacter(CharacterMgr *mgr, u32 characterId);
s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Character *character);
Control *FindFreeControl(CharacterMgr *mgr);
Character *TakeFreeCharacter(CharacterMgr *mgr);
void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount);
void UnlinkCharacter(CharacterMgr *mgr, Character *character);
void AddFreeCharacter(CharacterMgr *mgr, Character *character);
void AddActiveCharacter(CharacterMgr *mgr, Character *character);
s32 GetCharacterControlScriptId(Character *character);
s32 SetCharacterAnim(Character *character, u32 facing, s32 force);
void SetCharacterAnimPaused(Character *character, s32 paused);
BOOL IsCharacterShownOnMap(Character *character);
void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId);
void RemoveActionControl(CharacterMgr *mgr, Character *character);
void RemoveAllActionControls(CharacterMgr *manager);
Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId);
void SetWaitControl(CharacterMgr *mgr, Character *character);
void SetRunCurveControl(CharacterMgr *mgr, Character *character, s32 heading, s32 endHeading, s32 curveDelay);
void SetRunPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetRunSpeedControl(CharacterMgr *mgr, Character *character, Vec3 *goal, s32 runSpeed);
void SetRunControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetWalkPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetWalkControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetTurnToCharacterControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetKeepTurnedControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetTurnControl(CharacterMgr *mgr, Character *character, s32 heading, s32 turnPerFrame);
void SetAllWaitControls(CharacterMgr *mgr, u32 flags);
void RemoveCharacterScript(CharacterMgr *manager, Character *character);
const u16 *GetToonTable();
s32 SpawnItemAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 SpawnYakumonoAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 SpawnPokemonAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 FindPokemonIndex(CharacterMgr *mgr, u32 characterId);
void ClearVec3Words(Vec3 *words);
