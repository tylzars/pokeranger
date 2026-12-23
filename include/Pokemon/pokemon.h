#pragma once

#include "types.h"
#include "Runtime/hsn_templates.h"
#include "Character/character_handle_struct.h"
#include "Character/character.h"
#include "Graphics/shadow_settings.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Effect/effect_handle.h"
#include "Effect/polygon_effect_set_ref.h"

// species ids (rows of the Pokemon table); rows that share a file stem get a word for what sets that one apart
#define SPECIES_LIZAADON_A 8
#define SPECIES_ONIDRILL 16
#define SPECIES_PIKACHU 19
#define SPECIES_PURIN 21
#define SPECIES_KONPAN 29
#define SPECIES_DIGDA 30
#define SPECIES_DAGTRIO 31
#define SPECIES_DODO 56
#define SPECIES_DODORIO 57
#define SPECIES_BETBETER 58
#define SPECIES_BETBETON 59
#define SPECIES_BUUBAA_FLANK 82
#define SPECIES_GYARADOS_D 89
#define SPECIES_LAPLACE 90
#define SPECIES_ARIADOS 109
#define SPECIES_HAGANEIL 119
#define SPECIES_MAGUMAGGU 124
#define SPECIES_MAGUKARUGO 125
#define SPECIES_RAIKOU_SERIES_OFF 136
#define SPECIES_RAIKOU_SERIES_ON 137
#define SPECIES_ENTEI_SPAWN_FLANKS 139
#define SPECIES_ENTEI_ORBIT 140
#define SPECIES_ENTEI_NO_ORBIT 141
#define SPECIES_SUIKUN_SPAWNER 142
#define SPECIES_SUIKUN_SPAWNED 143
#define SPECIES_KEMUSSO 159
#define SPECIES_KARASALIS 160
#define SPECIES_AGEHUNT 161
#define SPECIES_SUBAME 168
#define SPECIES_PERIPPER 171
#define SPECIES_TUTININ 178
#define SPECIES_ENECO 186
#define SPECIES_PLUSLE_PARTNER 191
#define SPECIES_MINUN_PARTNER 193
#define SPECIES_FRYGON 204
#define SPECIES_TIRUTARISU_PULSE_KIRI_OFF 206
#define SPECIES_TIRUTARISU_PULSE_KIRI_ON 207
#define SPECIES_BOOMANDA 219
#define SPECIES_REGIROCK 223
#define SPECIES_REGICE 224
#define SPECIES_REGISTEEL 225
#define SPECIES_RAYQUAZA 228
#define SPECIES_DEOXYS_N 229
#define SPECIES_DEOXYS_A_TO_N 230
#define SPECIES_DEOXYS_A_OUT_OF_PLAY 231
#define SPECIES_DEOXYS_D_TO_N 232
#define SPECIES_DEOXYS_D_OUT_OF_PLAY 233
#define SPECIES_DEOXYS_S_TO_N 234
#define SPECIES_DEOXYS_S_OUT_OF_PLAY 235
// species numbers (the number a species has for its name and picture)
#define SPECIES_NO_LIZAADON 6
#define SPECIES_NO_DIGDA 28
#define SPECIES_NO_DAGTRIO 29
#define SPECIES_NO_BETBETER 55
#define SPECIES_NO_BETBETON 56
#define SPECIES_NO_HITODEMAN 72
#define SPECIES_NO_STARMIE 73
#define SPECIES_NO_GYARADOS_F 82
#define SPECIES_NO_HAGANEIL 112
#define SPECIES_NO_MAGUMAGGU 117
#define SPECIES_NO_MAGUKARUGO 118
#define SPECIES_NO_RAIKOU 129
#define SPECIES_NO_ENTEI 130
#define SPECIES_NO_SUIKUN 131
#define SPECIES_NO_BANGIRASU 134
#define SPECIES_NO_PLUSLE 179
#define SPECIES_NO_MINUN 180
#define SPECIES_NO_BOOMANDA 203
#define SPECIES_NO_REGIROCK 207
#define SPECIES_NO_REGICE 208
#define SPECIES_NO_REGISTEEL 209
#define SPECIES_NO_KYOGRE 210
#define SPECIES_NO_GROUDON 211
#define SPECIES_NO_RAYQUAZA 212
#define SPECIES_NO_DEOXYS_N 213
#define SPECIES_UTSUDON 47
#define SPECIES_UTSUBOT 48
#define SPECIES_KABIGON 96
#define SPECIES_BANEBOO 203
class Pokemon;

void SetPokemonSpecies(Pokemon *pokemon, s32 species);
void DrawPokemonTrailImage(Pokemon *pokemon, s32 framesAgo, s32 alpha);

class Character;
class Map;
struct PokemonSpawnParams;

extern HSN::ObjLink<Pokemon> *gFirstPokemonLink;
extern HSN::ObjLink<Pokemon> *gLastPokemonLink;

extern s32 gPokemonLinkCount;

struct SaveData;
struct PokemonSpawnParams;
struct CaptureLine;
struct PokemonRecord;

class CaptureRequest;
class Pokemon;
struct Yakumono;
struct SegmentChain;

struct PokemonList {
    PokemonList(Pokemon *first)
        : mFirst(first), mUnk_04(0), mUpdateCount(0), mDiscLatch(0), mDiscHoldTimer(0), mPrevMemberCount(0),
          mLastStaggerNumber(0), mOddStaggerCount(0), mEvenStaggerCount(0) {}
    ~PokemonList();

    Pokemon *GetFirstMapPokemon();

    /* 0x00 */ Pokemon *mFirst;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUpdateCount;
    /* 0x0c */ u8 mDiscLatch;
    /* 0x0d */ u8 mUnk_0d[0x3];
    /* 0x10 */ s32 mDiscHoldTimer;
    /* 0x14 */ u32 mPrevMemberCount;
    /* 0x18 */ s32 mLastStaggerNumber;
    /* 0x1c */ s32 mOddStaggerCount;
    /* 0x20 */ s32 mEvenStaggerCount;
};

