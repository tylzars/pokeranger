#include "Pokemon/pokemon_data.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_hit_and_talk.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Collision/hit_area_find.h"
#include "Pokemon/states_spawn_shake_and_effects.h"
#include "Pokemon/face_heading.h"
#include "Character/character_forward_declaration_and_defaults.h"
#include "Character/character_obj_desc.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Runtime/array_construct.h"
#include "Pokemon/stagger_number_alloc.h"
#include "Sprite/billboard_position_colors.h"
#include "Pokemon/segment_trail_start.h"
#include "Pokemon/body_shape.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/time_limit_seconds.h"
#include "Input/tp_target_and_mgr_classes.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/post_state_update_and_decide.h"
#include "Character/control_stubs_and_toon_table.h"
#include "Runtime/array_cleanup.h"
#include "Sprite/billboard_load_descs.h"
#include "Sprite/billboard_desc_texture.h"
#include "Sprite/billboard_anim_restart.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/segment_chain_alloc.h"
#include "Pokemon/segment_chain_species.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/billboard_set_color.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Math/hardware_divide.h"
#include "fixed_divide_and_square_root.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Pokemon/segment_trail_points.h"
#include "Sprite/billboard_animator_reset.h"
#include "Graphics/shadow_settings.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Character/character_destructors.h"
#include "Pokemon/stagger_number.h"
#include "Pokemon/segment_chain.h"
#include "Pokemon/segment_chain_destruct.h"
#include "Map/map.h"
#include "Mode/mode_mgr_classes.h"
#include "Character/direction_anim_index.h"

#pragma thumb off

template <class T> void HSN::ObjLink<T>::AddToListBefore(ObjLink *link) {
    if (gFirstPokemonLink == 0) {
        return;
    }
    if (gFirstPokemonLink == this) {
        gFirstPokemonLink = link;
    } else {
        mPrevLink->mNextLink = link;
        link->mPrevLink = mPrevLink;
    }
    link->mNextLink = this;
    mPrevLink = link;
    gPokemonLinkCount++;
}

template <class T> void HSN::ObjLink<T>::RemoveFromList() {
    ObjLink *neighbor;
    if (mPrevLink == NULL) {
        neighbor = mNextLink;
        gFirstPokemonLink = neighbor;
        if (neighbor != NULL) {
            neighbor->mPrevLink = NULL;
        }
    } else {
        mPrevLink->mNextLink = mNextLink;
    }
    if (mNextLink == NULL) {
        neighbor = mPrevLink;
        gLastPokemonLink = neighbor;
        if (neighbor != NULL) {
            neighbor->mNextLink = NULL;
        }
    } else {
        mNextLink->mPrevLink = mPrevLink;
    }
    mPrevLink = mNextLink = NULL;
    gPokemonLinkCount--;
}

template <class T> void HSN::ObjLink<T>::AddToListEnd() {
    if (gFirstPokemonLink == 0) {
        gFirstPokemonLink = this;
        gLastPokemonLink = this;
    } else {
        mPrevLink = gLastPokemonLink;
        gLastPokemonLink->mNextLink = this;
        gLastPokemonLink = this;
    }
    gPokemonLinkCount++;
}

template <class T> void HSN::ObjLink<T>::AddToListStart() {
    if (gFirstPokemonLink != 0) {
        mNextLink = gFirstPokemonLink;
        gFirstPokemonLink->mPrevLink = this;
        gFirstPokemonLink = this;
    } else {
        gFirstPokemonLink = this;
        gLastPokemonLink = this;
    }
    gPokemonLinkCount++;
}

template <class T> T *HSN::ObjLink<T>::GetNextLink() {
    return static_cast<T *>(mNextLink);
}

template <class T> T *HSN::ObjLink<T>::GetPrevLink() {
    return static_cast<T *>(mPrevLink);
}

template <class T> s32 HSN::ObjLink<T>::IsLinked() {
    if (mPrevLink != NULL || mNextLink != NULL || gFirstPokemonLink == this) {
        return TRUE;
    }
    return FALSE;
}

template <class T> inline HSN::ObjLink<T>::~ObjLink() {
    RemoveFromList();
}

s32 gPokemonLinkCount;
HSN::ObjLink<Pokemon> *gFirstPokemonLink;
HSN::ObjLink<Pokemon> *gLastPokemonLink;

#pragma thumb on

