#pragma once

#include "types.h"
#include "Yakumono/map_object_records.h"
#include "Graphics/shadow_settings.h"
#include "Sprite/anim_channel_reset.h"
#include "Graphics/color_fade_class.h"
#include "Character/character_handle_struct.h"
#include "Collision/map_coll_types.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"
#include "Character/character.h"
#include "Script/script_threads.h"
#include "Pokemon/segment_chain.h"
#include "Map/map.h"
#include "Pokemon/pokemon.h"
#include "Map/map_spawn_mgr.h"
#include "Graphics/shadow_quad_draw.h"

class MapYakumonoList;

// mStartKind of a reaction spawn
#define REACTION_SPAWN_START_JUMP 1
#define REACTION_SPAWN_START_FALL 2
// mCellRectKind: the object overrides map cells.
#define CELL_RECT_KIND_OVERRIDE 1
struct Billboard;
struct YakumonoRow;

struct Yakumono;

struct YakumonoDrawDesc {
    /* 00 */ const char *mFileName;
    /* 04 */ u16 mScalePercent;
    /* 06 */ s16 mAngleDegrees;
    /* 08 */ s16 mOffsetX;
    /* 0a */ s16 mOffsetZ;
    /* 0c */ u8 mAlpha;
    /* 0d */ u8 mSortMode;
    /* 0e */ u8 mHasShadow;
    /* 0f */ u8 mShadowSize;
    /* 10 */ u8 pad_10;
    /* 11 */ signed char mShadowOffsetX;
    /* 12 */ signed char mShadowOffsetZ;
    /* 13 */ u8 mTouchShape;
    /* 14 */ signed char mTouchOffsetX;
    /* 15 */ signed char mTouchOffsetY;
    /* 16 */ u8 mTouchWidth;
    /* 17 */ u8 mTouchHeight;
    /* 18 */ u8 pad_18;
    /* 19 */ u8 mViewExtentX;
    /* 1a */ u8 mViewExtentY;
    /* 1b */ u8 mViewOffsetX;
    /* 1c */ u8 mViewOffsetZ;
    /* 1d */ u8 mDrawsPartsInOrder;
    /* 1e */ u8 mUsesLargePalette;
};

