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
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 127;
}

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}

static char data_020eb95c[] = "standObjDesc";
static char data_020eb938[] = "pushObjDesc";
static char data_020eb92c[] = "cut2ObjDesc";
static char data_020eb950[] = "pukaObjDesc";
static char data_020eb96c[] = "shakeObjDesc";
static char data_020eb914[] = "boroObjDesc";
static char data_020eb97c[] = "aliveObjDesc";
static char data_020eb920[] = "cut1ObjDesc";
static char data_020eb9bc[] = "actionObjDesc";
static char data_020eb98c[] = "breakObjDesc";
static char data_020eba0c[] = "attack1ObjDesc";
static char data_020eb99c[] = "hoverObjDesc";
static char data_020eb9ac[] = "sleepObjDesc";
static char data_020eb9cc[] = "dislikeObjDesc";
static char data_020eb9dc[] = "action2ObjDesc";
static char data_020eb9ec[] = "action3ObjDesc";
static char data_020eb9fc[] = "abilityObjDesc";
char *data_020eba74[8] = {data_020eb95c,          "stand_abilityObjDesc", data_020eb9fc, data_020eb9fc,
                          "ability_standObjDesc", "stand_hoverObjDesc",   data_020eb99c, "hover_standObjDesc"};
static const Unk020054e0B data_020de4b0[19] = {
    {0, data_020eb95c},  {1, data_020eb96c},  {2, data_020eb920},  {3, data_020eb92c},  {4, data_020eb97c},
    {5, data_020eb938},  {6, data_020eb98c},  {7, data_020eb9bc},  {8, data_020eb9bc},  {9, data_020eb99c},
    {10, data_020eba0c}, {11, data_020eb914}, {12, data_020eb950}, {13, data_020eb9ac}, {14, data_020eb9cc},
    {15, data_020eb9dc}, {16, data_020eb9dc}, {17, data_020eb9ec}, {18, data_020eb9ec},
};

Unk020935ecB *func_02095104(Map *a, s32 b) {
    if (a != 0 && a->mUnk_19e4 != 0) {
        return (Unk020935ecB *) GetObjectSpawn(a->mUnk_19e4, b);
    }
    return 0;
}

s32 func_020950cc(Map *a, s32 b) {
    if (b != -1 && a->mUnk_19e4 != 0) {
        return IsYakumonoSpawn(a->mUnk_19e4, b);
    }
    return 0;
}

inline Shadow::Shadow(s32 a) {
    InitShadow(this, a);
}

inline YakumonoCommandRunner::YakumonoCommandRunner() {
    func_0209587c(this);
}

static inline int func_02094888_inline(const Yakumono *a) {
    int r = 0;
    YakumonoListEntry *p = a->mListEntry;
    if (p != 0) {
        if (p->mAutoReacts != 0) {
            r = 1;
        }
    }
    return r;
}

enum Unk02094888A { Unk02094888A_0 };

static inline YakumonoListEntry *func_02094888_inline2(YakumonoCsv *a, Unk02094888A b) {
    return a->mYakumonoList[b].mEntry;
}

static inline Unk020f4734B *func_02094888_inline3(YakumonoCsv *a, Unk02094888A b) {
    return &a->mYakumono[b];
}