static char gRunObjDescName[] = "runObjDesc";
static char gFlyObjDescName[] = "flyObjDesc";
static char gWalkObjDescName[] = "walkObjDesc";
static char gHoverObjDescName[] = "hoverObjDesc";
static char gPokemonStandObjDescName[] = "standObjDesc";
static char gAttack1ObjDescName[] = "attack1ObjDesc";
static char gAttack2ObjDescName[] = "attack2ObjDesc";
static char gAbilityObjDescName[] = "abilityObjDesc";
static char gStandFlyObjDescName[] = "stand_flyObjDesc";
static char gFlyStandObjDescName[] = "fly_standObjDesc";
static char gStandWalkObjDescName[] = "stand_walkObjDesc";
static char gWalkStandObjDescName[] = "walk_standObjDesc";
static char gStandAbilityObjDescName[] = "stand_abilityObjDesc";
static char gAbilityStandObjDescName[] = "ability_standObjDesc";
static char gStandAttack1ObjDescName[] = "stand_attack1ObjDesc";
static char gAttack1StandObjDescName[] = "attack1_standObjDesc";
static const ObjDescName gPokemonObjDescNames[16] = {
    {0, gPokemonStandObjDescName}, {1, gWalkObjDescName},          {2, gRunObjDescName},
    {3, gAttack1ObjDescName},      {4, gAttack2ObjDescName},       {5, gAbilityObjDescName},
    {6, gStandWalkObjDescName},    {7, gWalkStandObjDescName},     {8, gStandAttack1ObjDescName},
    {9, gAttack1StandObjDescName}, {10, gStandAbilityObjDescName}, {11, gAbilityStandObjDescName},
    {12, gHoverObjDescName},       {13, gFlyObjDescName},          {14, gFlyStandObjDescName},
    {15, gStandFlyObjDescName},
};

inline Shadow::Shadow(s32 size) {
    InitShadow(this, size);
}