// mReactionValue values
#define YAKUMONO_REACTION_VALUE_ON_SPOT 1
#define YAKUMONO_REACTION_VALUE_LEFT 2
#define YAKUMONO_REACTION_VALUE_RIGHT 3
#define YAKUMONO_REACTION_VALUE_ABOVE 4
#define YAKUMONO_REACTION_VALUE_BELOW 5
#define YAKUMONO_REACTION_VALUE_UPPER_LEFT 6
#define YAKUMONO_REACTION_VALUE_UPPER_RIGHT 7
#define YAKUMONO_REACTION_VALUE_LOWER_LEFT 8
#define YAKUMONO_REACTION_VALUE_LOWER_RIGHT 9
#define YAKUMONO_REACTION_VALUE_NEARER_SIDE 10
// Yakumono::mActionId values: the picture set shown; SECOND ones drive the second billboard
// and take the picture names of a Pokemon whose ability runs on the object
#define YAKUMONO_ACTION_STAND 1
#define YAKUMONO_ACTION_SHAKE 2
#define YAKUMONO_ACTION_CUT 3
#define YAKUMONO_ACTION_ALIVE 4
#define YAKUMONO_ACTION_PUSH 5
#define YAKUMONO_ACTION_BREAK 6
#define YAKUMONO_ACTION_ACTION_ONCE 7
#define YAKUMONO_ACTION_STAND_NEG_X 8
#define YAKUMONO_ACTION_STAND_POS_X 9
#define YAKUMONO_ACTION_ACTION 10
#define YAKUMONO_ACTION_HOVER_NEG_X 11
#define YAKUMONO_ACTION_HOVER_POS_X 12
#define YAKUMONO_ACTION_ATTACK1_NEG_X 13
#define YAKUMONO_ACTION_ATTACK1_POS_X 14
// The boroObjDesc pictures, named as the file names them
#define YAKUMONO_ACTION_BORO 15
// The pukaObjDesc pictures, named as the file names them
#define YAKUMONO_ACTION_PUKA 16
#define YAKUMONO_ACTION_SLEEP 17
#define YAKUMONO_ACTION_DISLIKE 18
#define YAKUMONO_ACTION_ACTION2_ONCE 19
#define YAKUMONO_ACTION_ACTION2 20
#define YAKUMONO_ACTION_ACTION3_ONCE 21
#define YAKUMONO_ACTION_ACTION3 22
#define YAKUMONO_ACTION_SECOND_STAND 23
#define YAKUMONO_ACTION_SECOND_STAND_ABILITY 24
#define YAKUMONO_ACTION_SECOND_ABILITY_ONCE 25
#define YAKUMONO_ACTION_SECOND_ABILITY 26
#define YAKUMONO_ACTION_SECOND_ABILITY_STAND 27
#define YAKUMONO_ACTION_SECOND_STAND_HOVER 28
#define YAKUMONO_ACTION_SECOND_HOVER 29
#define YAKUMONO_ACTION_SECOND_HOVER_STAND 30
struct YakumonoReaction {
    /* 00 */ s32 mNoReactionMessageId;
    /* 04 */ s32 mReactionMessageId;
    /* 08 */ s16 mPointOffsetX;
    /* 0a */ s16 mPointOffsetY;
    /* 0c */ AnimChannelCommand *mCommands;
    /* 10 */ u16 mActionId;
    /* 12 */ u16 mAfterKind;
    /* 14 */ s32 mReplacementYakumonoId;
    /* 18 */ u8 mSpawnsPokemon;
    /* 19 */ signed char mSpawnOffsetX;
    /* 1a */ signed char mSpawnOffsetY;
    /* 1b */ signed char mSpawnOffsetZ;
    /* 1c */ u8 mReactionValue;
    /* 1d */ u8 pad_1d[2];
    /* 1f */ u8 mStartsCapture;
    /* 20 */ u8 pad_20[0x4];
    /* 24 */ s32 mSpecies;
};

// YakumonoListEntry::mExtraKind values
#define YAKUMONO_EXTRA_KIND_SCATTER 1
#define YAKUMONO_EXTRA_KIND_SEGMENT_CHAIN 5
struct YakumonoListEntry {
    /* 00 */ s32 mYakumonoIndex;
    /* 04 */ s32 mSpecies;
    /* 08 */ YakumonoDrawDesc *mDrawDesc;
    /* 0c */ u16 mPaletteRow;
    /* 0e */ u16 mRestActionId;
    /* 10 */ AnimChannelCommand *mInitCommands;
    /* 14 */ u8 mAnimInViewOnly;
    /* 15 */ u8 mTargetPointKind;
    /* 16 */ s16 mOffsetX;
    /* 18 */ s16 mOffsetY;
    /* 1a */ u8 mMapIconKind;
    /* 1b */ u8 mAutoReacts;
    /* 1c */ u32 *mHitTypes;
    /* 20 */ u8 pad_20;
    /* 21 */ u8 mBodyRadius;
    /* 22 */ u8 mCollisionEnabled;
    /* 23 */ u8 mCellRectKind;
    /* 24 */ s32 mCellCollision;
    /* 28 */ s32 mCellTerrain;
    /* 2c */ u8 pad_2c[2];
    /* 2e */ s16 mCellRectMinX;
    /* 30 */ s16 mCellRectMaxX;
    /* 32 */ s16 mCellRectMinZ;
    /* 34 */ s16 mCellRectMaxZ;
    /* 36 */ u16 mExtraKind;
    /* 38 */ YakumonoReaction mReactions[4];
};

struct YakumonoListSlot {
    /* 00 */ YakumonoListEntry *mEntry;
    /* 04 */ s32 mUnk_04;
};