// Pokemon::mPokemonFlags
#define POKEMON_FLAG_CONDITION2 2
#define POKEMON_FLAG_CONDITION4 4
#define POKEMON_FLAG_CONDITION8 8
#define POKEMON_FLAG_CAPTURE_BLOCKED 0x10
#define POKEMON_FLAG_HIDDEN_WAIT 0x20
#define POKEMON_FLAG_REVEAL_FALL 0x40
#define POKEMON_FLAG_REVEAL_FALL_ATTACK 0x80
#define POKEMON_FLAG_RUN_TO_PLAYER 0x100
#define POKEMON_FLAG_HIDDEN_OUT_OF_PLAY 0x200
#define POKEMON_FLAG_HIDING 0x400
// Values of Pokemon::mState.
#define POKEMON_STATE_INITIAL 0
#define POKEMON_STATE_STEERED 1
#define POKEMON_STATE_DECIDE 2
#define POKEMON_STATE_MOVE 3
#define POKEMON_STATE_GROUND_REST 4
#define POKEMON_STATE_AIR_REST 5
#define POKEMON_STATE_UNREACTING_GROUND_REST 6
#define POKEMON_STATE_UNREACTING_AIR_REST 7
#define POKEMON_STATE_RECORD_EFFECT 8
#define POKEMON_STATE_KEPT_RECORD_EFFECT 9
#define POKEMON_STATE_TURN_TO_FOCUS 10
#define POKEMON_STATE_MOVE_ATTACK 11
#define POKEMON_STATE_SMOKE_EFFECT 12
#define POKEMON_STATE_WEIGHTED_SMOKE_EFFECT 13
#define POKEMON_STATE_POLYGON_EFFECT 14
#define POKEMON_STATE_FALL 15
#define POKEMON_STATE_JUMP 17
#define POKEMON_STATE_JUMP_AHEAD 18
#define POKEMON_STATE_PEEK_OUT 19
#define POKEMON_STATE_PEEK_DELAY 20
#define POKEMON_STATE_HIDDEN_WAIT 21
#define POKEMON_STATE_CHASE 22
#define POKEMON_STATE_RUN_TO_TARGET 23
#define POKEMON_STATE_RUN_PAST 24
#define POKEMON_STATE_RETREAT 25
#define POKEMON_STATE_RUN_HALFWAY 26
#define POKEMON_STATE_FADE_MOVE 27
#define POKEMON_STATE_REMOVE_FOLLOWER 28
#define POKEMON_STATE_RETURN_HOME 29
#define POKEMON_STATE_FOLLOW_LEADER 30
#define POKEMON_STATE_FADE_OUT 31
#define POKEMON_STATE_BLOCK_CAPTURE 32
#define POKEMON_STATE_GROW 33
#define POKEMON_STATE_ATTACK 34
#define POKEMON_STATE_ACTION_EFFECT 35
#define POKEMON_STATE_RUN_AHEAD 36
#define POKEMON_STATE_STREAM_SOUND 37
#define POKEMON_STATE_REACTING_STREAM_SOUND 38
#define POKEMON_STATE_AHEAD_EFFECT 39
#define POKEMON_STATE_SPAWN 40
#define POKEMON_STATE_BECOME_YAKUMONO 41
#define POKEMON_STATE_WARP 43
#define POKEMON_STATE_SINK 44
#define POKEMON_STATE_EMERGE 45
#define POKEMON_STATE_LEAP_OUT 46
#define POKEMON_STATE_PULSE_KIRI_ON 47
#define POKEMON_STATE_PULSE_KIRI_OFF 48
#define POKEMON_STATE_TURNING_EFFECT 49
#define POKEMON_STATE_RANDOM_TARGET_MOVE 50
#define POKEMON_STATE_LANDING 51
#define POKEMON_STATE_SPAWN_PAIR 52
#define POKEMON_STATE_CIRCLING 53
#define POKEMON_STATE_HIDDEN_RUN 54
#define POKEMON_STATE_TRANSFORM 55
#define POKEMON_STATE_OUT_AND_BACK 56
#define POKEMON_STATE_HOP_THEN_RUN 57
#define POKEMON_STATE_HOP_BACK 58
#define POKEMON_STATE_ORBITING_EFFECT 62
#define POKEMON_STATE_CONDITION_WAIT 66
#define POKEMON_STATE_FLOAT 67
#define POKEMON_STATE_KNOCKBACK 68
#define POKEMON_STATE_PAUSED 69
#define POKEMON_STATE_PUSH_SPIN 70
#define POKEMON_STATE_HIT_BOUNCE 71
#define POKEMON_STATE_LOOK_AROUND 73
#define POKEMON_STATE_HELD 74
#define POKEMON_STATE_FOLLOWER_TARGET 75
#define POKEMON_STATE_LAUNCH_PLAYER 76
#define POKEMON_STATE_RUN_TO_PLAYER 77
#define POKEMON_STATE_RISE_AWAY 78
#define POKEMON_STATE_JUMP_SPIN 79
#define POKEMON_STATE_APPROACH 80
#define POKEMON_STATE_FORCED_LEAVE 81
#define POKEMON_STATE_HOP_THEN_REMOVE 82
#define POKEMON_STATE_RUN_TO_VIEW_EDGE 83
#define POKEMON_STATE_JUMP_THEN_RUN_OFF 84
#define POKEMON_STATE_VIEW_EDGE_GROUND_REST 85
#define POKEMON_STATE_VIEW_EDGE_AIR_REST 86
#define POKEMON_STATE_SHAKE 87
#define POKEMON_STATE_DROP_SHAKE 88
#define POKEMON_STATE_SPIN 89
#define POKEMON_STATE_HIT_SPIN 90
#define POKEMON_STATE_LEAVE 91
#define POKEMON_STATE_CAPTURED 92
#define POKEMON_STATE_SHRINK_RING 93
#define POKEMON_STATE_NEW_SPECIES 94
#define POKEMON_STATE_RANDOM_EFFECT 95
#define POKEMON_STATE_START_EFFECT_SERIES 96
#define POKEMON_STATE_SPAWN_FLANKS 97
#define POKEMON_STATE_AIMED_EFFECT 98
#define POKEMON_STATE_FLY_AWAY 100
#define POKEMON_STATE_MOVE_TO_POINT 101
#define POKEMON_STATE_CARRY_AWAY 102
#define POKEMON_STATE_DELIVER 103
#define POKEMON_STATE_CHASE_LINE_TAIL 104
#define POKEMON_STATE_CIRCLE_POINT 105
#define POKEMON_STATE_ATTACK_ANIM_HOLD 108
#define POKEMON_STATE_ASSIST_CENTER_EFFECT 109
#define POKEMON_STATE_LEAVE_CENTER_EFFECT 110
#define POKEMON_STATE_HEAL 111
#define POKEMON_STATE_HP_TO_LINE_TYPE 112
#define POKEMON_STATE_HOLD_OTHERS 113
#define POKEMON_STATE_ANIM_THEN_REST 114
#define POKEMON_STATE_OUT_OF_PLAY 115
// Pokemon::mKind values
#define POKEMON_KIND_FIELD 0
#define POKEMON_KIND_FOLLOWER 1
#define POKEMON_KIND_CAPTURE 2
#define POKEMON_KIND_ASSIST 3
// Pokemon::mMoveKind values
#define POKEMON_MOVE_KIND_STEADY_HEIGHT 2
#define POKEMON_MOVE_KIND_PLAIN 4
#define POKEMON_MOVE_KIND_SLOWING 5
#define POKEMON_MOVE_KIND_HIGH_JUMP 8
#define POKEMON_MOVE_KIND_HIDE_WHILE_MOVING 9
#define POKEMON_MOVE_KIND_WARP 10
#define POKEMON_MOVE_KIND_TRAIL_EFFECT 11
#define POKEMON_MOVE_KIND_WEAVE 12
#define POKEMON_MOVE_KIND_ZIGZAG 13
#define POKEMON_MOVE_KIND_SWERVE 14
#define POKEMON_MOVE_KIND_RISE_AND_FALL 16
#define POKEMON_MOVE_KIND_WEAVE_FLY 18
#define POKEMON_MOVE_KIND_HOVER 20
#define POKEMON_MOVE_KIND_GLIDE 21
#define POKEMON_MOVE_KIND_SLOPE 22
#define POKEMON_MOVE_KIND_ZIGZAG_FLY 23
#define POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT 24
#define POKEMON_MOVE_KIND_ABILITY_ANIM 26
#define POKEMON_MOVE_KIND_HIDDEN_NO_SHADOW 28
#define POKEMON_MOVE_KIND_LEAP_OUT 30
#define POKEMON_MOVE_KIND_FIELD_STAY_PUT 32
#define POKEMON_MOVE_KIND_HARMFUL_BODY 34
#define POKEMON_MOVE_KIND_STAY_PUT 35
#define POKEMON_MOVE_KIND_RANDOM_BOB 37
// Pokemon sight and capture action values
#define POKEMON_ACTION_RECORD_EFFECT 32
#define POKEMON_ACTION_RETURN_HOME 33
#define POKEMON_ACTION_PEEK_DELAY 34
#define POKEMON_ACTION_LANDING 35
#define POKEMON_ACTION_SMOKE_EFFECT 36
#define POKEMON_ACTION_FOLLOWER_TARGET 37
#define POKEMON_ACTION_RUN_TO_PLAYER 38
#define POKEMON_ACTION_LAUNCH_PLAYER 39
#define POKEMON_ACTION_RANDOM_TARGET_MOVE 40
#define POKEMON_ACTION_RUN_TO_TARGET 41
#define POKEMON_ACTION_JUMP_RUN_OFF_EFFECT 42
#define POKEMON_ACTION_JUMP_RUN_OFF 43
#define POKEMON_ACTION_RETREAT_EFFECT 44
#define POKEMON_ACTION_RETREAT 45
#define POKEMON_ACTION_CHASE 46
#define POKEMON_ACTION_CHASE_TO_EFFECT 47
#define POKEMON_ACTION_OVERSHOOT 48
#define POKEMON_ACTION_RUN_PAST 49
#define POKEMON_ACTION_REMOVE_FOLLOWER 50
#define POKEMON_ACTION_JUMP 51
#define POKEMON_ACTION_GROW 52
#define POKEMON_ACTION_STRETCH_GROW 53
#define POKEMON_ACTION_WEIGHTED_SMOKE_EFFECT 54
#define POKEMON_ACTION_FADE_MOVE 55
#define POKEMON_ACTION_SPAWN_PAIR 56
#define POKEMON_ACTION_BLOCK_CAPTURE 57
#define POKEMON_ACTION_SHAKE 58
#define POKEMON_ACTION_HIDDEN_RUN 59
#define POKEMON_ACTION_WARP 60
#define POKEMON_ACTION_STREAM_SOUND 61
#define POKEMON_ACTION_REACT_TO_OTHER 62
#define POKEMON_ACTION_POLYGON_EFFECT 63
#define POKEMON_ACTION_TIMED_REST 64
#define POKEMON_ACTION_OUT_AND_BACK 65
#define POKEMON_ACTION_TURNING_EFFECT 66
// Pokemon idle action values
#define POKEMON_IDLE_ACTION_RECORD_EFFECT 1
#define POKEMON_IDLE_ACTION_RECORD_EFFECT_HEADING_IN_VIEW 2
#define POKEMON_IDLE_ACTION_RECORD_EFFECT_OR_TURN 3
#define POKEMON_IDLE_ACTION_RETURN_HOME 4
#define POKEMON_IDLE_ACTION_PEEK_OUT 5
#define POKEMON_IDLE_ACTION_LANDING 6
#define POKEMON_IDLE_ACTION_SMOKE_EFFECT 7
#define POKEMON_IDLE_ACTION_FADE 8
#define POKEMON_IDLE_ACTION_ACTION_EFFECT 9
#define POKEMON_IDLE_ACTION_SPAWN 10
#define POKEMON_IDLE_ACTION_BLOCK_CAPTURE 11
#define POKEMON_IDLE_ACTION_STREAM_SOUND 12
#define POKEMON_IDLE_ACTION_REACTING_STREAM_SOUND 13
#define POKEMON_IDLE_ACTION_TARGET_OTHER 14
#define POKEMON_IDLE_ACTION_SPAWN_PAIR 15
#define POKEMON_IDLE_ACTION_CIRCLING 16
#define POKEMON_IDLE_ACTION_HIDDEN_RUN 17
#define POKEMON_IDLE_ACTION_ATTACK 18
#define POKEMON_IDLE_ACTION_LEAP_OUT 19
#define POKEMON_IDLE_ACTION_AHEAD_EFFECT 20
#define POKEMON_IDLE_ACTION_SHAKE 21
#define POKEMON_IDLE_ACTION_MOVE_ATTACK 22
#define POKEMON_IDLE_ACTION_WEIGHTED_SMOKE_EFFECT 23
#define POKEMON_IDLE_ACTION_WARP 24
#define POKEMON_IDLE_ACTION_POLYGON_EFFECT 25
#define POKEMON_IDLE_ACTION_TIMED_REST 26
#define POKEMON_IDLE_ACTION_RUN 27
#define POKEMON_IDLE_ACTION_CIRCLE_POINT 28
#define POKEMON_IDLE_ACTION_DROP_SHAKE 29
#define POKEMON_IDLE_ACTION_SINK_OR_EMERGE 30
// mAnimation values of a Pokemon
#define POKEMON_ANIM_STAND 0
#define POKEMON_ANIM_WALK 1
#define POKEMON_ANIM_RUN 2
#define POKEMON_ANIM_ATTACK1 3
#define POKEMON_ANIM_ATTACK2 4
#define POKEMON_ANIM_ABILITY 5
#define POKEMON_ANIM_STAND_WALK 6
#define POKEMON_ANIM_WALK_STAND 7
#define POKEMON_ANIM_STAND_ATTACK1 8
#define POKEMON_ANIM_ATTACK1_STAND 9
#define POKEMON_ANIM_STAND_ABILITY 10
#define POKEMON_ANIM_ABILITY_STAND 11
#define POKEMON_ANIM_HOVER 12
#define POKEMON_ANIM_FLY 13
#define POKEMON_ANIM_FLY_STAND 14
#define POKEMON_ANIM_STAND_FLY 15
class Pokemon : public Character, public HSN::ObjLink<Pokemon> {
public:
    static void operator delete(void *block) {}
    Pokemon(PokemonSpawnParams *spawn, Map *map);
    virtual ~Pokemon();
    virtual void OnCollide(CollCommon *other);
    virtual s32 GetCharacterKind();
    virtual s32 GetCharacterId();
    virtual BOOL HasFinishedApproachAction();
    virtual BOOL StartForcedLeave();
    virtual u32 GetLineType();
    virtual void UpdateCurrentState();
    virtual void EnterOutOfPlayState();
    virtual BOOL IsHidden();
    virtual void DrawCharacter();
    virtual Vec3 GetEffectOffset();
    virtual void ApplyHitArea(HitArea *area);
    virtual BOOL TryStartPlayerLaunch(Character *target);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 damageKind);
    virtual s32 GetSpeciesId();
    virtual s32 GetNoInKind();
    virtual s32 GetSpawnId();
    virtual s32 GetSpawnMapId();
    virtual s32 GetNameNo();
    virtual s32 GetCharacterPartyIndex();
    virtual u32 GetWazaKind();
    virtual s32 GetWazaLevel();
    virtual BOOL StartApproach(Character *target, s32 slotIndex);
    virtual BOOL HasFinishedApproach();
    virtual BOOL CancelApproach();
    virtual BOOL StartApproachAction();
    virtual BOOL IsActionPending();
    virtual BOOL StartForcedLeaveWithEffect();
    virtual BOOL HasFinishedForcedLeave();
    virtual BOOL ShouldDoFieldAction(Character *target);
    virtual s32 GetLineTypeValue();
    virtual s32 GetLineTypeExtraValue();
    virtual BOOL IsCaptured();
    virtual void GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale);
    virtual void LeaveOutOfPlayState();
    virtual BOOL IsHiddenOutOfPlay();
    virtual BOOL HasMapIcon();
    virtual void StartMoveToPointState(Vec3 *position, s32 callCount);
    virtual BOOL IsMovingToPoint();
    virtual void SetRecordEffectState();
    virtual void SetState106();
    virtual void SetState107();
    virtual void SetCarryAwayState(Character *object);
    virtual void SetDeliverState(Character *object, Vec3 *position);
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual void RunTowardHitSource(HitArea *area, Character *source);
    virtual BOOL StartRiseAwayState(Character *target);
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual ObjDescEntry **GetObjDescs();
    virtual void SetHeading(s32 heading);
    virtual s32 GetHeading();
    virtual void UpdateMovement();
    virtual BOOL CanCollideWithPlayer();
    virtual s32 GetShapeScale();
    virtual void UpdateTouchArea();

    /* 48c */ PokemonList *mList;
    /* 490 */ Pokemon *mNext;
    /* 494 */ Pokemon *mPrev;
    /* 498 */ struct SegmentChain *mSegmentChain;
    /* 49c */ s32 mSpecies;
    /* 4a0 */ u32 mKind;
    /* 4a4 */ s32 mMoveKind;
    /* 4a8 */ u32 mPokemonFlags;
    /* 4ac */ s16 mSpawnId;
    /* 4ae */ s16 mSpawnMapId;
    /* 4b0 */ u8 mPartyIndex;
    /* 4b1 */ u8 pad_4b1[0x3];
    /* 4b4 */ s32 mStaggerNumber;
    /* 4b8 */ struct PokemonRecord *mRecord;
    /* 4bc */ ObjDescEntry *mStandDesc;
    /* 4c0 */ u8 mWalkRunDescs[0x8];
    /* 4c8 */ s32 mAttack1Desc;
    /* 4cc */ s32 mAttack2Desc;
    /* 4d0 */ s32 mAbilityDesc;
    /* 4d4 */ s32 mStandWalkDesc;
    /* 4d8 */ s32 mWalkStandDesc;
    /* 4dc */ s32 mStandAttack1Desc;
    /* 4e0 */ s32 mAttack1StandDesc;
    /* 4e4 */ s32 mStandAbilityDesc;
    /* 4e8 */ s32 mAbilityStandDesc;
    /* 4ec */ s32 mHoverDesc;
    /* 4f0 */ u8 mFlyDesc[0x4];
    /* 4f4 */ s32 mFlyStandDesc;
    /* 4f8 */ s32 mStandFlyDesc;
    /* 4fc */ MapFgmHandle mFgmHandle[1];
    /* 51c */ u8 mStreamSoundOwner;
    /* 51d */ u8 pad_51d[0x3];
    /* 520 */ Shadow mShadow;
    /* 554 */ EffectHandle mClipEffect;
    /* 55c */ EffectHandle mGroundEffect;
    /* 564 */ EffectHandle mRecordEffect;
    /* 56c */ EffectHandle mStateEffect;
    /* 574 */ EffectHandle mOrbitEffects[15];
    /* 5ec */ s32 mOrbitAngle;
    /* 5f0 */ u8 mOrbitEffectCount;
    /* 5f1 */ u8 pad_5f1[0x3];
    /* 5f4 */ s32 mSpawnHeading;
    /* 5f8 */ Vec3 mHomePosition;
    /* 604 */ s32 mBaseFallAccel;
    /* 608 */ CharacterHandle mOtherObject;
    /* 610 */ PolygonEffectRef mPolygonEffect;
    /* 618 */ u16 mState;
    /* 61a */ u16 mStep;
    /* 61c */ u16 mStateTimer;
    /* 61e */ s16 mStateCounter;
    /* 620 */ u8 mUpdateFrames;
    /* 621 */ u8 mUnk_621;
    /* 622 */ u8 mFacesPlayer;
    /* 623 */ u8 mFlying;
    /* 624 */ u8 mUsesFlyingCollision;
    /* 625 */ u8 mHidesWhileMoving;
    /* 626 */ u8 mCanHide;
    /* 627 */ u8 mHitWall;
    /* 628 */ u8 mCapturable;
    /* 629 */ u8 mFootstepsEnabled;
    /* 62a */ u8 mGrown;
    /* 62b */ u8 mToonShaded;
    /* 62c */ u8 mAfterimageSpacing;
    /* 62d */ u8 pad_62d;
    /* 62e */ s16 mRingScale;
    /* 630 */ u16 mHiddenInObjectTimer;
    /* 632 */ u8 mHiddenInObject;
    /* 633 */ u8 mTransformed;
    /* 634 */ u8 mShrinkRingVisible;
    /* 635 */ u8 mCaptured;
    /* 636 */ u8 mCaptureStarted;
    /* 637 */ u8 mCaptureRingVisible;
    /* 638 */ u8 mCaptureSucceeded;
    /* 639 */ u8 mCaptureOrder;
    /* 63a */ u16 mCaptureFrames;
    /* 63c */ u8 mLoopFlashPending;
    /* 63d */ u8 mCaptureCount;
    /* 63e */ u8 mCaptureCountNeeded;
    /* 63f */ u8 mCaptureRoll;
    /* 640 */ u8 mLineHitReaction;
    /* 641 */ u8 mApproachCancelled;
    /* 642 */ u8 mApproachFinished;
    /* 643 */ u8 mApproachActionRequested;
    /* 644 */ u8 mApproachActionDone;
    /* 645 */ u8 mApproachSlotIndex;
    /* 646 */ u8 pad_646[0x2];
    /* 648 */ CharacterHandle mApproachTarget;
    /* 650 */ u8 mForcedLeaveFinished;
    /* 651 */ u8 mRemoveAfterLeave;
    /* 652 */ u8 mRunning;
    /* 653 */ u8 mTargetSet;
    /* 654 */ u8 mTurnOnly;
    /* 655 */ u8 mNoticedPlayer;
    /* 656 */ u8 mUnk_656;
    /* 657 */ u8 mUnk_657;
    /* 658 */ u8 mSlowed;
    /* 659 */ u8 mUnk_659;
    /* 65a */ u8 mUnk_65a;
    /* 65b */ u8 mLeadsGroup;
    /* 65c */ u8 mClaimed;
    /* 65d */ u8 mHidden;
    /* 65e */ u8 mHitsLineAnywhere;
    /* 65f */ u8 mUnk_65f;
    /* 660 */ u8 mCaptureFinished;
    /* 661 */ u8 mFollowSettled;
    /* 662 */ u8 mFollowsAtSide;
    /* 663 */ u8 mFollowPointPicked;
    /* 664 */ u8 mUnk_664;
    /* 665 */ u8 mHiddenByTerrain;
    /* 666 */ u8 mSpawnsEffect7a;
    /* 667 */ u8 mJumpStreamSoundEnabled;
    /* 668 */ u8 mLineHitIgnored;
    /* 669 */ u8 mChaseEndsInEffect;
    /* 66a */ u8 mIgnoresHits;
    /* 66b */ u8 mIgnoresHomeArea;
    /* 66c */ u8 mGrowsByStretching;
    /* 66d */ u8 mLeaveRequested;
    /* 66e */ u8 mViewWarpDisabled;
    /* 66f */ u8 mStopFollowingRequested;
    /* 670 */ u8 mRepeatsEffect;
    /* 671 */ u8 mHoldRest;
    /* 672 */ u8 mSpawnsRemaining;
    /* 673 */ u8 mEffectStrength;
    /* 674 */ u8 mSmoothTurnTimer;
    /* 675 */ u8 mSightedLineEnd;
    /* 676 */ u8 mState69HitIgnoreTimer;
    /* 677 */ u8 mHopHitIgnoreTimer;
    /* 678 */ u8 mRestOverrideState;
    /* 679 */ u8 mRepeatRemaining;
    /* 67a */ u8 mNoticeEffectTimer;
    /* 67b */ u8 pad_67b;
    /* 67c */ u16 mIdleActionTimer;
    /* 67e */ u16 mConditionTimer;
    /* 680 */ u16 mActionEffectTimer;
    /* 682 */ u16 mNoActionTimer;
    /* 684 */ u16 mGroupTurnBlockTimer;
    /* 686 */ u16 mTimeLimitTimer;
    /* 688 */ Vec3 mTarget;
    /* 694 */ Vec3 mFollowPoint;
    /* 6a0 */ s32 mAttackStrength;
    /* 6a4 */ Vec3 mAttackDirection;
    /* 6b0 */ Vec3 mHitVelocity;
    /* 6bc */ s32 mHeading;
    /* 6c0 */ s32 mTurnHeading;
    /* 6c4 */ s32 mTargetHeight;
    /* 6c8 */ s32 mVelocityY;
    /* 6cc */ s32 mFallAccel;
    /* 6d0 */ u8 mMoveStarting;
    /* 6d1 */ u8 mReachedTargetHeading;
    /* 6d2 */ u8 mNearTarget;
    /* 6d3 */ u8 mSteersToTarget;
    /* 6d4 */ u8 mNeedsHeightToArrive;
    /* 6d5 */ u8 pad_6d5;
    /* 6d6 */ s16 mRetargetTimer;
    /* 6d8 */ s16 mTurnInPlaceTimer;
    /* 6da */ s16 mMoveEffectFrames;
    /* 6dc */ s32 mTargetHeading;
    /* 6e0 */ s32 mFacingHoldTimer;
    /* 6e4 */ s32 mMoveValues[2];
    /* 6ec */ s32 mEffectHeading;
    /* 6f0 */ s16 mSpeciesTimer;
    /* 6f2 */ u8 mPrevEffectChoice;
    /* 6f3 */ u8 mSpeciesTimerExpired;
    /* 6f4 */ u8 mUsesSpawnHeading;
    /* 6f5 */ u8 mFootstepShakeDisabled;
    /* 6f6 */ u8 mFootstepShakeFrames;
    /* 6f7 */ u8 pad_6f7;
    /* 6f8 */ s32 mMoveToSpeed;
    /* 6fc */ s32 mBobAngle;
    /* 700 */ s32 mBobHeight;
    /* 704 */ u16 mEffectSeriesInterval;
    /* 706 */ u16 mEffectSeriesTimer;
    /* 708 */ u16 mUnk_708;
    /* 70a */ u16 mTargetCountExperienceBonus;
    /* 70c */ u16 mSurplusExperienceBonus;
    /* 70e */ u8 pad_70e[0x2];
    /* 710 */ s32 mStateValue;
    /* 714 */ s32 mStateExtraValue;
    /* 718 */ s32 mLineLoopCount;
    /* 71c */ s32 mTotalLoopCount;
    /* 720 */ s32 mBestLineLoopCount;
    /* 724 */ s32 mUncapturedFrames;
    /* 728 */ s32 mExtraLoopCount;
    /* 72c */ s32 mJointCaptureCount;
    /* 730 */ u8 mHistoryIndex;
    /* 731 */ u8 pad_731[0x3];
    /* 734 */ Vec3 mPositionHistory[41];

    void UpdateCenterEffectState(Vec3 *velocity);
    void UpdateAttackAnimHoldState(Vec3 *velocity);
    void UpdateState107(Vec3 *velocity);
    void UpdateState106(Vec3 *velocity);
    s32 GetCircleRadius();
    s32 GetCirclingHeading();
    void UpdateCirclePointState(Vec3 *velocity);
    void UpdateChaseLineTailState(Vec3 *velocity);
    void UpdateDeliverState(Vec3 *velocity);
    void UpdateCarryAwayState(Vec3 *velocity);
    void UpdateWarpState(Vec3 *velocity);
    void UpdateFadeOutState(Vec3 *velocity);
    void UpdateFlyAwayState(Vec3 *velocity);
    void ReleasePokemonYakumonoAbility(Yakumono *yakumono);
    Vec3 InitPokemonYakumonoAbility(Yakumono *yakumono);
    Pokemon *GetNextMapPokemon();
    BOOL IsClaimed();
    void UpdateFollowerTargetState(Vec3 *velocity);
    void UpdateState42(Vec3 *velocity);
    void UpdateBecomeYakumonoState(Vec3 *velocity);
    void UpdateSpawnState(Vec3 *velocity);
    void UpdatePolygonEffectState(Vec3 *velocity);
    void UpdateAheadEffectState(Vec3 *velocity);
    void UpdateStreamSoundState(Vec3 *velocity);
    void UpdateRunAheadState(Vec3 *velocity);
    void UpdateActionEffectState(Vec3 *velocity);
    void UpdateAttackState(Vec3 *velocity);
    void UpdateShrinkBack();
    s32 GetNextGrowSize(s32 size);
    s32 GetGrowStepSize(s32 step);
    void UpdateGrowState(Vec3 *velocity);
    void UpdateBlockCaptureState(Vec3 *velocity);
    Pokemon *StateFindNearestFollower();
    void UpdateLandingState(Vec3 *velocity);
    void UpdateFadeMoveState(Vec3 *velocity);
    void UpdateLeapOutState(Vec3 *velocity);
    void UpdateEmergeState(Vec3 *velocity);
    void UpdateSinkState(Vec3 *velocity);
    void UpdatePeekDelayState(Vec3 *velocity);
    void UpdatePeekOutState(Vec3 *velocity);
    void UpdateJumpThenRunOffState(Vec3 *velocity);
    void UpdateRiseAwayState(Vec3 *velocity);
    void UpdateRunToPlayerState(Vec3 *velocity);
    void UpdateLaunchPlayerState(Vec3 *velocity);
    void UpdateJumpSpinState(Vec3 *velocity);
    void UpdateRemoveFollowerState(Vec3 *velocity);
    void UpdateGroupLeadership();
    void UpdateFollowLeaderState(Vec3 *velocity);
    void UpdateReturnHomeState(Vec3 *velocity);
    void UpdateRunHalfwayState(Vec3 *step);
    void UpdateRetreatState(Vec3 *move);
    void UpdateRunPastState(Vec3 *move);
    void UpdateRunToTargetState(Vec3 *move);
    void UpdateChaseState(Vec3 *move);
    void UpdateHeldState(Vec3 *move);
    void UpdateLookAroundState(Vec3 *move);
    void UpdateState72(Vec3 *move);
    void UpdateHitBounceState(Vec3 *move);
    void UpdatePushSpinState(Vec3 *move);
    void UpdatePausedState(Vec3 *move);
    void UpdateKnockbackState(Vec3 *move);
    void UpdateFloatState(Vec3 *move);
    void UpdateConditionWaitState(Vec3 *move);
    void UpdateState65(Vec3 *move);
    void UpdateState64(Vec3 *move);
    void UpdateShrinkRingState(Vec3 *velocity);
    void UpdateLeaveState(Vec3 *velocity);
    void UpdateSpinState(Vec3 *velocity);
    void UpdateHopState(Vec3 *velocity);
    void UpdateForcedLeaveState(Vec3 *velocity);
    BOOL FindSidePointNearPlayer(Vec3 *point, s32 flags);
    void PickApproachPoint();
    void UpdateApproachState(Vec3 *velocity);
    void UpdateHiddenWaitState(Vec3 *velocity);
    void UpdateJumpState(Vec3 *velocity);
    void UpdateFallState(Vec3 *velocity);
    void UpdateTurnToFocusState(Vec3 *velocity);
    void UpdateRecordEffectState(Vec3 *move);
    void UpdateAirRestState(Vec3 *move);
    BOOL TryStartRestAction();
    BOOL ShouldEndRest();
    void UpdateGroundRestState(Vec3 *move);
    void UpdateOvershootTargetAndClearCount();
    void AdvanceMoveState(Vec3 *move);
    u16 AdvancePlainMove(Vec3 *move, s32 speed);
    u16 AdvanceSteadyHeightMove(Vec3 *move, s32 speed);
    s32 NextBobOffset(s32 speed);
    s32 AdvanceBobMove(Vec3 *move, s32 speed);
    s32 AdvanceHoverMove(Vec3 *move, s32 speed);
    s32 AdvanceRiseAndFallMove(Vec3 *move, s32 speed);
    u16 AdvanceSlopeMove(Vec3 *move, s32 speed);
    u16 AdvanceGlideMove(Vec3 *move, s32 speed);
    u16 AdvanceZigzagMove(Vec3 *move, s32 speed);
    u16 AdvanceWeaveMove(Vec3 *move, s32 speed);
    u16 AdvanceFacingMove(Vec3 *move, s32 speed);
    u16 AdvanceSwerveMove(Vec3 *move, s32 speed);
    u16 AdvanceSlowingMove(Vec3 *move, s32 speed);
    u16 AdvanceJumpMove(Vec3 *move, s32 speed);
    u16 AdvanceWalkMove(Vec3 *move, s32 speed);
    void UpdateMoveEffect();
    void SetMoveAttackAnim();
    BOOL DecrementRetargetTimer();
    BOOL TryHoldOrEnterRest();
    BOOL TryNearSightAction();
    BOOL TryAnyRangeSightAction();
    BOOL TryUrgentSightAction();
    BOOL TryReactToFollower();
    BOOL TryFieldReaction(BOOL turnToPlayer);
    BOOL TryTargetSightAction(s32 distance, Vec3 *targetPos, s32 angle);
    BOOL TryUrgentTargetSightAction(Vec3 *targetPos);
    BOOL TryCloseReaction(s32 distance);
    BOOL TryTimedReaction(Vec3 *targetPos);
    BOOL TryReactToOtherInSight();
    BOOL TryGroupReaction();
    BOOL TryCaptureReaction(BOOL turnToPlayer);
    BOOL TryFollowerFollow(BOOL turnToPlayer);
    BOOL TryReact(BOOL turnToPlayer);
    s32 PickFieldIdleState();
    void PickRecordEffectState(u16 *state);
    void NopPickIdleState();
    u16 PickCaptureIdleState();
    void UpdateAlphaFadeOutIn();
    void UpdateActionEffect(Vec3 *velocity);
    void UpdateOrbitEffects();
    void UpdateHiddenGroundEffect();
    void UpdateClipAndShadow(BOOL onClipTerrain);
    void UpdateShadowAlpha();
    void SpawnMoveTrailEffect(Vec3 *velocity);
    void UpdateTerrainAndKindEffects(Vec3 *velocity);
    void UpdateMoveEffects(Vec3 *velocity);
    void SpawnOrbitEffects();
    s32 PickOtherInSightState();
    s32 GetHitTime(u32 hitType);
    u16 PickOtherAsTarget();
    s32 GetPointQuadrant(Vec3 *point);
    BOOL DoesVanish();
    BOOL IsNoRestPosition(Vec3 *position);
    BOOL IsInHomeArea(Vec3 *point);
    s32 GetHomeDistance();
    s32 GetPlayerDistance();
    s32 GetMaxRestTime();
    s32 GetRandomRestTime();
    void TurnTowardHeading(s32 heading);
    void TurnTowardTarget();
    void TurnTowardPlayer();
    void PlayLandingFgm();
    void SpawnEffect152At(Vec3 *position);
    void SetEffect152(BOOL enable);
    void SpawnEffectd7At(Vec3 *position);
    void SpawnEffecte0At(Vec3 *position);
    void SpawnFacingRecordEffect();
    void SpawnEffectBelow(EffectHandle *outHandle);
    void SetGroundEffectLevel(s32 level);
    void SpawnTerrainEffect();
    void SpawnEffectPairAt(Vec3 *point);
    void SpawnEffect9b();
    void SpawnFootstepEffect();
    void SpawnSlowedEffect();
    void SpawnEffect78();
    void SpawnEffect79();
    void SpawnEffect77();
    void SpawnNoticeEffect();
    void SpawnEffect5fPair();
    void SpawnEffect53Pair();
    s32 GetSizeClassExtent();
    s32 GetEffectHeight();
    BOOL ShouldTurnFirst();
    s32 GetTurnSpeed();
    u8 GetHeightChangeChance();
    s32 GetSightActionTime();
    u32 GetSightAction();
    u8 GetIdleActionChance();
    void StartHopHitState(s32 hitValue);
    void SetShrinkRingState();
    s32 GetPercentAgainstKind(s32 kind);
    s32 GetBestPercentAgainstSelf();
    void StartPushSpinState(Vec3 *velocity);
    void PrepareHiddenWaitState();
    s32 GetNearDistance();
    ObjDescEntry *FindPokemonDataFileRefEntry(const char *name);
    void UpdateAimedEffectState(Vec3 *velocity);
    void UpdateSpawnFlanksState(Vec3 *velocity);
    void UpdateStartEffectSeriesState(Vec3 *velocity);
    void UpdateRandomEffectState(Vec3 *velocity);
    void UpdateNewSpeciesState(Vec3 *velocity);
    void UpdateTurningEffectState(Vec3 *velocity);
    void UpdatePulseKiriOffState(Vec3 *velocity);
    void UpdatePulseKiriOnState(Vec3 *velocity);
    void UpdateDropShakeState(Vec3 *velocity);
    void UpdateShakeState(Vec3 *velocity);
    void UpdateOutAndBackState(Vec3 *velocity);
    void UpdateTransformState(Vec3 *velocity);
    void UpdateHiddenRunState(Vec3 *velocity);
    void UpdateCirclingState(Vec3 *velocity);
    void UpdateSpawnPairState(Vec3 *velocity);
    void UpdateOrbitingEffectState(Vec3 *velocity);
    void UpdateState63(Vec3 *velocity);
    void UpdateState61(Vec3 *velocity);
    void UpdateState60(Vec3 *velocity);
    void UpdateState59(Vec3 *velocity);
    void UpdateHopBackState(Vec3 *velocity);
    void UpdateHopThenRunState(Vec3 *velocity);
    void UpdateAnimThenRestState(Vec3 *velocity);
    void UpdateHoldOthersState(Vec3 *velocity);
    void UpdateHpToLineTypeState(Vec3 *velocity);
    s32 GetLineTypeHpCost();
    void UpdateHealState(Vec3 *velocity);
    void UpdateWobble();
    void SetRecordAnim();
    void EndCapturedState();
    void UpdateCapturedState(Vec3 *velocity);
    void SpawnRecordEffect(EffectHandle *handle, s32 value, Vec3 *offset, Vec3 *spawnPos);
    void ResetMoveState();
    s32 AdvanceMove(Vec3 *move, s32 speed);
    void AddHeadingStep(Vec3 *move, s32 length, s32 angle);
    void ApplyFall(Vec3 *move);
    void StartOthersCaptureReaction();
    void SetFieldIdleState();
    void SetCaptureIdleState();
    void AdvanceFade();
    void SpawnHideWhileMovingEffect(Vec3 *velocity, s32 frames);
    void RemoveFromPlay();
    void StopEffects();
    void ApplyHit(u32 flags, HitArea *source);
    u32 GetHitRate(u32 hitType);
    BOOL TryStartActionState();
    s32 TryPickRandomTarget();
    void HideInObject(Pokemon *object);
    Pokemon *FindNearestFollower();
    s32 PickFollowerTargetState();
    s32 StartRunToViewEdge();
    void StartSpinState();
    void StartCapturedState();
    s32 GetRecordEffectState();
    s32 GetUnreactingRestState();
    s32 GetRestState();
    void SetState(s32 state);
    BOOL IsDeoxysOtherThanN();
    void PlayFgmByKind();
    void ClearCaptureBlockedFlag();
    void ResetActionFields();
    BOOL ShouldSkipHop();
    BOOL IsBlockedPosition(Vec3 *position);
    void ResetGrowth();
    void SetBodyOffsetAndRadius(BOOL enable);
    void SetTouchable(BOOL enabled);
    Vec3 GetFacingPointPosition(s32 facing);
    Vec3 GetFacingPointOffset(u32 facing);
    s32 GetPointDistance(Vec3 *point);
    s32 GetTargetDistance();
    s32 GetHomeAreaExtent();
    s32 GetRunSpeed();
    s32 GetWalkSpeed();
    s32 ScaleBySpeedRate(s32 speed);
    s32 ComputeFallAccel(s32 value);
    BOOL IsHeadingInView(s32 heading);
    s32 GetPointHeading(Vec3 *point);
    s32 GetTargetHeading();
    s32 GetPlayerHeading();
    void SetMoveAnimation();
    void FaceHeading();
    u32 GetFacing();
    void SetFacing(s32 facing);
    s32 GetAnimation();
    void SetAnimation(s32 animation);
    void SetEffectca(BOOL enable);
    void SetEffectc9(BOOL enable);
    void SetEffectd7(BOOL enable);
    void SetEffecte0(BOOL enable);
    void SetSizedEffect158(BOOL enable);
    void SetSizedEffect14e(BOOL enable);
    void SpawnCondition2Effect();
    void SpawnFadeOutEffect();
    void SpawnGroundEffect();
    void SetGroundEffect(BOOL enable);
    void SpawnEffectPairBelow();
    void SpawnSizedEffectfb();
    void SpawnTimeLimitEffect();
    void SpawnEffect7a();
    void SpawnOverheadEffect();
    void SpawnRateEffect(s32 kind);
    void StopRecordEffect();
    s32 GetJumpVelocity();
    u16 GetNoActionTime();
    u8 GetTimeLimitSeconds();
    u8 GetRandomTargetChance();
    void GetMoveDistanceRange(s32 *minDistance, s32 *maxDistance);
    s32 GetRandomHeight();
    u32 GetCaptureActionTime();
    s32 GetCaptureAction();
    s16 GetIdleActionValue();
    u8 GetIdleAction();
    BOOL IsLargeSize();
    BOOL IsSmallSize();
    void SetCollisionEnabled(BOOL enable);
    void PlaySpeciesStreamSound();
    BOOL StartHopThenRemove();
    struct EffectHandleResult SpawnSizedEffectPart(int part);
    BOOL IsOutOfPlay();
    BOOL StartFlyAway();
    void ApplyCondition2();
    void ApplyCondition4();
    void ApplyCondition8();
    void SetIgnoresHomeArea(u8 ignores);
    BOOL IsBestPercentOver100();
    void LeaveAttackAnimHoldState();
    void SetAttackAnimHoldState();
    void RequestHeldEnd();
    BOOL IsNotInHoldOthersState();
    void SetHoldOthersState();
    BOOL IsNotInHpToLineTypeState();
    void SetHpToLineTypeState();
    BOOL IsNotInHealState();
    void SetHealState();
    BOOL IsNotInLeaveCenterEffectState();
    void SetLeaveCenterEffectState(s32 value);
    BOOL IsNotInAssistCenterEffectState();
    void SetAssistCenterEffectState(s32 value);
    void StartIndexedAction(s32 index);
    void StartFallStateAhead(s32 angle);
    void SetFallState();
    void StartJumpAheadStateWithAngle(s32 angle);
    void StartJumpAheadState(s32 angle);
    void SetHiddenWaitStateWithFallAttack();
    void SetHiddenWaitStateWithFall();
    void SetHiddenWaitStateWithAngle(s32 angle);
    void SetHiddenWaitState();
    void RequestOtherCaptureLeave();
    void StartFadeOut();
    void StartChaseState(Vec3 *position);
    void StartTurnToFocusState();
    void SetState42();
    void FollowGroupLeader(Character *leader);
    void ClearFollowerTarget();
    BOOL DismissFollower(s32 unused);
    BOOL StartFollowerJumpSpin(Character *target);
    s32 GetExperienceReward();
    s32 GetGrantedExperience();
    s32 GetSightAngle();
    s32 GetFarDistance();
    BOOL ShouldShowCaptureNumber();
    void RequestLineHitReaction();
    BOOL IsCaptureRollWon();
    void SpawnCaptureFullEffect();
    s32 GetRecordCaptureCountNeeded();
    s32 GetCapturePercent();
    BOOL IsCapturedInstantly();
    BOOL IsIgnoringHits();
    s32 IgnoresLoops();
    BOOL IsInSteeredState();
    BOOL IsNotInFallOrJumpState();
    void CountDrawnLoop();
    void SetCaptureRoll(s32 roll);
    void ReactToLineBreak();
    void ResetCaptureCount();
    void SetCaptureCount(s32 loopCount, s32 loopCharacterCount);
    BOOL IsCapturableNow();
    void ApplyPokemonFlags(u32 flags);
    void GetMemberFollowPosition(s32 player, s32 member, Vec3 *output);
};

template <> void HSN::ObjLink<Pokemon>::AddToList();

inline PokemonList::~PokemonList() {
    while (mFirst != 0) {
        delete mFirst;
    }
}

static inline s32 GetPokemonPointHeading(Pokemon *pokemon, const Vec3 &point) {
    Vec3 copy;
    copy.x = point.x;
    copy.y = point.y;
    copy.z = point.z;
    return pokemon->GetPointHeading(&copy);
}

static inline s32 GetPokemonPointDistance(Pokemon *pokemon, const Vec3 &point) {
    Vec3 copy;
    copy.x = point.x;
    copy.y = point.y;
    copy.z = point.z;
    return pokemon->GetPointDistance(&copy);
}