// Sets up a Pokemon from its spawn parameters: species, place, touch target and first state.
Pokemon::Pokemon(PokemonSpawnParams *spawn, Map *map)
    : Character(map), mList(0), mNext(0), mPrev(0), mSegmentChain(0), mPokemonFlags(0), mPartyIndex(0),
      mStaggerNumber(0), mShadow(0) {
    Pokemon *self = this;
    s32 i;
    PokemonList *list;
    s32 species;
    self->mClipEffect.mEmitter = NULL;
    self->mClipEffect.mSerial = 0;
    self->mGroundEffect.mEmitter = NULL;
    self->mGroundEffect.mSerial = 0;
    self->mRecordEffect.mEmitter = NULL;
    self->mRecordEffect.mSerial = 0;
    self->mStateEffect.mEmitter = NULL;
    self->mStateEffect.mSerial = 0;
    EffectHandle *slot = self->mOrbitEffects;
    do {
        slot->mEmitter = NULL;
        slot->mSerial = 0;
        slot++;
    } while (slot != self->mOrbitEffects + 15);
    self->mOrbitAngle = 0;
    self->mOrbitEffectCount = 0;
    self->mSpawnHeading = 0;
    self->mBaseFallAccel = -409;
    self->mOtherObject.mCharacter = NULL;
    self->mPolygonEffect.mEffect = 0;
    self->mPolygonEffect.mId = 0;
    self->mState = POKEMON_STATE_INITIAL;
    self->mStep = 0;
    self->mStateTimer = 0;
    self->mStateCounter = 0;
    self->mUpdateFrames = 0;
    self->mUnk_621 = 0;
    self->mFacesPlayer = 0;
    self->mFlying = 0;
    self->mUsesFlyingCollision = 0;
    self->mHidesWhileMoving = 0;
    self->mCanHide = 0;
    self->mHitWall = 0;
    self->mCapturable = 0;
    self->mFootstepsEnabled = 0;
    self->mGrown = 0;
    self->mToonShaded = 0;
    self->mAfterimageSpacing = 0;
    self->mRingScale = 0x1000;
    self->mHiddenInObjectTimer = 0;
    self->mHiddenInObject = 0;
    self->mTransformed = 0;
    self->mShrinkRingVisible = 0;
    self->mCaptured = 0;
    self->mCaptureStarted = 0;
    self->mCaptureRingVisible = 0;
    self->mCaptureSucceeded = 0;
    self->mCaptureOrder = 0;
    self->mCaptureFrames = 0;
    self->mLoopFlashPending = 0;
    self->mCaptureCount = 0;
    self->mCaptureCountNeeded = 0;
    self->mCaptureRoll = 0;
    self->mLineHitReaction = 0;
    self->mApproachCancelled = 0;
    self->mApproachFinished = 0;
    self->mApproachActionRequested = 0;
    self->mApproachActionDone = 0;
    self->mApproachSlotIndex = 0;
    self->mApproachTarget.mCharacter = 0;
    self->mForcedLeaveFinished = 0;
    self->mRemoveAfterLeave = 0;
    self->mRunning = 0;
    self->mTargetSet = 0;
    self->mTurnOnly = 0;
    self->mNoticedPlayer = 0;
    self->mUnk_656 = 0;
    self->mUnk_657 = 0;
    self->mSlowed = 0;
    self->mUnk_659 = 0;
    self->mUnk_65a = 0;
    self->mLeadsGroup = 0;
    self->mClaimed = 0;
    self->mHidden = 0;
    self->mHitsLineAnywhere = 0;
    self->mUnk_65f = 0;
    self->mCaptureFinished = 0;
    self->mFollowSettled = 0;
    self->mFollowsAtSide = 0;
    self->mFollowPointPicked = 0;
    self->mUnk_664 = 0;
    self->mHiddenByTerrain = 0;
    self->mSpawnsEffect7a = 0;
    self->mJumpStreamSoundEnabled = 0;
    self->mLineHitIgnored = 0;
    self->mChaseEndsInEffect = 0;
    self->mIgnoresHits = 0;
    self->mIgnoresHomeArea = 0;
    self->mGrowsByStretching = 0;
    self->mLeaveRequested = 0;
    self->mViewWarpDisabled = 0;
    self->mStopFollowingRequested = 0;
    self->mRepeatsEffect = 0;
    self->mHoldRest = 0;
    self->mSpawnsRemaining = 3;
    self->mEffectStrength = 0;
    self->mSmoothTurnTimer = 0;
    self->mSightedLineEnd = 0;
    self->mState69HitIgnoreTimer = 0;
    self->mHopHitIgnoreTimer = 0;
    self->mRestOverrideState = 0;
    self->mRepeatRemaining = 0;
    self->mNoticeEffectTimer = 0;
    self->mIdleActionTimer = 0;
    self->mConditionTimer = 0;
    self->mActionEffectTimer = 0;
    self->mNoActionTimer = 0;
    self->mGroupTurnBlockTimer = 0;
    self->mTimeLimitTimer = 0;
    self->mAttackStrength = 0;
    self->mHitVelocity.x = self->mHitVelocity.y = self->mHitVelocity.z = 0;
    self->mHeading = 0;
    self->mTurnHeading = 0;
    self->mTargetHeight = 0;
    self->mVelocityY = 0;
    self->mFallAccel = 0;
    self->mMoveStarting = 0;
    self->mReachedTargetHeading = 0;
    self->mNearTarget = 0;
    self->mSteersToTarget = 0;
    self->mNeedsHeightToArrive = 0;
    self->mRetargetTimer = 0;
    self->mTurnInPlaceTimer = 0;
    self->mMoveEffectFrames = 0;
    self->mTargetHeading = 0;
    self->mFacingHoldTimer = 0;
    self->mEffectHeading = 0;
    self->mSpeciesTimer = 0;
    self->mPrevEffectChoice = 0;
    self->mSpeciesTimerExpired = 0;
    self->mUsesSpawnHeading = 0;
    self->mFootstepShakeDisabled = 0;
    self->mFootstepShakeFrames = 0;
    self->mMoveToSpeed = 0;
    self->mBobAngle = 0;
    self->mBobHeight = 0;
    self->mEffectSeriesInterval = 0;
    self->mEffectSeriesTimer = 0;
    self->mUnk_708 = 0;
    self->mTargetCountExperienceBonus = 0;
    self->mSurplusExperienceBonus = 0;
    self->mLineLoopCount = 0;
    self->mTotalLoopCount = 0;
    self->mBestLineLoopCount = 0;
    self->mUncapturedFrames = 0;
    self->mExtraLoopCount = 0;
    self->mJointCaptureCount = 0;
    if (map != NULL) {
        list = map->GetPokemonList();
        if (self->mList != NULL) {
            if (self->mPrev != NULL) {
                self->mPrev->mNext = self->mNext;
            }
            if (self->mNext != NULL) {
                self->mNext->mPrev = self->mPrev;
            }
            if (self->mList->mFirst == self) {
                self->mList->mFirst = self->mNext;
            }
            self->mList = NULL;
        }
        self->mNext = list->mFirst;
        self->mPrev = NULL;
        if (list->mFirst != NULL) {
            list->mFirst->mPrev = self;
        }
        list->mFirst = self;
        self->mList = list;
    }
    self->mKind = spawn->mKind;
    species = spawn->mSpecies;
    if (self->mKind == POKEMON_KIND_CAPTURE) {
        switch (species) {
            case 0x57:
                species = SPECIES_GYARADOS_D;
                break;
            case 0x58:
                species = SPECIES_GYARADOS_D;
                break;
        }
    }
    SetPokemonSpecies(self, species);
    if (self->mList != NULL) {
        self->mStaggerNumber = AllocStaggerNumber(self->mList);
    }
    Vec3 position = spawn->mPosition.mVec;
    if (self->mFlying == 0) {
        if (self->mKind == POKEMON_KIND_CAPTURE) {
            if (gModeMgr->IsTrialRequested(0) == FALSE) {
                position.y = 0;
            }
        }
    }
    self->SetPosition(&position);
    SetBillboardPosition(*self, position);
    self->mSpawnHeading = spawn->mHeading;
    self->mHomePosition.x = position.x;
    self->mHomePosition.y = position.y;
    self->mHomePosition.z = position.z;
    self->mSpawnId = spawn->mSpawnId;
    self->mSpawnMapId = spawn->mSpawnMapId;
    Vec3 scale;
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    self->mScale.x = scale.x;
    self->mScale.y = scale.y;
    self->mScale.z = scale.z;
    self->mCharacterFlags |= CHARACTER_FLAG_IN_PLAY;
    self->SetBodyOffsetAndRadius(TRUE);
    self->mHeading = self->mSpawnHeading;
    self->FaceHeading();
    if (self->mSegmentChain != NULL) {
        LayOutStartTrail(self->mSegmentChain, &position);
    }
    switch (self->mKind) {
        case POKEMON_KIND_FIELD:
            self->mKindBits = 32;
            self->mTargetMask = 0;
            self->mHitKind = HIT_KIND_CAPTURE;
            break;
        case POKEMON_KIND_CAPTURE:
            self->mKindBits = 16;
            self->mTargetMask = 0;
            // The time limit is given in seconds and gets ten seconds more.
            self->mTimeLimitTimer = self->GetTimeLimitSeconds() * 60;
            if (self->mTimeLimitTimer != 0) {
                self->mTimeLimitTimer = self->mTimeLimitTimer + 600;
            }
            self->mCapturable = 1;
            break;
        case POKEMON_KIND_FOLLOWER:
            self->mKindBits = 64;
            self->mTargetMask = 0;
            break;
        case POKEMON_KIND_ASSIST:
            self->mKindBits = 64;
            self->mTargetMask = 0;
            break;
    }
    self->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
    self->mCharacterSpeed = self->GetWalkSpeed();
    self->mVelocityMax = 0x7fffffff;
    self->mVelocityMin = 204;
    self->mTurnPerFrame = 0x860;
    self->SetHeading(spawn->mHeading);
    SetCharacterObjDesc(self, POKEMON_ANIM_STAND);
    SetTouchListed(*self, TRUE);
    self->mTouchPriority = 4;
    TPTarget &base = *self;
    base.SetTouchOwner(self);
    self->SetTouchable(TRUE);
    switch (self->mKind) {
        case POKEMON_KIND_FOLLOWER:
        case POKEMON_KIND_CAPTURE:
        case POKEMON_KIND_ASSIST:
            self->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT0_DISABLED;
            self->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
            break;
        default:
            self->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT0_DISABLED;
            self->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
            break;
    }
    if (self->mKind != POKEMON_KIND_FOLLOWER) {
        self->mPokemonFlags = spawn->mPokemonFlags;
    }
    for (i = 0; i < 2; i++) {
        self->mMoveValues[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        (&self->mStateValue)[i] = 0;
    }
    self->mHistoryIndex = 0;
    for (i = 0; i < 41; i++) {
        self->mPositionHistory[i].x = position.x;
        self->mPositionHistory[i].y = position.y;
        self->mPositionHistory[i].z = position.z;
    }
    self->mTarget.x = 0;
    self->mTarget.y = 0;
    self->mTarget.z = 0;
    Vec3 zero;
    SetVec(&zero, 0, 0, 0);
    {
        Vec3 *cleared = CopyVec(&self->mHitVelocity, &zero);
        self->mFollowPoint = self->mCollisionPush = self->mAttackDirection = *cleared;
    }
    if (self->GetMemberIndex() != 255) {
        self->mPartyIndex = spawn->mPartyIndex;
    }
    switch (self->GetCharacterId()) {
        case SPECIES_RAIKOU_SERIES_OFF:
        case SPECIES_ENTEI_SPAWN_FLANKS:
        case SPECIES_SUIKUN_SPAWNER:
            if (self->mList != NULL) {
                self->mList->mUnk_04 = 1;
            }
            break;
        case SPECIES_ENTEI_ORBIT:
            if (self->mKind == POKEMON_KIND_CAPTURE) {
                self->mOrbitEffectCount = 10;
            }
            break;
    }
    SetupInitialState(self);
}

Pokemon::~Pokemon() {
    SegmentChain *segmentChain;
    if (mList != NULL) {
        FreeStaggerNumber(mList, mStaggerNumber);
        if (mList != NULL) {
            if (mPrev != NULL) {
                mPrev->mNext = mNext;
            }
            if (mNext != NULL) {
                mNext->mPrev = mPrev;
            }
            if (mList->mFirst == this) {
                mList->mFirst = mNext;
            }
            mList = NULL;
        }
    }
    segmentChain = mSegmentChain;
    if (segmentChain != NULL) {
        delete segmentChain;
    }
}

void SetPokemonSpecies(Pokemon *pokemon, s32 species) {
    u32 i;
    SegmentChain *newChain;
    pokemon->mSpecies = species;
    // The range test below is never true.
    if (pokemon->mSpecies <= 0 && pokemon->mSpecies >= 236) {
        pokemon->mSpecies = SPECIES_PIKACHU;
    }
    const char *filePath = gPokemonDataTable->mEntries[pokemon->GetCharacterId()].mDataFilePath;
    ObjDescEntry **animSlots = pokemon->GetObjDescs();
    Billboard *billboard = pokemon;
    LoadBillboardObjDescs((CachedDataFileRef *) &pokemon->mDataFileRef, billboard, filePath, gPokemonObjDescNames, 16,
                          animSlots, 1);
    pokemon->mRecord = gPokemonDataTable->mEntries[pokemon->GetCharacterId()].mRecord;
    SetShadowSize(&pokemon->mShadow, (pokemon->mRecord->mDrawParams->mShadowSize << 9) / 2);
    pokemon->mBodyRadius = pokemon->mRecord->mBodyRadius << 9;
    pokemon->mBaseFallAccel = pokemon->ComputeFallAccel(pokemon->mRecord->mFallAccelFactor);
    pokemon->mCaptureCountNeeded = pokemon->mRecord->mCaptureCountNeeded;
    if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
        pokemon->mAfterimageSpacing = pokemon->mRecord->mDrawParams->mAfterimageSpacing;
    }
    u8 size = pokemon->mRecord->mSize;
    pokemon->mTouchShape = TOUCH_SHAPE_ROUND;
    pokemon->mTouchExtent = size;
    pokemon->mMoveKind = pokemon->mRecord->mMoveKind;
    pokemon->mFlying = pokemon->mHidesWhileMoving = pokemon->mCanHide = 0;
    pokemon->mHidden = 0;
    switch (pokemon->mMoveKind) {
        case POKEMON_MOVE_KIND_STEADY_HEIGHT:
        case POKEMON_MOVE_KIND_SWERVE:
        case 15:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case 17:
        case POKEMON_MOVE_KIND_WEAVE_FLY:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_SLOPE:
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
        case POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            pokemon->mFlying = 1;
            break;
        case POKEMON_MOVE_KIND_HIDE_WHILE_MOVING:
            if (pokemon->mKind != POKEMON_KIND_FOLLOWER) {
                pokemon->mHidesWhileMoving = 1;
            }
            break;
        case 27:
        case POKEMON_MOVE_KIND_HIDDEN_NO_SHADOW:
        case 29:
        case POKEMON_MOVE_KIND_LEAP_OUT:
            if (pokemon->mKind == POKEMON_KIND_FIELD || pokemon->mKind == POKEMON_KIND_CAPTURE) {
                pokemon->mHidden = 1;
            }
            pokemon->mCanHide = 1;
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                pokemon->SetCollisionEnabled(FALSE);
            }
            break;
    }
    if (HasSegmentChain(pokemon->GetCharacterId()) != FALSE) {
        if (pokemon->mSegmentChain == NULL) {
            newChain = new SegmentChain(pokemon, 0);
            pokemon->mSegmentChain = newChain;
        }
        if (pokemon->mSegmentChain->mData != NULL) {
            pokemon->mSegmentChain->mFlags |= SEGMENT_CHAIN_ENABLED;
        } else {
            pokemon->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ENABLED;
        }
        for (i = 0; i < ((const SegmentChain *) pokemon->mSegmentChain)->mData->mSegmentCount; i++) {
            if (pokemon->mMoveKind == POKEMON_MOVE_KIND_LEAP_OUT) {
                SegmentChain *chain = pokemon->mSegmentChain;
                if (chain->mData != NULL && i <= chain->mData->mSegmentCount) {
                    chain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                }
            } else {
                SegmentChain *chain = pokemon->mSegmentChain;
                if (chain->mData != NULL && i <= chain->mData->mSegmentCount) {
                    chain->mSegments[i].mBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                }
            }
        }
    }
    SetCharacterObjDesc(pokemon, pokemon->mAnimation);
    Billboard &base = *pokemon;
    ResetBillboardAnim(&base);
    pokemon->mFacing = POKEMON_FACING_DOWN_LEFT;
    pokemon->FaceHeading();
}