Yakumono::Yakumono(Unk02040018R *b, Map *c)
    : Character(c), mListHead(0), mPrev(0), mNext(0), mShadow(0), mHitEnabled(0), mTriggeredByPlayer(0),
      mSpawnsChosen(0), mAutoReactTimerDisabled(0), mSegmentChain(0), mActionId(0), mUnk_504(0), mHitTypeBits(0),
      mState(YAKUMONO_STATE_REST), mAutoReactTimer(0), mReaction(0), mShakeX(0), mShakeZ(0), mSecondBillboard(0),
      mScatterFrames(0), mCellOverrides(0), mUnk_69c(0) {
    mYakumonoId = b->mUnk_00;
    mSpawnMapId = b->mUnk_10;
    mSpawnId = b->mUnk_12;
    for (int i = 0; i < 3; i++) {
        mScatterBillboards[i] = 0;
    }
    if (c != 0) {
        Yakumono **h = &c->mUnk_19a0.mUnk_0000;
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
    if (mYakumonoData != 0 && mYakumonoData->mUnk_10 != 0) {
        mDrawDesc = mYakumonoData->mUnk_10;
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
        YakumonoDrawDesc *j = func_02094888_inline3(gYakumonoCsv, (Unk02094888A) i2->mYakumonoIndex)->mUnk_10;
        d = j != 0 ? j->mFileName : 0;
        if (d == 0) {
            j = i2->mDrawDesc;
            d = j != 0 ? j->mFileName : 0;
        }
    }
    if (d != 0) {
        if (func_020054e0((CachedDataFileRef *) &mUnk_45c, d, data_020de4b0, 19, func_020023fc()) == 0) {
            func_020054e0((CachedDataFileRef *) &mUnk_45c, "kanban.dat", data_020de4b0, 19, func_020023fc());
        }
        Unk02007048B **q = func_020023fc();
        func_02005450(this, q, 19, 1);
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
    mUnk_87 = mYakumonoData != 0 ? mYakumonoData->mUnk_14 : mListEntry != 0 ? mListEntry->mUnk_0c : 0;
    if (mDrawDesc != 0) {
        if (mDrawDesc->mUnk_1d != 0) {
            mUnk_84 = mUnk_84 & ~4;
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
    mUnk_70.x = v.x;
    mUnk_70.y = v.y;
    Billboard::mUnk_70.z = v.z;
    Vec3 w = b->mUnk_04;
    func_02002474(&w);
    mUnk_390.x = w.x;
    mUnk_390.y = w.y;
    mUnk_390.z = w.z;
    if (mDrawDesc != 0) {
        if (mDrawDesc->mAngleDegrees != 0) {
            mUnk_80 = -((mDrawDesc->mAngleDegrees << 16) / 360);
        }
    }
    func_02002494(0x3244);
    mUnk_3dc = 0x6488;
    func_02094104(this);
    mCharacterFlags = mCharacterFlags | 0x10;
    CollCommon::mFlags &= ~COLLISION_FLAG_ENABLED;
    mHitEnabled = 0;
    if (mListEntry != 0 && mListEntry->mUnk_21 != 0) {
        mUnk_3e4 = 0x1000;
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
    if (func_02094888_inline(this)) {
        mAutoReactTimer = RandomBelow(&data_020f44bc->mUnk_04, 300) + 300;
    }
    if (mListEntry != 0) {
        if (mListEntry->mYakumonoIndex == 0 && mListEntry->mInitCommands != 0) {
            TryStartYakumonoCommands(this, 0, mListEntry->mInitCommands);
        } else if (mYakumonoData != 0 && mYakumonoData->mUnk_18 != 0) {
            TryStartYakumonoCommands(this, 0, mYakumonoData->mUnk_18);
        }
    }
    mUnk_404 = 0;
    if (mYakumonoData != 0) {
        SetYakumonoAction(this, mYakumonoData->mUnk_16);
    } else if (mListEntry != 0) {
        SetYakumonoAction(this, mListEntry->mRestActionId);
    }
    ((TPTargetCharacter &) *this).func_v2((s32) this);
    TPTarget::mUnk_14 = 4;
    if (mDrawDesc != 0) {
        switch (mDrawDesc->mTouchShape) {
            case YAKUMONO_TOUCH_NONE:
            default:
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 0);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c & ~2;
                break;
            case YAKUMONO_TOUCH_CIRCLE: {
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c | 2;
                u32 e = mDrawDesc->mTouchWidth;
                TPTarget::mUnk_10 = 0;
                *(s32 *) &this->TPTarget::mUnk_24 = e >> 1;
                break;
            }
            case YAKUMONO_TOUCH_RECT: {
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c | 2;
                u32 e = (u32) mDrawDesc->mTouchHeight >> 1;
                u32 f = (u32) mDrawDesc->mTouchWidth >> 1;
                TPTarget::mUnk_10 = 1;
                TPTarget::mUnk_24 = f;
                TPTarget::mUnk_26 = e;
                break;
            }
        }
    } else {
        SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 0);
        TPTarget::mUnk_0c = TPTarget::mUnk_0c & ~2;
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
        if (t == func_020022a4() && mObjectData->mSpawnSlotId == -1) {
            RemoveMapObjectData(gMapObjectRecords, mObjectData);
        }
    }
    if (mSecondBillboard != 0) {
        FreeBillboard(gBillboardPool, mSecondBillboard);
    }
    SegmentChain *p = mSegmentChain;
    if (p != 0) {
        if (p != 0) {
            ReleaseSegmentChain(p);
            FreeSegmentChain(p);
        }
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
    func_0209587c(&mCommandRunner);
}

s32 Yakumono::func_020043f4(Vec3 *a, s32 b) {
    if (MapAccess::mUnk_00 != 0) {
        if (mDrawDesc != 0) {
            Vec3 v = *a;
            v.x += mDrawDesc->mViewOffsetX << 9;
            v.z -= mDrawDesc->mViewOffsetZ << 9;
            return func_0204fe90(MapAccess::mUnk_00, &v, mDrawDesc->mViewExtentX, mDrawDesc->mViewExtentY);
        }
        return Character::func_020043f4(a, 0x9470);
    }
    return 1;
}

Vec3 *func_02094474(Yakumono *a) {
    if (func_020942a0(a) == 0) {
        return &a->mUnk_384;
    }
    return GetOldestTrailPoint(a->mSegmentChain);
}

void func_0209442c(Yakumono *a, Vec3 *b) {
    if (func_020942a0(a)) {
        ExtendTrailOldEndTo(a->mSegmentChain, b);
    } else {
        a->func_02002474(b);
    }
}
