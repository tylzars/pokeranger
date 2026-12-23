#pragma once

#include "types.h"
#include "main/code_02095958.h"
#include "main/code_02090a0c.h"
#include "main/code_02095940.h"
#include "main/code_020075cc.h"
#include "main/code_02003260G.h"
#include "main/code_02058450.h"
#include "main/code_0206a318.h"
#include "main/code_02002398.h"
#include "main/code_0209b0fc.h"
#include "main/code_020452a0.h"

struct Billboard;
struct ObjDescEntry;
class Map;
struct SegmentChain;
struct MapCellOverride;
struct HitArea;
struct EffectEmitter;
struct YakumonoRow;

struct Yakumono;
struct MapObjectSpawnParams;

struct YakumonoDrawDesc {
    /* 00 */ void *mFileName;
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
    /* 1d */ u8 mUnk_1d;
    /* 1e */ u8 mUnk_1e;
};

struct YakumonoReaction {
    /* 00 */ s32 mNoReactionMessageId;
    /* 04 */ s32 mUnk_04;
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
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[2];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 pad_20[0x4];
    /* 24 */ s32 mSpecies;
};

struct YakumonoListEntry {
    /* 00 */ s32 mYakumonoIndex;
    /* 04 */ s32 mSpecies;
    /* 08 */ YakumonoDrawDesc *mDrawDesc;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mRestActionId;
    /* 10 */ AnimChannelCommand *mInitCommands;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ s16 mOffsetX;
    /* 18 */ s16 mOffsetY;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mAutoReacts;
    /* 1c */ u32 *mHitTypes;
    /* 20 */ u8 pad_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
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
    /* 00 */ s32 mSpecies[4];
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
};

struct Unk02092d04R {
    /* 00 */ s32 mUnk_00;
};

struct Unk02092d04Q {
    /* 00 */ u8 pad_00[0x65];
    /* 65 */ u8 mUnk_65;
};

struct YakumonoEffect : Unk0206a318C {
    YakumonoEffect() {
        mUnk_00 = NULL;
        mUnk_04 = 0;
    }

    /* 08 */ s32 mEffectId;
};

struct Unk02092d04D : public ColorFade {
    Unk02092d04D() {
        ConstructColorFade(this);
    }
    ~Unk02092d04D() {}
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
    /* 54 */ Unk02092d04D mMultiplyColorFade;
    /* 68 */ Unk02092d04D mAddColorFade;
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
    Yakumono(MapObjectSpawnParams *b, Map *c);
    virtual ~Yakumono();
    virtual s32 GetCharacterKind();
    virtual s32 GetShownKind();
    virtual s32 GetCharacterId();
    virtual s32 GetShownId();
    virtual s32 GetNoInKind();
    virtual s32 GetZukanNo();
    virtual s32 GetSpawnId();
    virtual s32 GetSpeciesNo();
    virtual s32 TryStartTalkOrScript(s32 a);
    virtual s32 func_02002314();
    virtual s32 IsTriggeredByPlayer();
    virtual s32 func_0200231c();
    virtual s32 CheckRequirement(s32 a, u32 b, s32 c);
    virtual s32 TryStartReaction(s32 a, s32 b, s32 c);
    virtual s32 GetReactionValue(s32 a);
    virtual s32 IsPointInView(Vec3 *a, s32 b);
    virtual Vec3 GetReactionPoint(s32 a);
    virtual Vec3 GetReactionPointOffset(s32 a);
    virtual s32 func_02002394();
    virtual Vec3 GetTargetPoint();
    virtual void func_020023b8();
    virtual void SetHelpDoneScriptId(s32 a);
    virtual ObjDescEntry **GetObjDescs();
    virtual s32 GetMapIconKind();
    virtual s32 HasMapIcon();
    virtual void UpdateMoveInput();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void Draw();
    virtual s32 TryTouch(s32 a, s32 b);
    virtual Vec3 func_02002434();
    virtual void func_v2(CollCommon *a);
    virtual void ApplyHitArea(HitArea *a);
    virtual Vec3 GetCellRectCorner(s32 a);
    virtual void UpdateTouchArea();

    /* 480 */ Yakumono **mListHead;
    /* 484 */ Yakumono *mPrev;
    /* 488 */ Yakumono *mNext;
    /* 48c */ s32 mYakumonoId;
    /* 490 */ YakumonoRow *mYakumonoData;
    /* 494 */ YakumonoListEntry *mListEntry;
    /* 498 */ YakumonoDrawDesc *mDrawDesc;
    /* 49c */ Shadow mShadow;
    /* 4d0 */ MapFgmHandle mUnk_4d0;
    /* 4f0 */ u8 mUnk_4f0;
    /* 4f1 */ u8 mHitEnabled;
    /* 4f2 */ u8 mTriggeredByPlayer;
    /* 4f3 */ u8 mSpawnsChosen;
    /* 4f4 */ u8 mAutoReactTimerDisabled;
    /* 4f5 */ u8 pad_4f5[0x3];
    /* 4f8 */ SegmentChain *mSegmentChain;
    /* 4fc */ s32 mClipZ;
    /* 500 */ s32 mActionId;
    /* 504 */ s32 mUnk_504;
    /* 508 */ u32 mHitTypeBits;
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
    /* 5d4 */ YakumonoReactionSpawn mUnk_5d4[4];
    /* 644 */ MapCellOverride *mCellOverrides;
    /* 648 */ MapCellAttr mCellAttr;
    /* 650 */ ObjDescEntry *mObjDescs[19];
    /* 69c */ s32 mUnk_69c;
    /* 6a0 */ ObjDescEntry *mAbilityObjDescs[19];
};