// Draws the Pokemon, with four fading trail images behind it while a trail spacing is set.
void Pokemon::DrawCharacter() {
    EnumInt full;
    u16 color;
    s32 green;
    s32 blue;
    s32 scaledRed;
    s32 scaledGreen;
    if ((s32) mAfterimageSpacing > 0) {
        DrawPokemonTrailImage(this, mAfterimageSpacing, 16);
        DrawPokemonTrailImage(this, mAfterimageSpacing << 1, 8);
        DrawPokemonTrailImage(this, mAfterimageSpacing * 3, 4);
        DrawPokemonTrailImage(this, mAfterimageSpacing << 2, 2);
    }
    full = (EnumInt) 31;
    color = mVertexColor;
    StartDivide(full * (color & full), full);
    green = 31;
    green *= (color & 0x3e0) >> 5;
    scaledRed = GetDivideQuotient();
    StartDivide(green, 31);
    blue = 31;
    blue *= (color & 0x7c00) >> 10;
    scaledGreen = GetDivideQuotient();
    s32 scaledBlue = FX_DivS32(blue, 31);
    SetBillboardColor(*this, (scaledBlue << 10) | (scaledRed | (scaledGreen << 5)));
    mPaletteBlend.mWhiteWeights = mColorOffset;
    mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    u8 tintAlpha = mTintAlpha;
    mPaletteBlend.mTintColor = mTintColor;
    mPaletteBlend.mTintWeight = tintAlpha;
    mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    if (mToonShaded != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable(GetToonTable());
        SetZSortPolygonAttr(*this, 0, 2, 3, 16, mAlpha, 0);
    } else {
        SetZSortPolygonAttr(*this, 0, 0, 3, 16, mAlpha, 0);
    }
    DrawOrAddZSort(*this, GetPosition()->z, 3);
}

void DrawPokemonTrailImage(Pokemon *pokemon, s32 framesAgo, s32 alpha) {
    s32 historyIndex;
    if (pokemon->mToonShaded != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable(GetToonTable());
        reg_G3_POLYGON_ATTR = (alpha << 16) | 0x100000e0;
    } else {
        reg_G3_POLYGON_ATTR = (alpha << 16) | 0x100000c0;
    }
    historyIndex = pokemon->mHistoryIndex - framesAgo;
    while (historyIndex < 0) {
        historyIndex += 41;
    }
    Vec3 pastPosition = pokemon->mPositionHistory[historyIndex];
    Vec3 position = *pokemon->GetPosition();
    SetBillboardPosition(*pokemon, pastPosition);
    pokemon->Billboard::Draw();
    SetBillboardPosition(*pokemon, position);
}

#pragma thumb off