struct YakumonoReactionSpawn {
    /* 00 */ s32 mTotals[4];
    /* 10 */ u16 mSpecies;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mTriggerDistance;
    /* 18 */ u16 mDirection;
    /* 1a */ u8 mStartKind;
    /* 1b */ u8 mUnk_1b;
};

struct YakumonoEffect : EffectHandle {
    YakumonoEffect() {
        mEmitter = NULL;
        mSerial = 0;
    }

    /* 08 */ s32 mEffectId;
};

struct YakumonoCommandRunner {
    YakumonoCommandRunner();

    /* 00 */ AnimChannel mChannels[2];
    /* 18 */ u8 mHidden;
    /* 19 */ u8 pad_19[3];
    /* 1c */ AnimChannelCommand *mCarriedCommands;
    /* 20 */ signed char mEffectIndex;
    /* 21 */ u8 pad_21[3];
    /* 24 */ YakumonoEffect mEffects[3];
    /* 48 */ s16 mOffsetX;
    /* 4a */ s16 mOffsetY;
    /* 4c */ s16 mOffsetZ;
    /* 4e */ s16 mEffectOffsetX;
    /* 50 */ s16 mEffectOffsetY;
    /* 52 */ u8 pad_52[2];
    /* 54 */ WhiteColorFade mMultiplyColorFade;
    /* 68 */ WhiteColorFade mAddColorFade;
    /* 7c */ u8 mAlphaLevel;
    /* 7d */ u8 mAlphaStart;
    /* 7e */ u8 mAlphaEnd;
    /* 7f */ u8 pad_7f;
    /* 80 */ s16 mAlphaFrames;
    /* 82 */ s16 mAlphaFrameCount;
    /* 84 */ s32 mEffectScale;
    /* 88 */ s16 mShrinkFrames;
    /* 8a */ s16 mShrinkFrameCount;
    /* 8c */ s16 mClipHeight;
    /* 8e */ s16 mClipStart;
    /* 90 */ s16 mClipEnd;
    /* 92 */ s16 mClipFrames;
    /* 94 */ s16 mClipFrameCount;
    /* 96 */ u8 pad_96[2];
};

// yakumono ids (rows of the yakumono list)
#define YAKUMONO_BGMOGU_PUKA 89
#define YAKUMONO_OOKINAIWA_KITI 130
#define YAKUMONO_STATE_REST 1
#define YAKUMONO_STATE_REACTION_0 2
#define YAKUMONO_STATE_REACTION_1 3
#define YAKUMONO_STATE_REACTION_2 4
#define YAKUMONO_STATE_REACTION_3 5
#define YAKUMONO_STATE_DONE 6
#define YAKUMONO_SORT_BY_Z 0
#define YAKUMONO_SORT_Z_MINUS 1
#define YAKUMONO_SORT_Z_PLUS 2
#define YAKUMONO_TOUCH_NONE 0
#define YAKUMONO_TOUCH_CIRCLE 1
#define YAKUMONO_TOUCH_RECT 2
#define YAKUMONO_AFTER_REST 0
#define YAKUMONO_AFTER_REMOVE 1
#define YAKUMONO_AFTER_REPLACE 2
// A map object that Pokemon moves can act on; its data comes from the yakumonolist and yakumono tables.
struct Yakumono : public Character {
    Yakumono(MapObjectSpawnParams *spawnParams, Map *map);
    virtual ~Yakumono();
    virtual s32 GetCharacterKind();
    virtual s32 GetShownKind();
    virtual s32 GetCharacterId();
    virtual s32 GetShownId();
    virtual s32 GetNoInKind();
    virtual s32 GetZukanNo();
    virtual s32 GetSpawnId();
    virtual s32 GetNameNo();
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual BOOL StartApproachAction();
    virtual BOOL IsTriggeredByPlayer();
    virtual BOOL HasFinishedApproachAction();
    virtual s32 CheckRequirement(s32 entryId, u32 amount, BOOL includeSingle);
    virtual BOOL TryStartReaction(s32 listId, s32 amount, s32 playerIndex);
    virtual s32 GetReactionValue(s32 listId);
    virtual BOOL IsPointInView(Vec3 *position, s32 radius);
    virtual Vec3 GetReactionPoint(s32 listId);
    virtual Vec3 GetReactionPointOffset(s32 listId);
    virtual BOOL HasTargetPoint();
    virtual Vec3 GetTargetPoint();
    virtual void UpdateCurrentState();
    virtual void SetHelpDoneScriptId(s32 scriptId);
    virtual ObjDescEntry **GetObjDescs();
    virtual s32 GetMapIconKind();
    virtual BOOL HasMapIcon();
    virtual void UpdateMoveInput();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void Draw();
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual Vec3 GetEffectOffset();
    virtual void OnCollide(CollCommon *other);
    virtual void ApplyHitArea(HitArea *area);
    virtual Vec3 GetCellRectCorner(s32 corner);
    virtual void UpdateTouchArea();
    Yakumono *GetNextYakumono();

