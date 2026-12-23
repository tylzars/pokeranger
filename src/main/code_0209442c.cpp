#include "main/code_0209442c.h"
#include "main/code_02044fa8.h"
#include "main/code_02044ac8.h"
#include "main/code_020456cc.h"
#include "main/code_02047210.h"
#include "main/code_02006dbc.h"
#include "main/code_02090d04.h"
#include "main/code_02091280.h"
#include "main/code_0200568c.h"
#include "main/code_0209b0fc.h"
#include "main/code_02095958.h"
#include "main/code_020951d8.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02092d04.h"
#include "main/code_020058f0.h"
#include "main/code_02090a0c.h"
#include "main/code_02006fb8.h"
#include "main/code_02006fc8.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_020b7ac8.h"
#include "main/code_02006e80.h"
#include "main/code_020075cc.h"
#include "main/code_02045bc0.h"
#include "main/code_0209215c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020935ec.h"
#include "main/code_020346f0.h"
#include "main/code_02044bd4.h"
#include "main/code_02090c28.h"
#include "main/code_0206fd84.h"
#include "main/code_02059db8.h"
#include "main/code_02058828.h"

#pragma thumb off

inline MapFgmHandle::MapFgmHandle() {
    mList = 0;
    mPrevHandle = 0;
    mNextHandle = 0;
    mVolume = 127;
}

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}

static char gYakumonoStandObjDescName[] = "standObjDesc";
static char gYakumonoShakeObjDescName[] = "shakeObjDesc";
static char gYakumonoCut2ObjDescName[] = "cut2ObjDesc";
static char gYakumonoPushObjDescName[] = "pushObjDesc";
static char gYakumonoAliveObjDescName[] = "aliveObjDesc";
static char gYakumonoCut1ObjDescName[] = "cut1ObjDesc";
static char gYakumonoActionObjDescName[] = "actionObjDesc";
static char gYakumonoBreakObjDescName[] = "breakObjDesc";
static char gYakumonoAttack1ObjDescName[] = "attack1ObjDesc";
static char gYakumonoSleepObjDescName[] = "sleepObjDesc";
static char gYakumonoHoverObjDescName[] = "hoverObjDesc";
static char gYakumonoBoroObjDescName[] = "boroObjDesc";
static char gYakumonoPukaObjDescName[] = "pukaObjDesc";
static char gYakumonoDislikeObjDescName[] = "dislikeObjDesc";
static char gYakumonoAction2ObjDescName[] = "action2ObjDesc";
static char gYakumonoAction3ObjDescName[] = "action3ObjDesc";
static char gYakumonoAbilityObjDescName[] = "abilityObjDesc";
static const ObjDescName gYakumonoObjDescNames[19] = {
    {0, gYakumonoStandObjDescName},    {1, gYakumonoShakeObjDescName},    {2, gYakumonoCut1ObjDescName},
    {3, gYakumonoCut2ObjDescName},     {4, gYakumonoAliveObjDescName},    {5, gYakumonoPushObjDescName},
    {6, gYakumonoBreakObjDescName},    {7, gYakumonoActionObjDescName},   {8, gYakumonoActionObjDescName},
    {9, gYakumonoHoverObjDescName},    {10, gYakumonoAttack1ObjDescName}, {11, gYakumonoBoroObjDescName},
    {12, gYakumonoPukaObjDescName},    {13, gYakumonoSleepObjDescName},   {14, gYakumonoDislikeObjDescName},
    {15, gYakumonoAction2ObjDescName}, {16, gYakumonoAction2ObjDescName}, {17, gYakumonoAction3ObjDescName},
    {18, gYakumonoAction3ObjDescName},
};
char *gCharacterObjDescNames[8] = {gYakumonoStandObjDescName,   "stand_abilityObjDesc", gYakumonoAbilityObjDescName,
                                   gYakumonoAbilityObjDescName, "ability_standObjDesc", "stand_hoverObjDesc",
                                   gYakumonoHoverObjDescName,   "hover_standObjDesc"};

MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId) {
    if (map != 0 && map->mSpawnMgr != 0) {
        return (MapObjectSpawnView *) GetObjectSpawn(map->mSpawnMgr, spawnId);
    }
    return 0;
}

s32 IsMapSpawnYakumono(Map *map, s32 spawnId) {
    if (spawnId != -1 && map->mSpawnMgr != 0) {
        return IsYakumonoSpawn(map->mSpawnMgr, spawnId);
    }
    return 0;
}

inline Shadow::Shadow(s32 a) {
    InitShadow(this, a);
}

inline YakumonoCommandRunner::YakumonoCommandRunner() {
    ResetYakumonoCommands(this);
}

static inline int IsInitSelfSpawning(const Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != 0) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

enum Unk02094888A { Unk02094888A_0 };

static inline YakumonoListEntry *func_02094888_inline2(YakumonoCsv *csv, Unk02094888A index) {
    return csv->mYakumonoList[index].mEntry;
}

static inline YakumonoRow *func_02094888_inline3(YakumonoCsv *csv, Unk02094888A index) {
    return &csv->mYakumono[index];
}

Yakumono::Yakumono(MapObjectSpawnParams *b, Map *c)
    : Character(c), mListHead(0), mPrev(0), mNext(0), mShadow(0), mHitEnabled(0), mTriggeredByPlayer(0),
      mSpawnsChosen(0), mAutoReactTimerDisabled(0), mSegmentChain(0), mActionId(0), mUnk_504(0), mHitTypeBits(0),
      mState(YAKUMONO_STATE_REST), mAutoReactTimer(0), mReaction(0), mShakeX(0), mShakeZ(0), mSecondBillboard(0),
      mScatterFrames(0), mCellOverrides(0), mUnk_69c(0) {
    mYakumonoId = b->mObjectId;
    mSpawnMapId = b->mSpawnMapId;
    mSpawnId = b->mSpawnId;
    for (int i = 0; i < 3; i++) {
        mScatterBillboards[i] = 0;
    }
    if (c != 0) {
        Yakumono **h = &c->mYakumonoList.mHead;
        mNext = *h;
        if (mNext != 0) {
            mNext->mPrev = this;
        }
        mPrev = 0;
        mListHead = h;
        *h = this;
    }
    mObjectData = FindMapObjectData(gMapObjectRecords, mSpawnMapId, mSpawnId);
    if (mObjectData != 0) {
        if (mYakumonoId != mObjectData->mYakumonoId) {
            mYakumonoId = mObjectData->mYakumonoId;
        }
    } else {
        mObjectData = FindOrAddMapObjectData(gMapObjectRecords, mSpawnMapId, mSpawnId);
        if (mObjectData != 0) {
            mObjectData->mYakumonoId = mYakumonoId;
            mObjectData->mUnk_04 = 0;
        }
    }
    mListEntry = func_02094888_inline2(gYakumonoCsv, (Unk02094888A) mYakumonoId);
    if (mListEntry != 0 && mListEntry->mYakumonoIndex != 0) {
        mYakumonoData = &gYakumonoCsv->mYakumono[mListEntry->mYakumonoIndex];
    } else {
        mYakumonoData = 0;
    }
    if (mYakumonoData != 0 && mYakumonoData->mDrawDesc != 0) {
        mDrawDesc = mYakumonoData->mDrawDesc;
    } else if (mListEntry != 0) {
        mDrawDesc = mListEntry->mDrawDesc;
    } else {
        mDrawDesc = 0;
    }
    if (mDrawDesc != 0 && mDrawDesc->mUnk_1e != 0) {
        GetBillboardTexture(&(Billboard &) *this)->mFlags |= 0x20;
    }
    YakumonoListEntry *i2 = gYakumonoCsv->mYakumonoList[mYakumonoId].mEntry;
    const void *d;
    if (i2 == 0) {
        d = 0;
    } else {
        YakumonoDrawDesc *j = func_02094888_inline3(gYakumonoCsv, (Unk02094888A) i2->mYakumonoIndex)->mDrawDesc;
        d = j != 0 ? j->mFileName : 0;
        if (d == 0) {
            j = i2->mDrawDesc;
            d = j != 0 ? j->mFileName : 0;
        }
    }
    if (d != 0) {
        if (LoadObjDescEntries((CachedDataFileRef *) &mUnk_45c, d, gYakumonoObjDescNames, 19, GetObjDescs()) == 0) {
            LoadObjDescEntries((CachedDataFileRef *) &mUnk_45c, "kanban.dat", gYakumonoObjDescNames, 19, GetObjDescs());
        }
        ObjDescEntry **q = GetObjDescs();
        AllocBillboardDescTexture(this, q, 19, 1);
    } else {
        for (int i = 0; i < 19; i++) {
            mObjDescs[i] = 0;
        }
    }
    SetBillboardColor(&(Billboard &) *this, 0x7fff);
    if (mDrawDesc != 0) {
        if (mDrawDesc->mAlpha != 31) {
            mAlpha = mDrawDesc->mAlpha;
        }
    }
    mPaletteRow = mYakumonoData != 0 ? mYakumonoData->mPaletteRow : mListEntry != 0 ? mListEntry->mUnk_0c : 0;
    if (mDrawDesc != 0) {
        if (mDrawDesc->mUnk_1d != 0) {
            mDrawFlags = mDrawFlags & ~4;
        }
    }
    s32 k;
    if (mDrawDesc != 0 && mDrawDesc->mScalePercent != 100) {
        k = (mDrawDesc->mScalePercent << 12) / 100;
    } else {
        k = 0x1000;
    }
    Vec3 v;
    SetVec(&v, k << 4, k << 4, 0x1000);
    mScale.x = v.x;
    mScale.y = v.y;
    Billboard::mScale.z = v.z;
    Vec3 w = b->mPosition;
    SetPosition(&w);
    mUnk_390.x = w.x;
    mUnk_390.y = w.y;
    mUnk_390.z = w.z;
    if (mDrawDesc != 0) {
        if (mDrawDesc->mAngleDegrees != 0) {
            mAngle = -((mDrawDesc->mAngleDegrees << 16) / 360);
        }
    }
    SetHeading(0x3244);
    mTurnPerFrame = 0x6488;
    InitYakumonoSegmentChain(this);
    mCharacterFlags = mCharacterFlags | 0x10;
    CollCommon::mFlags &= ~COLLISION_FLAG_ENABLED;
    mHitEnabled = 0;
    if (mListEntry != 0 && mListEntry->mUnk_21 != 0) {
        mBodyRadiusScale = 0x1000;
        mBodyRadius = mListEntry->mUnk_21 << 9;
        if (mListEntry->mUnk_22 != 0) {
            CollCommon::mTargetMask = 1;
            CollCommon::mFlags |= COLLISION_FLAG_ENABLED;
        }
        u32 *p = mListEntry->mHitTypes;
        if (p != 0) {
            for (; *p != 0; p++) {
                mHitTypeBits = mHitTypeBits | *p;
            }
            if (mHitTypeBits != 0) {
                mHitEnabled = 1;
            }
        }
    }
    if (IsInitSelfSpawning(this)) {
        mAutoReactTimer = RandomBelow(&gMapMgr->mRandom, 300) + 300;
    }
    if (mListEntry != 0) {
        if (mListEntry->mYakumonoIndex == 0 && mListEntry->mInitCommands != 0) {
            TryStartYakumonoCommands(this, 0, mListEntry->mInitCommands);
        } else if (mYakumonoData != 0 && mYakumonoData->mStartCommands != 0) {
            TryStartYakumonoCommands(this, 0, mYakumonoData->mStartCommands);
        }
    }
    mFacingMode = 0;
    if (mYakumonoData != 0) {
        SetYakumonoAction(this, mYakumonoData->mActionId);
    } else if (mListEntry != 0) {
        SetYakumonoAction(this, mListEntry->mRestActionId);
    }
    ((TPTargetCharacter &) *this).func_v2((s32) this);
    TPTarget::mTouchPriority = 4;
    if (mDrawDesc != 0) {
        switch (mDrawDesc->mTouchShape) {
            case YAKUMONO_TOUCH_NONE:
            default:
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 0);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags & ~2;
                break;
            case YAKUMONO_TOUCH_CIRCLE: {
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 1);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags | 2;
                u32 e = mDrawDesc->mTouchWidth;
                TPTarget::mTouchShape = 0;
                *(s32 *) &this->TPTarget::mTouchExtentX = e >> 1;
                break;
            }
            case YAKUMONO_TOUCH_RECT: {
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 1);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags | 2;
                u32 e = (u32) mDrawDesc->mTouchHeight >> 1;
                u32 f = (u32) mDrawDesc->mTouchWidth >> 1;
                TPTarget::mTouchShape = 1;
                TPTarget::mTouchExtentX = f;
                TPTarget::mTouchExtentY = e;
                break;
            }
        }
    } else {
        SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 0);
        TPTarget::mTouchFlags = TPTarget::mTouchFlags & ~2;
    }
    ClearYakumonoTotals(this);
    if (mDrawDesc != 0 && mDrawDesc->mHasShadow == 1) {
        SetShadowSize(&mShadow, (s32) (((s64) ((mDrawDesc->mShadowSize << 9) / 2) * k + 0x800) >> 12));
        mShadow.mHidden = 0;
    } else {
        mShadow.mHidden = 1;
    }
    OverrideYakumonoCells(this);
}