    /* 480 */ Yakumono **mListHead;
    /* 484 */ Yakumono *mPrev;
    /* 488 */ Yakumono *mNext;
    /* 48c */ s32 mYakumonoId;
    /* 490 */ YakumonoRow *mYakumonoData;
    /* 494 */ YakumonoListEntry *mListEntry;
    /* 498 */ YakumonoDrawDesc *mDrawDesc;
    /* 49c */ Shadow mShadow;
    /* 4d0 */ MapFgmHandle mFgmHandle;
    /* 4f0 */ u8 mStreamSound;
    /* 4f1 */ u8 mHitEnabled;
    /* 4f2 */ u8 mTriggeredByPlayer;
    /* 4f3 */ u8 mSpawnsChosen;
    /* 4f4 */ u8 mAutoReactTimerDisabled;
    /* 4f5 */ u8 pad_4f5[0x3];
    /* 4f8 */ SegmentChain *mSegmentChain;
    /* 4fc */ s32 mClipZ;
    /* 500 */ s32 mActionId;
    /* 504 */ s32 mHelpDoneScriptId;
    /* 508 */ u32 mHitKindBits;
    /* 50c */ s32 mState;
    /* 510 */ YakumonoObjectData *mObjectData;
    /* 514 */ s16 mSpawnMapId;
    /* 516 */ s16 mSpawnId;
    /* 518 */ u16 mAutoReactTimer;
    /* 51a */ s16 mPlayerIndex;
    /* 51c */ YakumonoReaction *mReaction;
    /* 520 */ YakumonoCommandRunner mCommandRunner;
    /* 5b8 */ s32 mShakeX;
    /* 5bc */ s32 mShakeZ;
    /* 5c0 */ Billboard *mSecondBillboard;
    /* 5c4 */ Billboard *mScatterBillboards[3];
    /* 5d0 */ u16 mScatterFrames;
    /* 5d2 */ u8 pad_5d2[0x2];
    /* 5d4 */ YakumonoReactionSpawn mReactionSpawns[4];
    /* 644 */ MapCellOverride *mCellOverrides;
    /* 648 */ MapCellAttr mCellAttr;
    /* 650 */ ObjDescEntry *mObjDescs[19];
    /* 69c */ s32 mAbilityPokemonId;
    /* 6a0 */ ObjDescEntry *mAbilityObjDescs[19];
};

static inline BOOL IsInitSelfSpawning(const Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != NULL) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

YakumonoReaction *FindYakumonoEntryById(Yakumono *yakumono, s32 entryId);
void DrawYakumonoShadow(Yakumono *yakumono);
void DrawBillboardOutline(Billboard *billboard, s32 outlinePalette, s32 offset);

void CheckYakumonoHits(Yakumono *yakumono);