Yakumono::~Yakumono() {
    Yakumono **r4;
    s32 r;
    YakumonoObjectData *k = mObjectData;
    r4 = mListHead;
    if (k != 0 && k->mUnk_04 == 0) {
        s32 t = k->mYakumonoId;
        if (t == GetCharacterId() && mObjectData->mSpawnSlotId == -1) {
            RemoveMapObjectData(gMapObjectRecords, mObjectData);
        }
    }
    if (mSecondBillboard != 0) {
        FreeBillboard(gBillboardPool, mSecondBillboard);
    }
    SegmentChain *p = mSegmentChain;
    if (p != 0) {
        delete p;
    }
    for (s32 i = 0; i < 3; i++) {
        if (mScatterBillboards[i] != 0) {
            FreeBillboard(gBillboardPool, mScatterBillboards[i]);
        }
    }
    r = RestoreYakumonoCells(this);
    if (r4 != 0) {
        if (mPrev != 0) {
            mPrev->mNext = mNext;
        }
        if (mNext != 0) {
            mNext->mPrev = mPrev;
        }
        if (*mListHead == this) {
            *mListHead = mNext;
        }
        mListHead = 0;
    }
    if (r != 0 && r4 != 0) {
        for (Yakumono *q = *r4; q != 0; q = q->mNext) {
            OverrideYakumonoCells(q);
        }
    }
    ResetYakumonoCommands(&mCommandRunner);
}

s32 Yakumono::IsPointInView(Vec3 *a, s32 b) {
    if (MapAccess::mUnk_00 != 0) {
        if (mDrawDesc != 0) {
            Vec3 v = *a;
            v.x += mDrawDesc->mViewOffsetX << 9;
            v.z -= mDrawDesc->mViewOffsetZ << 9;
            return IsBoxInMapView(MapAccess::mUnk_00, &v, mDrawDesc->mViewExtentX, mDrawDesc->mViewExtentY);
        }
        return Character::IsPointInView(a, 0x9470);
    }
    return 1;
}

Vec3 *GetYakumonoMovePosition(Yakumono *yakumono) {
    if (HasYakumonoSegmentChain(yakumono) == 0) {
        return &yakumono->mPos;
    }
    return GetOldestTrailPoint(yakumono->mSegmentChain);
}

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position) {
    if (HasYakumonoSegmentChain(yakumono)) {
        ExtendTrailOldEndTo(yakumono->mSegmentChain, position);
    } else {
        yakumono->SetPosition(position);
    }
}