void DrawAllYakumonoShadows(MapYakumonoList *list);
void DrawAllYakumono(MapYakumonoList *list);
void AnimateAllYakumono(MapYakumonoList *list);
void AdvanceAllYakumono(MapYakumonoList *list);
void ReleaseYakumonoAbility(Yakumono *yakumono);
void FinishYakumonoAbility(Yakumono *yakumono, Character *user);
BOOL IsYakumonoAbilityDone(Yakumono *yakumono);
void StartYakumonoAbility(Yakumono *yakumono, Character *user);
Vec3 InitYakumonoAbility(Yakumono *yakumono, Pokemon *pokemon);
BOOL RestoreYakumonoCells(Yakumono *yakumono);

void ClearYakumonoTotals(Yakumono *view);

struct YakumonoSpawnEntry {
    /* 00 */ u16 mSpecies;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mWeight;
    /* 06 */ u16 mDirection;
    /* 08 */ u8 mStartKind;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[2];
};

struct YakumonoSpawnTable {
    /* 00 */ YakumonoSpawnEntry *mEntries;
    /* 04 */ u16 mEntryCount;
    /* 06 */ u16 mTotalWeight;
    /* 08 */ u16 mTriggerDistance;
    /* 0a */ u8 pad_0a[2];
};

struct MapObjectSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ YakumonoSpawnTable *mOption;
};

BOOL IsYakumonoPointHidden(Yakumono *yakumono, Vec3 *point);
void InitYakumonoSegmentChain(Yakumono *yakumono);
void InitYakumonoSpawns(Yakumono *yakumono);
void StartYakumonoSpawnAction(Yakumono *yakumono);
BOOL TryStartNearbyYakumonoAction(Yakumono *yakumono);
void AdvanceYakumonoExtraSpawn(Yakumono *yakumono);
void AdvanceYakumonoExtras(Yakumono *yakumono);
void DrawYakumonoExtras(Yakumono *yakumono);
void RecordPlayerYakumonoReaction(Yakumono *yakumono, s32 partyIndex);
void PlayYakumonoSound(Yakumono *yakumono, s32 number);
void StopYakumonoSound(Yakumono *yakumono, s32 fadeFrames);
void SetYakumonoVolumeByDistance(Yakumono *yakumono);

BOOL HasYakumonoSegmentChain(Yakumono *yakumono);

extern char *gCharacterObjDescNames[];

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position);
Vec3 *GetYakumonoMovePosition(Yakumono *yakumono);
BOOL IsMapSpawnYakumono(Map *map, s32 spawnId);
MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId);

struct YakumonoReaction;

BOOL OverrideYakumonoCells(Yakumono *yakumono);
BOOL IsYakumonoAnimFinished(Yakumono *yakumono);
void StartYakumonoAnim(Yakumono *yakumono, s32 animId);
BOOL TryStartYakumonoAnim(Yakumono *yakumono, s32 channel, s32 animId);
BOOL TryStartYakumonoCommands(Yakumono *yakumono, s32 channel, AnimChannelCommand *commands);
void SetYakumonoAction(Yakumono *yakumono, s32 actionId);
void SetYakumonoSecondAnimPaused(Yakumono *yakumono, BOOL paused);
BOOL IsYakumonoSecondAnimDone(Yakumono *yakumono);
void SetupYakumonoSecondBillboard(Yakumono *yakumono, s32 descIndex);
BOOL SetYakumonoObjDesc(Yakumono *yakumono, s32 descIndex);
void StartYakumonoReactionByIndex(Yakumono *yakumono, s32 reactionIndex, s32 playerIndex);
void StartYakumonoReaction(Yakumono *yakumono, YakumonoReaction *reaction, s32 playerIndex);
Vec3 GetYakumonoReactionOffset(Yakumono *yakumono);
YakumonoReaction *AddAndFindYakumonoReaction(Yakumono *yakumono, s32 listId, s32 amount);

typedef struct YakumonoRequiredAmount {
    /* 00 */ u8 mId;
    /* 01 */ u8 mAmount;
} YakumonoRequiredAmount;

typedef struct YakumonoRequirement {
    /* 00 */ s32 mAccumulates;
    /* 04 */ YakumonoRequiredAmount mRequiredAmounts[4];
} YakumonoRequirement;
