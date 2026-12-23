#pragma thumb off

#include "main/code_02047210.h"
#include "main/code_02003260.h"
#include "main/code_0205a898.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205e7f4.h"
#include "main/code_02053f70.h"
#include "main/code_02006e80.h"
#include "main/code_0201c21c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_02065784.h"
#include "main/code_020075cc.h"
#include "fixed_vector_math_4.h"
#include "main/code_02058828.h"
#include "main/code_02021cc0.h"
#include "main/code_02059db8.h"
#include "main/code_020027b8.h"
#include "main/code_02007bc4.h"
#include "main/code_02057210.h"
#include "main/code_0205f2c4.h"
#include "main/code_020649b8.h"
#include "main/code_020079d4.h"
#include "main/code_0202c6c8.h"
#include "main/code_01ff8000.h"
#include "main/code_020b11c4.h"
#include "main/code_020b6508.h"
#include "main/code_020b20b0.h"
#include "fixed_vector_math.h"
#include "registers.h"
#include "main/code_0206fd84.h"
#include "main/code_02065244.h"
#include "main/code_0206576c.h"
#include "main/code_020657c4.h"
#include "main/code_0206bfb4.h"
#include "main/code_020904dc.h"
#include "main/code_02090d04.h"
#include "main/code_020af688.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_02096248.h"
#include "main/code_020346f0.h"
#include "main/code_0209b2f0.h"
#include "main/code_0201b854.h"
#include "main/code_02056854.h"
#include "main/code_020148d4.h"
#include "main/code_0201dba4.h"
#include "main/code_020147d4.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202c42c.h"
#include "main/code_0201f8d4.h"
#include "main/code_02064440.h"
#include "main/code_02064824.h"
#include "main/code_0202cb30.h"
#include "main/code_02004768.h"
#include "main/code_02007818.h"
#include "main/code_02028da8.h"
#include "main/code_02001afc.h"
#include "main/code_0209aaf8.h"
#include "main/code_02098a3c.h"
#include "main/code_0201a3d8.h"
#include "main/code_02097e70.h"
#include "main/code_02097f4c.h"
#include "main/code_0209abc0.h"
#include "main/code_02048acc.h"
#include "main/code_020b2bb8.h"
#include "code_020c1504.h"
#include "main/code_020426f4.h"
#include "main/code_0204307c.h"
#include "main/code_0203336c.h"
#include "main/code_020a5c54.h"
#include "main/code_0206facc.h"
#include "types.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201a2f0.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02053a20.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201f150.h"
#include "main/code_020b44a0.h"
#include "main/code_0201a654.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"
#include "main/code_0200db4c.h"

inline Unk02048accH::Unk02048accH() {
    u32 t = OS_GetTick() | 1;
    mSeed = t;
    mValue = t;
}

inline GlobalCollisionList::~GlobalCollisionList() {
    gCollisionListPointer = 0;
}

static const DamageEffectParams gDamageEffectParams[5] = {{0, 0, 0}, {4, 16, 1}, {8, 32, 1}, {12, 48, 1}, {16, 64, 1}};

static const MapFgmSequenceParams gMapFgmSequences[7] = {
    {1, {0, 74, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 74, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3, {0, 73, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 73, 0, 0, 0, 0, 0, 0, 0, 0}},
    {5, {0, 69, 80, 73, 0, 0, 0, 0, 0, 0}, {0, 73, 65, 69, 0, 0, 0, 0, 0, 0}},
    {7, {0, 68, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 68, 0, 0, 0, 0, 0, 0, 0, 0}},
    {9, {0, 144, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 145, 0, 0, 0, 0, 0, 0, 0, 0}},
    {6, {20, 69, 70, 73, 190, 73, 40, 69, 40, 65535}, {20, 69, 70, 73, 190, 73, 40, 69, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};

GlobalCollisionList gCollisionList;
MapMgr *gMapMgr = 0;

static inline BOOL IsMapParamsArrowsOff(MapParams *params) {
    if (params != 0) {
        return params->mExtrasDisabled != 0;
    }
    return FALSE;
}

static inline BOOL IsMapParamsFgmKept(MapParams *a) {
    if (a != 0) {
        return a->mPlayerActionsDisabled != 0;
    }
    return FALSE;
}

static inline BOOL IsMapMissionVariableSet(u32 variableId) {
    if (GetVariable(gMissionState, variableId) > 0) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsMapSpeciesCaptured(u8 *captureCounts, s32 i) {
    if (captureCounts != 0) {
        return (captureCounts[i] & 1) > 0;
    }
    return FALSE;
}

Map::Map(Unk0201c46cA *a, SaveData *b, s32 c, s32 d, s32 e)
    : MapData(a->mMapId), mFgmList(0, 127), mWeather(this), mCharacterList(0), mPokemonList(0),
      mEffectMgr(c, d, e, &mHitAreas), mMapBg(0), mSecondMapBg(0), mCaptureLine(0), mFgmFadeState(0), mFgmFadeTimer(0),
      mFgmFadeDelayTimer(0), mFgmVolume(0x7f000), mDrawHidden(0), mMosaicShakeActive(0), mRevealsHiddenPokemon(0),
      mIsCompe(a->mIsCompe), mDarkTintRequested(0), mDarkTintActive(0), mGrayTintOn(0), mDimRequested(0), mDimActive(0),
      mUpdateDisabled(0), mRefCount(1), mMosaicShakeFrames(0), mFgmSequenceActive(0), mUpdateMode(a->mUpdateMode),
      mEventCount(0), mEvents(0), mYakumonoMessageCount(0), mYakumonoMessages(0) {
    s32 f;
    MapCellOverride *p;
    s32 g;
    s32 k;
    MapBgParams s;
    ConstructColorFadeEx(&mColorFades[0], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[1], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[2], 0x7fff, 0);
    ConstructColorFadeEx(&mColorFades[3], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[4], 0x7fff, 0);
    mSpecial = 0;
    BindFgmList();
    if (a->mUnk_0e == 0) {
        if (mMapId == 264) {
            if (GetVariable(gMissionState, 0x100069) > 0) {
                SetMapDarkTint(this, 1, 0, 0xffff);
            }
        }
    }
    if (a->mUnk_0e == 0) {
        switch (mMapId) {
            case 108:
                break;
            case 114:
            case 115:
            case 118:
            case 119:
                if (GetVariable(gMissionState, 0x100072) > 0) {
                    SetMapGrayTint(this, 1, 0, 0xffff);
                }
                break;
            case 109:
            case 110:
            case 111:
            case 112:
            case 113:
            case 116:
            case 120:
                if (GetVariable(gMissionState, 0x100071) > 0) {
                    SetMapGrayTint(this, 1, 0, 0xffff);
                }
                break;
            case 117:
            case 124:
            case 125:
                if (GetVariable(gMissionState, 0x100079) > 0) {
                    SetMapGrayTint(this, 1, 0, 0xffff);
                }
                break;
        }
    }
    if (mCollHeader != 0) {
        mCellOverrides = (MapCellOverride *) AllocBlock(0xa000);
        p = mCellOverrides;
        for (g = 0; g < 0x800; g++) {
            p->mPrev = p - 1;
            p->mNext = p + 1;
            p++;
        }
        mCellOverrides->mPrev = 0;
        mCellOverrides[0x7ff].mNext = 0;
        mFreeCellOverrides = mCellOverrides;
    } else {
        mCellOverrides = 0;
        mFreeCellOverrides = 0;
    }
    mParams = &gMapMgr->mMapParams[a->mMapId];
    s.mIsBlank = 0;
    s.mBgNumber = 3;
    s.mPriority = 2;
    s.mChars = mBgParts[0].mChars;
    s.mCharsSize = mBgParts[0].mCharsSize;
    s.mTileBytes = 0x40;
    s.mPalette = mBgParts[0].mPalette;
    s.mPaletteSize = mBgParts[0].mPaletteSize;
    s.mScreenMap = mBgParts[0].mScreenMap;
    s.mMapWidth = mBgParts[0].mMapWidth;
    s.mMapHeight = mBgParts[0].mMapHeight;
    s.mMapCellWidth = mMapCellWidth;
    s.mMapCellHeight = mMapCellHeight;
    s.mCellTiles = mCellTiles;
    s.mAnimScripts = mAnimScripts;
    s32 v = gGameData->mPlayerCount;
    s.mAnimsWriteCopies = v > 1 && a->mReusesLoadedMap == 0;
    mMapBg = new MapBg(&s);
    if (mParams->mSecondBgKind != 0 && mBgParts[1].mChars != 0) {
        s.mIsBlank = 0;
        s.mBgNumber = 2;
        if (mParams->mSecondBgKind == 1) {
            s.mPriority = 1;
        } else {
            s.mPriority = 3;
        }
        s.mChars = mBgParts[1].mChars;
        s.mCharsSize = mBgParts[1].mCharsSize;
        s.mTileBytes = 0x40;
        s.mPalette = mBgParts[1].mPalette;
        s.mPaletteSize = mBgParts[1].mPaletteSize;
        s.mScreenMap = mBgParts[1].mScreenMap;
        s.mMapWidth = mBgParts[1].mMapWidth;
        s.mMapHeight = mBgParts[1].mMapHeight;
    } else {
        s.mIsBlank = 1;
        s.mBgNumber = 2;
        s.mPriority = 3;
    }
    mSecondMapBg = new MapBg(&s);
    s32 h = 0;
    if (mMapId == 112) {
        if (IsMapMissionVariableSet(0x100071)) {
            h = 1;
        }
    }
    s32 i = 0;
    if (mMapId == 115) {
        if (IsMapMissionVariableSet(0x100072)) {
            i = 1;
        }
    }
    if (h == 0 && i == 0) {
        u8 *x = FindDataFileEntry(mData, "BgAnimDefault");
        if (x == 0) {
            x = FindDataFileEntry(mData, "DEFAULT");
        }
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "BgAnimDefault2");
        if (x == 0) {
            x = FindDataFileEntry(mData, "DEFAULT2");
        }
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT3");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT4");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT5");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT6");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT7");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT8");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT9");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT10");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
        x = FindDataFileEntry(mData, "DEFAULT11");
        if (x != 0) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) x);
        }
    }
    if (mMapId == 199) {
        if (GetVariable(gMissionState, 0x10006e) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == 108) {
        if (GetVariable(gMissionState, 0x10006f) > 0) {
            StartMapAnimByIndex(this, 7);
        }
    } else if (mMapId == 124) {
        if (GetVariable(gMissionState, 0x100070) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == 156) {
        if (GetVariable(gMissionState, 0x100074) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == 70) {
        if (GetVariable(gMissionState, 0x100075) > 0) {
            StartMapAnimByIndex(this, 5);
        }
    }
    InitSizeAndOrigin();
    mLookAtInMap.x = 0x10000;
    mLookAtInMap.y = 0;
    mLookAtInMap.z = 0xc000;
    VEC_Add(&mOrigin, &mLookAtInMap, &mLookAt);
    if (mParams->mExtrasDisabled == 0) {
        mArrows = new MapArrows(this);
    } else {
        mArrows = 0;
    }
    g = mCollEntryCount;
    if (g > 0) {
        mCollEntryEnabled = (u8 *) AllocBlock(g);
        for (s32 j = 0; j < g; j++) {
            mCollEntryEnabled[j] = 1;
        }
    } else {
        mCollEntryEnabled = 0;
    }
    if (mCollEntryEnabled != 0) {
        if (mMapId == 45) {
            mCollEntryEnabled[1] = 0;
        }
        for (k = 0; k < g; k++) {
            MapCollEntry *m = GetMapCollEntry(k);
            if (m != 0) {
                if (m->mKind == 100) {
                    mCollEntryEnabled[k] = 0;
                }
            }
        }
    }
    if (mParams->mExtrasDisabled == 0) {
        mSpeciesCaptureCounts = (u8 *) AllocBlock(0xd6);
        if (mSpeciesCaptureCounts != 0) {
            for (s32 j = 0; j < 0xd6; j++) {
                mSpeciesCaptureCounts[j] = IsMapSpeciesCaptured(mSpeciesCaptureCounts, j);
            }
        }
    } else {
        mSpeciesCaptureCounts = 0;
    }
    u8 *x = 0;
    if (a->mUnk_0e != 0) {
        if (a->mIsFreeMode != 0) {
            x = FindDataFileEntry(mData, "freemode");
        } else if (a->mUsesCommonEntry != 0) {
            x = FindDataFileEntry(mData, "common");
        } else if (a->mMapMissionId != -1) {
            MissionSpawnEntry *t = (MissionSpawnEntry *) FindDataFileEntry(mData, "mission");
            if (t != 0) {
                for (; t->mMissionId != -1; t++) {
                    if (t->mMissionId == a->mMapMissionId) {
                        x = t->mSpawnList;
                        break;
                    }
                }
            }
        }
    } else {
        s32 w = a->mMapMissionId;
        if (w == 0) {
            x = FindDataFileEntry(mData, "freemode");
        } else if (w != -1) {
            MissionSpawnEntry *t = (MissionSpawnEntry *) FindDataFileEntry(mData, "mission");
            if (t != 0) {
                for (; t->mMissionId != -1; t++) {
                    if (t->mMissionId == w) {
                        x = t->mSpawnList;
                        break;
                    }
                }
            }
        }
        if (x == 0) {
            x = FindDataFileEntry(mData, "common");
        }
    }
    if (NopGetSpawnSection(a->mMapId) != 0) {
        x = NopGetSpawnSection(a->mMapId);
    }
    mSpawnMgr = new MapSpawnMgr(this, (MapObjectSpawnList *) x, b);
    mSpecial = CreateMapSpecial(this, b);
    if (h != 0 || i != 0) {
        if (mSpecial != 0) {
            mSpecial->SetFlowKindSpeed(0, 0);
        }
        if (mSpecial != 0) {
            mSpecial->SetFlowKindSpeed(1, 0);
        }
        if (mSpecial != 0) {
            mSpecial->SetFlowKindSpeed(2, 0);
        }
        if (mSpecial != 0) {
            mSpecial->SetFlowKindSpeed(3, 0);
        }
    }
    g = gMapMgr->mEventCount;
    if (g > 0) {
        s32 f1 = 0;
        Unk02003260Q *k = gMapMgr->mEvents;
        for (s32 j = 0; j < g; j++) {
            Unk02003260Q *m = &k[j];
            if (m->mMapId == mMapId) {
                f1++;
            }
        }
        if (f1 > 0) {
            s32 q = 0;
            Unk02003260Q *l = (Unk02003260Q *) AllocBlock(f1 * 0x58);
            for (s32 j = 0; j < g; j++) {
                Unk02003260Q *m = &k[j];
                if (m->mMapId == mMapId) {
                    Unk02003260Q *n = &l[q];
                    n->mEventId = m->mEventId;
                    n->mMapId = m->mMapId;
                    n->mKind = m->mKind;
                    n->mCorners = m->mCorners;
                    q++;
                    n->mConditions = m->mConditions;
                }
            }
            mEvents = l;
            mEventCount = f1;
        }
    }
    g = gMapMgr->mYakumonoMessageCount;
    if (g > 0) {
        YakumonoMessage *k = gMapMgr->mYakumonoMessages;
        f = 0;
        for (s32 j = 0; j < g; j++) {
            YakumonoMessage *m = &k[j];
            if (m->mMapId == mMapId) {
                f++;
            }
        }
        if (f > 0) {
            s32 q = 0;
            YakumonoMessage *l = (YakumonoMessage *) AllocBlock(f * 0x3c);
            for (s32 j = 0; j < g; j++) {
                YakumonoMessage *m = &k[j];
                if (m->mMapId == mMapId) {
                    YakumonoMessage *n = &l[q];
                    n->mMessageId = m->mMessageId;
                    n->mMapId = m->mMapId;
                    n->mYakumonoId = m->mYakumonoId;
                    n->mCharacterId = m->mCharacterId;
                    n->mUnk_0a = m->mUnk_0a;
                    q++;
                    n->mUnk_0c = m->mUnk_0c;
                }
            }
            mYakumonoMessages = l;
            mYakumonoMessageCount = f;
        }
    }
    if (b != 0 && b->mMapState.mIsWritten != 0 && b->mMapState.mGrayTintOn != 0) {
        SetMapGrayTint(this, 1, 0, b->mMapState.mGrayTintColor);
    }
    if (b != 0 && b->mMapState.mShakePatternId != 0) {
        StartShakePattern(&mScreenShake, b->mMapState.mShakePatternId);
    }
    MapParams *z = mParams;
    if (!IsMapParamsArrowsOff(z) && !IsMapParamsFgmKept(z)) {
        mFgmFadeState = 2;
        mFgmFadeTimer = 0;
    }
    UnbindFgmList();
}

Map::~Map() {
    if (mSpeciesCaptureCounts != 0) {
        FreeBlock(mSpeciesCaptureCounts);
    }
    if (mMapBg != 0) {
        delete mMapBg;
    }
    if (mSecondMapBg != 0) {
        delete mSecondMapBg;
    }
    if (mSpawnMgr != 0) {
        delete mSpawnMgr;
    }
    if (mArrows != 0) {
        delete mArrows;
    }
    if (mSpecial != 0) {
        delete mSpecial;
    }
    if (mCellOverrides != 0) {
        FreeBlock(mCellOverrides);
    }
    if (mCollEntryEnabled != 0) {
        FreeBlock(mCollEntryEnabled);
    }
    if (mSequenceFgm.IsPlaying() != 0) {
        mSequenceFgm.Stop(0);
    }
    if (mEvents != 0) {
        FreeBlock(mEvents);
    }
    if (mYakumonoMessages != 0) {
        FreeBlock(mYakumonoMessages);
    }
}

void Map::SaveMapState(SaveData *a) {
    a->mMapState.mIsWritten = 1;
    a->mMapState.mMapId = mMapId;
    a->mMapState.mShakePatternId = 0;
    if (mScreenShake.mRandomShakeEnabled != 0 || mScreenShake.mPatternId != 0) {
        s32 t = mScreenShake.mPatternId;
        if ((u32) (t - 5) <= 3) {
            a->mMapState.mShakePatternId = t;
        }
    }
    if (mSpawnMgr != 0) {
        SaveMapCharacters(mSpawnMgr, a, this);
    }
    if (mSpecial != 0) {
        mSpecial->SaveState(&a->mMapState.mSpecialState);
    }
    if (mGrayTintOn != 0) {
        a->mMapState.mGrayTintOn = 1;
        a->mMapState.mGrayTintColor = mColorFades[1].mEndColor;
    } else {
        a->mMapState.mGrayTintOn = 0;
        a->mMapState.mGrayTintColor = 0x7fff;
    }
}

void Map::InitSizeAndOrigin() {
    mSize.x = mBgParts[0].mMapWidth << 12;
    mSize.y = 0;
    mSize.z = mBgParts[0].mMapHeight << 12;
    mOrigin = gMapMgr->FindFreeMapOrigin(&mSize);
}

void Map::UpdateMosaicShake() {
    if (mMosaicShakeActive != 0) {
        reg_G2_BG3CNT |= 0x40;
        if (mMosaicShakeFrames < 43) {
            s32 q = (mMosaicShakeFrames / 3) & 7;
            QueueCallTwoArgs(gCallQueue, 93, q, q);
        } else {
            QueueCallTwoArgs(gCallQueue, 93, 0, 0);
        }
        u8 t = mMosaicShakeFrames;
        if (t == 0) {
            StartShakePattern3(&mScreenShake);
        } else if (t == 50) {
            mRevealsHiddenPokemon = 1;
        } else if (t == 60) {
            ResetScreenShake(&mScreenShake);
        } else if (t > 60) {
            mMosaicShakeActive = 0;
            mRevealsHiddenPokemon = 0;
        }
        mMosaicShakeFrames = mMosaicShakeFrames + 1;
    }
}

s32 Map::GetFgmVolume() {
    return mFgmList.mVolume;
}

s32 Map::UpdateEffectsAndState() {
    if (mFgmSequenceActive != 0) {
        if (mFgmSequence.mUnk_00[0].mTimer != 0) {
            mFgmSequence.mUnk_00[0].mTimer = mFgmSequence.mUnk_00[0].mTimer - 1;
        } else {
            mSequenceFgm.Stop(0);
            if (mFgmSequence.mUnk_00[0].mFgmId != -1) {
                mSequenceFgm.Play(mFgmSequence.mUnk_00[0].mFgmId);
                for (s32 i = 0; i < 4; i++) {
                    mFgmSequence.mUnk_00[i].mTimer = mFgmSequence.mUnk_00[i + 1].mTimer;
                    mFgmSequence.mUnk_00[i].mFgmId = mFgmSequence.mUnk_00[i + 1].mFgmId;
                }
                mFgmSequence.mUnk_00[4].mTimer = 0;
                mFgmSequence.mUnk_00[4].mFgmId = 0;
                if (mFgmSequence.mUnk_00[0].mFgmId == 0) {
                    mFgmSequenceActive = 0;
                }
            } else {
                mFgmSequenceActive = 0;
            }
        }
    }
    AdvanceColorFade(&mColorFades[4]);
    AdvanceColorFade(&mColorFades[0]);
    if (mColorFades[0].mFadeTimer == 0) {
        mDarkTintActive = mDarkTintRequested;
    }
    u16 f = mColorFades[0].mColor;
    AdvanceColorFade(&mColorFades[1]);
    u16 g = mColorFades[1].mColor;
    s32 h;
    s32 i;
    s32 m;
    s32 n;
    s32 o;
    StartDivide((f & 31) * (g & 31), 31);
    h = (f & 0x3e0) >> 5;
    h *= (g & 0x3e0) >> 5;
    m = GetDivideQuotient();
    StartDivide(h, 31);
    i = (f & 0x7c00) >> 10;
    i *= (g & 0x7c00) >> 10;
    n = GetDivideQuotient();
    o = FX_DivS32(i, 31);
    u16 f2 = m | (n << 5) | (o << 10);
    AdvanceColorFade(&mColorFades[2]);
    if (mColorFades[2].mFadeTimer == 0) {
        mDimActive = mDimRequested;
    }
    g = mColorFades[2].mColor;
    StartDivide((f2 & 31) * (g & 31), 31);
    h = (f2 & 0x3e0) >> 5;
    h *= (g & 0x3e0) >> 5;
    m = GetDivideQuotient();
    StartDivide(h, 31);
    i = (f2 & 0x7c00) >> 10;
    i *= (g & 0x7c00) >> 10;
    n = GetDivideQuotient();
    o = FX_DivS32(i, 31);
    AdvanceColorFade(&mColorFades[3]);
    f = m | (n << 5) | (o << 10);
    g = mColorFades[3].mColor;
    StartDivide((f & 31) * (g & 31), 31);
    h = (f & 0x3e0) >> 5;
    h *= (g & 0x3e0) >> 5;
    m = GetDivideQuotient();
    StartDivide(h, 31);
    i = (f & 0x7c00) >> 10;
    i *= (g & 0x7c00) >> 10;
    n = GetDivideQuotient();
    o = FX_DivS32(i, 31);
    u16 c = m | (n << 5) | (o << 10);
    if (mMapBg != 0) {
        SetMapBgTintColor(mMapBg, c);
    }
    if (mSecondMapBg != 0) {
        SetMapBgTintColor(mSecondMapBg, c);
    }
    if (mSpecial != 0) {
        mSpecial->Update();
    }
    if (mArrows != 0) {
        UpdateMapArrowFacing(mArrows);
    }
    UpdateMosaicShake();
    return 0;
}

s32 Map::UpdateSpawns() {
    Map *p = gMapMgr->mCurrentMap;
    gMapMgr->mCurrentMap = this;
    if (mSpawnMgr != 0) {
        UpdateSpawnSlots(mSpawnMgr, this, 0);
    }
    gMapMgr->mCurrentMap = p;
    return 0;
}

void Map::AdvanceSpawnConditions() {
    if (mSpawnMgr != 0) {
        AdvanceSpawnGeneConditions(mSpawnMgr, this);
    }
}

s32 Map::UpdateAll() {
    s32 r = UpdateEffectsAndState();
    UpdateMapWeather(&mWeather);
    if (mUpdateDisabled != 0) {
        return r;
    }
    UpdateMapCharacters(&mCharacterList);
    NopMapBg(mMapBg);
    if (mSecondMapBg != 0) {
        NopMapBg(mSecondMapBg);
    }
    UpdatePokemonList(&mPokemonList);
    AdvanceAllYakumono(&mYakumonoList);
    UpdateAllItems(&mItemList);
    UpdateEffectMgr(&mEffectMgr);
    UpdateHitAreas(&mHitAreas);
    UpdateCollisions(&gCollisionList);
    UpdateScreenShake(&mScreenShake);
    MoveMapCharacters(&mCharacterList);
    UpdatePokemonMovement(&mPokemonList);
    UpdateMapCharactersAfterMove(&mCharacterList);
    PlacePokemonSprites(&mPokemonList);
    return r;
}

void Map::Animate() {
    AnimateMapCharacters(&mCharacterList);
    AnimatePokemonList(&mPokemonList);
    AnimateAllYakumono(&mYakumonoList);
    AnimateAllItems(&mItemList);
    AdvanceAllEffectsAtPlayRate(&mEffectMgr);
    AnimateMapWeather(&mWeather);
    if (mArrows != 0) {
        AnimateMapArrows(mArrows);
    }
}

s32 Map::UsesBlackDim() {
    return 1;
}

void Map::DrawWhiteDimPolygon() {
    s32 b = 0;
    u16 c;
    if (mDimActive != 0 || mDimRequested != 0) {
        if (UsesBlackDim() == 0) {
            b = mColorFades[2].mAlpha;
            c = mColorFades[2].mColor;
        }
    }
    if (b > 0) {
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_COLOR = c;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (b << 16);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

BOOL Map::DrawCoverPolygon() {
    s32 b = mColorFades[4].mAlpha;
    if (b > 0) {
        u32 d = 0x160000c0 | (b << 16);
        u16 c = mColorFades[4].mColor;
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_COLOR = c;
        reg_G3_POLYGON_ATTR = d;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0xf00a;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
        return TRUE;
    }
    return FALSE;
}

void Map::SetFirstMapBgScroll(s32 a, s32 b) {
    if (mMapBg != 0) {
        SetMapBgScroll(mMapBg, a, b);
    }
}

void Map::SetSecondMapBgScroll(s32 a, s32 b) {
    MapBg *p = mSecondMapBg;
    if (p == 0) {
        return;
    }
    MapParams *q = mParams;
    u16 c = q->mSecondBgWidthTiles;
    u16 d;
    if (c == 0 || (d = q->mSecondBgHeightTiles) == 0) {
        SetMapBgScroll(p, a, b);
        return;
    }
    s32 x = ((c * 8 - 256) << 12) / (mBgParts[0].mMapWidth * 8 - 256);
    s32 y = ((d * 8 - 192) << 12) / (mBgParts[0].mMapHeight * 8 - 192);
    SetMapBgScroll(p, (((a - 128) * x) >> 12) + 128, (((b - 96) * y) >> 12) + 96);
}

void Map::DrawAll(MapCamera *a) {
    s32 d = mLookAtInMap.x >> 9;
    s32 e = mLookAtInMap.z >> 9;
    SetFirstMapBgScroll(d, e);
    SetSecondMapBgScroll(d, e);
    AdvanceMapBgAnims(mMapBg);
    if (mSecondMapBg != 0) {
        AdvanceMapBgAnims(mSecondMapBg);
    }
    if (mDrawHidden == 0) {
        DrawWhiteDimPolygon();
        if (mDarkTintActive == 0) {
            if (a->SetupMapView(this) != 0) {
                SetupShadowDraw(gShadowMgr);
                DrawMapCharacterShadows(&mCharacterList);
                DrawPokemonShadows(&mPokemonList);
                DrawAllYakumonoShadows(&mYakumonoList);
                DrawQueuedShadows(gShadowMgr);
                a->ReleaseMapView();
            }
        }
        if (a->SetupMapView(this) != 0) {
            DrawMapCharacters(&mCharacterList);
            DrawPokemonList(&mPokemonList);
            DrawAllYakumono(&mYakumonoList);
            DrawAllItems(&mItemList);
            DrawAllEffects(&mEffectMgr, 0x7fff);
            a->ReleaseMapView();
        }
        if (a->SetupMapView(this) != 0) {
            DrawPokemonDiscs(&mPokemonList);
            DrawParticleEffects(&mEffectMgr, 0x7fff);
            a->ReleaseMapView();
        }
        DrawCoverPolygon();
        if ((mDimActive == 0 && mDimRequested == 0) || mWeather.mWCircle.mRunning != 0) {
            if (mSpecial != 0) {
                mSpecial->UpdateWeather();
            }
            DrawMapWeather(&mWeather);
        }
        if (mDimActive == 0 && mDimRequested == 0) {
            if (a->SetupMapView(this) != 0) {
                if (mArrows != 0) {
                    DrawMapArrows(mArrows);
                }
                a->ReleaseMapView();
            }
        }
        if (DrawCoverPolygon() != 0) {
            if (a->SetupMapView(this) != 0) {
                DrawFlaggedPokemon(&mPokemonList);
                a->ReleaseMapView();
            }
        }
    }
}

s32 Map::BindFgmList() {
    gMapFgmList = &mFgmList;
    return 1;
}

void Map::UnbindFgmList() {
    gMapFgmList = 0;
}

void Map::UpdateFgmVolume() {
    if (mFgmFadeState == 2) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0;
            mFgmFadeState = 0;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (-mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume < 0) {
                mFgmVolume = 0;
            }
        }
    } else if (mFgmFadeState == 1) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0x7f000;
            mFgmFadeState = 0;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (0x7f000 - mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume > 0x7f000) {
                mFgmVolume = 0x7f000;
            }
        }
    } else if (mFgmFadeState == 3) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0x3f000;
            mFgmFadeState = 0;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (0x3f000 - mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume < 0) {
                mFgmVolume = 0;
            } else if (mFgmVolume > 0x7f000) {
                mFgmVolume = 0x7f000;
            }
        }
    }
    s32 r = mFgmList.mVolume;
    s32 b = mColorFades[4].mAlpha;
    s32 v;
    if (b <= 0) {
        v = mFgmVolume >> 12;
    } else {
        v = (mFgmVolume * (30 - b) / 30) >> 12;
    }
    if (v < 0) {
        v = 0;
    } else if (v > 127) {
        v = 127;
    }
    if (r != v) {
        SetMapFgmListVolume(&mFgmList, v);
    }
}

void SetMapFgmPointVolumeScale(Map *map, s32 volume) {
    MapSpecial *special = map->mSpecial;
    if (special != 0) {
        s32 clampedVolume = (volume * 127) >> 12;
        if (clampedVolume < 0) {
            clampedVolume = 0;
        } else if (clampedVolume > 127) {
            clampedVolume = 127;
        }
        if (special->mFgmPoints != 0) {
            special->mFgmPoints->SetVolumeScale(clampedVolume);
        }
    }
}

Vec3 GetMapCollEntryCenter(Map *map, s32 entryIndex) {
    MapCollEntry *entry = map->GetMapCollEntry(entryIndex);
    Vec3 center = map->mOrigin;
    center.x = center.x + (((entry->mMinX + entry->mMaxX + 1) << 12) >> 1);
    center.z = center.z + (((entry->mMinZ + entry->mMaxZ + 1) << 12) >> 1);
    return center;
}

void SetMapCollEntryEnabled(Map *map, s32 entryIndex, s32 enabled) {
    if (map->mCollEntryEnabled != 0) {
        map->mCollEntryEnabled[entryIndex] = enabled;
    }
}

s32 IsMapCollEntryEnabled(Map *map, s32 entryIndex) {
    s32 isEnabled;
    if (gMissionState == 0 || GetVariable(gMissionState, 0x1000d6) != 1) {
        if (map->mCollEntryEnabled != 0) {
            isEnabled = map->mCollEntryEnabled[entryIndex];
        } else {
            isEnabled = 0;
        }
    } else {
        isEnabled = 0;
    }
    return isEnabled;
}

Vec3 GetMapRecordPosition(Map *map, MapRecord *mapRecord) {
    Vec3 pos = map->mOrigin;
    pos.x = pos.x + ((mapRecord->mOffsetX + (mapRecord->mCellX * 8 + 4)) << 9);
    pos.z = pos.z + ((mapRecord->mCellZ * 8 + 4 - mapRecord->mOffsetZ) << 9);
    return pos;
}

static inline MapTerrainRecord *GetMapTerrainAttrParams(u32 terrain) {
    MapMgr *mapMgr = gMapMgr;
    if (terrain != 0) {
        s32 i;
        for (i = 0; i < 32; i++) {
            if ((terrain & 1) != 0) {
                return &mapMgr->mAttrParams[i];
            }
            terrain >>= 1;
        }
    }
    return 0;
}

s32 GetMapRecordHeading(void *map, MapRecord *mapRecord) {
    s32 direction = mapRecord->mDirection;
    if (direction >= 0 && direction < 8) {
        s32 angle = -direction * 0xc91;
        if (angle < -0x3244) {
            return angle + 0x6488;
        }
        if (angle > 0x3244) {
            angle -= 0x6488;
        }
        return angle;
    }
    return 0x3244;
}

s32 GetMapTerrainHeight(void *map, u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != 0) {
        s32 height = attrParams->mHeight;
        if (height > 0) {
            return height;
        }
    }
    return 0;
}

s32 GetMapTerrainDepth(void *map, u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != 0) {
        s32 height = attrParams->mHeight;
        if (height < 0) {
            return -height;
        }
    }
    return 0;
}

s32 GetMapTerrainSpeedScale(void *map, u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != 0) {
        u16 speedScale = attrParams->mSpeedScale;
        if (speedScale != 1000) {
            return FX_DivS32(speedScale << 12, 1000);
        }
    }
    return 0x1000;
}

s32 GetMapTerrainAccelScale(void *map, u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != 0) {
        u16 accelScale = attrParams->mAccelScale;
        if (accelScale != 1000) {
            return FX_DivS32(accelScale << 12, 1000);
        }
    }
    return 0x1000;
}

s32 GetMapTerrainDecelScale(void *map, u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != 0) {
        u16 decelScale = attrParams->mDecelScale;
        if (decelScale != 1000) {
            return FX_DivS32(decelScale << 12, 1000);
        }
    }
    return 0x1000;
}

u32 FindMapSpawnTypeId(Map *map, u32 characterId) {
    if (map->mSpawnMgr == 0) {
        return 0;
    }
    return FindSpawnTypeId(map->mSpawnMgr, characterId);
}

u16 GetMapExtraTintColor(Map *mapSnatch) {
    return mapSnatch->mColorFades[3].mColor;
}

void StartMapExtraTint(Map *mapSnatch, u32 color, u32 frames) {
    StartColorFade(&mapSnatch->mColorFades[3], color, 31, frames);
}

u16 GetMapDarkTintColor(Map *mapSnatch) {
    return mapSnatch->mColorFades[0].mColor;
}

void Map::SetBgColorsInverted(u8 a) {
    if (mMapBg != 0) {
        SetMapBgColorsInverted(mMapBg, a);
    }
}

BOOL IsBoxInMapView(Map *map, Vec3 *center, int halfWidth, int halfHeight) {
    s32 x = center->x - map->mLookAt.x;
    s32 y = (center->z + center->y) - (map->mLookAt.z + map->mLookAt.y);
    if (x < 0) {
        x = -x;
    }
    if (x - (halfWidth << 9) < 0x10000) {
        if (y < 0) {
            y = -y;
        }
        if (y - (halfHeight << 9) < 0xc000) {
            return TRUE;
        }
    }
    return FALSE;
}

struct Unk0204fe18A {
    s32 x;
    s32 y;
    Unk0204fe18A() {}
};

static inline Unk0204fe18A ProjectToMapView(Vec3 *position) {
    Unk0204fe18A point;
    point.x = position->x;
    point.y = position->z - position->y;
    return point;
}

BOOL IsSpanInMapView(Map *map, Vec3 *fromPoint, Vec3 *toPoint) {
    Unk0204fe18A fromFlat = ProjectToMapView(fromPoint);
    Unk0204fe18A toFlat = ProjectToMapView(toPoint);
    Vec3 center;
    s32 halfWidth = (fromFlat.x - toFlat.x) >> 1;
    if (halfWidth < 0) {
        halfWidth = -halfWidth;
    }
    s32 halfHeight = (fromFlat.y - toFlat.y) >> 1;
    if (halfHeight < 0) {
        halfHeight = -halfHeight;
    }
    center.x = (fromFlat.x + toFlat.x) >> 1;
    center.y = (fromFlat.y + toFlat.y) >> 1;
    center.z = 0;
    return IsBoxInMapView(map, &center, halfWidth >> 9, halfHeight >> 9);
}

Vec3 ComputeMapRecordOrCenter(Map *map) {
    MapCollHeader *header = map->mCollHeader;
    s32 recordCount = header != 0 ? header->mRecordCount : 0;
    if (recordCount > 1) {
        return GetMapRecordPosition(map, map->GetMapRecord(1));
    }
    Vec3 center;
    center.x = map->mSize.x;
    center.y = map->mSize.y;
    center.z = map->mSize.z;
    ScaleVec(&center, 0x800);
    Vec3 origin;
    origin.x = map->mOrigin.x;
    origin.y = map->mOrigin.y;
    origin.z = map->mOrigin.z;
    AddToVec(&center, origin);
    center.y = 0;
    return center;
}

MapTerrainParams *FindMapTerrainParams(Map *map, u32 terrain) {
    if (terrain != 0) {
        s32 i = 0;
        for (; i < 32; i++) {
            if ((terrain & 1) != 0) {
                return &map->mTerrainParams[i];
            }
            terrain >>= 1;
        }
    }
    return 0;
}

s32 GetMapTerrainCaptureMapId(Map *map, s32 terrain) {
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != 0) {
        return params->mCaptureMapId;
    }
    return 2;
}

TerrainStepEffects GetMapTerrainStepEffects(Map *map, s32 terrain) {
    TerrainStepEffects terrainStepEffects;
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != 0) {
        terrainStepEffects.mFirstEffectId = params->mFirstStepEffectId;
        terrainStepEffects.mSecondEffectId = params->mSecondStepEffectId;
    } else {
        terrainStepEffects.mSecondEffectId = 0;
        terrainStepEffects.mFirstEffectId = 0;
    }
    return terrainStepEffects;
}

u16 GetMapTerrainStepFgm(Map *map, u32 terrain) {
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != 0) {
        return params->mStepFgmId;
    }
    return 0;
}

s32 GetMapSurfaceEffectId(Map *map, s32 isRiding) {
    MapTerrainParams *params = FindMapTerrainParams(map, 0x100);
    if (isRiding == 0) {
        if (params != 0) {
            return params->mSurfaceEffectIds.mWords[0];
        }
        return 0;
    }
    if (params != 0) {
        return params->mSurfaceEffectIds.mWords[isRiding + 1];
    }
    return 0;
}

MapCellOverride *AllocMapCellOverrides(Map *map, int count) {
    if (count > 0) {
        MapCellOverride *head = map->mFreeCellOverrides;
        MapCellOverride *last = head;
        count--;
        while (count != 0 && last != 0) {
            last = last->mNext;
            count--;
        }
        map->mFreeCellOverrides = last->mNext;
        if (map->mFreeCellOverrides != 0) {
            map->mFreeCellOverrides->mPrev = 0;
        }
        last->mNext = 0;
        return head;
    }
    return 0;
}

void FreeMapCellOverrides(Map *map, MapCellOverride *overrides) {
    if (overrides == 0) {
        return;
    }
    MapCellOverride *tail = overrides;
    while (tail->mNext != 0) {
        tail = tail->mNext;
    }
    if (map->mFreeCellOverrides != 0) {
        tail->mNext = map->mFreeCellOverrides;
        map->mFreeCellOverrides->mPrev = tail;
    }
    map->mFreeCellOverrides = overrides;
    overrides->mPrev = 0;
}

void SetMapDarkTint(Map *map, s32 enabled, s32 frames, s32 color) {
    if (color == 0xffff) {
        if (enabled != 0) {
            color = 0x2d08;
        } else {
            color = 0x7fff;
        }
    }
    StartColorFade(&map->mColorFades[0], color, 31, frames);
    map->mDarkTintRequested = enabled;
    if (frames == 0) {
        map->mDarkTintActive = map->mDarkTintRequested;
    }
    if (enabled == 0) {
        StartMapWeatherKiriZentaiZoom(&map->mWeather.mKiriZentai);
    }
}

void SetMapGrayTint(Map *map, s32 enabled, s32 frames, s32 color) {
    if (color == 0xffff) {
        if (enabled != 0) {
            color = 0x5210;
        } else {
            color = 0x7fff;
        }
    }
    StartColorFade(&map->mColorFades[1], color, 31, frames);
    map->mGrayTintOn = enabled;
}

void SetMapDim(Map *map, s32 enabled, s32 frames) {
    if (enabled != 0) {
        if (map->UsesBlackDim() != 0) {
            StartColorFade(&map->mColorFades[2], 0, 16, frames);
        } else {
            StartColorFade(&map->mColorFades[2], 0x7fff, 16, frames);
        }
    } else {
        StartColorFade(&map->mColorFades[2], 0x7fff, 0, frames);
    }
    map->mDimRequested = enabled;
    if (frames == 0) {
        map->mDimActive = map->mDimRequested;
    }
}

void SetMapWhiteCover(Map *map, s32 enabled, s32 frames) {
    if (enabled != 0) {
        StartColorFade(&map->mColorFades[4], 0x7fff, 0, 0);
        StartColorFade(&map->mColorFades[4], 0x7fff, 30, frames);
    } else {
        StartColorFade(&map->mColorFades[4], 0x7fff, 30, 0);
        StartColorFade(&map->mColorFades[4], 0x7fff, 0, frames);
    }
}

void SetMapBlackCover(Map *map, s32 enabled, s32 frames) {
    if (enabled != 0) {
        StartColorFade(&map->mColorFades[4], 0, 0, 0);
        StartColorFade(&map->mColorFades[4], 0, 30, frames);
    } else {
        StartColorFade(&map->mColorFades[4], 0, 30, 0);
        StartColorFade(&map->mColorFades[4], 0, 0, frames);
    }
}

void StartMapAnimByIndex(Map *map, s32 index) {
    if (map->mMapBg != 0) {
        StartMapBgAnimByIndex(map->mMapBg, index);
    }
}

void StopMapAnimByIndex(Map *map, s32 index) {
    MapBg *mapBg = map->mMapBg;
    if (mapBg != 0) {
        BgAnimCommand *command = map->mAnimScripts != 0 ? map->mAnimScripts[index] : 0;
        if (command != 0) {
            StopMapBgAnim(mapBg, command);
        }
    }
}

void CountMapSpeciesCapture(Map *map, Character *character) {
    if (map->mSpeciesCaptureCounts != 0) {
        if (character->GetCharacterKind() == 3) {
            if (map->mSpawnMgr != 0) {
                SetSpawnCaptured(map->mSpawnMgr, character, FindSpawnId(map->mSpawnMgr, character));
            }
            s32 species = character->GetNoInKind();
            s32 captureCount = map->mSpeciesCaptureCounts != 0 ? map->mSpeciesCaptureCounts[species] >> 1 : 0;
            s32 newCount = captureCount + 1;
            if (newCount > 100) {
                newCount = 100;
            }
            ((Map *) map)->mSpeciesCaptureCounts[species] = newCount * 2 + 1;
        }
    }
}

s32 NopMapScriptQuery(Map *map, s32 unused) {
    return 0;
}

void StartMapFgmSequence(Map *map, s32 sequenceId) {
    if (map->mSequenceFgm.IsPlaying() != 0) {
        map->mSequenceFgm.Stop(0);
    }
    s32 i = 0;
    while (gMapFgmSequences[i].mId != 0) {
        if (sequenceId == gMapFgmSequences[i].mId) {
            map->mFgmSequenceActive = 1;
            map->mFgmSequence = gMapFgmSequences[i].mSteps;
            break;
        }
        i++;
    }
}

void StartMapSecondFgmSequence(Map *map, s32 sequenceId) {
    if (map->mSequenceFgm.IsPlaying() != 0) {
        map->mSequenceFgm.Stop(0);
    }
    s32 i = 0;
    while (gMapFgmSequences[i].mId != 0) {
        if (sequenceId == gMapFgmSequences[i].mId) {
            map->mFgmSequenceActive = 1;
            map->mFgmSequence = gMapFgmSequences[i].mSecondSteps;
            break;
        }
        i++;
    }
}

s32 FindMapYakumonoMessage(Map *map, Character *character) {
    if (character->GetCharacterKind() != 5) {
        return 0;
    }
    if (map->mYakumonoMessageCount == 0) {
        return 0;
    }
    YakumonoMessage *message = map->mYakumonoMessages;
    s32 i = 0;
    while (i < map->mYakumonoMessageCount) {
        if (message->mYakumonoId != 0 || message->mCharacterId != 0) {
            if (message->mYakumonoId == 0 || message->mYakumonoId == character->GetCharacterId()) {
                if (message->mCharacterId == 0 || message->mCharacterId == character->mSpawnCharacterId) {
                    return message->mMessageId;
                }
            }
        }
        i++;
        message++;
    }
    return 0;
}

void LoadMapSoundGroup(Map *map) {
    MapParams *params = map->mParams;
    if (params != 0) {
        gModeMgr->LoadKind2SoundGroup(params->mSoundGroup);
    }
}

s32 GetPartyExcessCount(s32 playerIndex) {
    GameData *gameData = gGameData;
    u16 limit = gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]].mPokemonMax;
    return CountPokemonTowardLimit(&gameData->mParties[playerIndex]) - limit;
}

MapSnatch::MapSnatch(MapCreateParams *a)
    : Map(a, 0, 0x2e, 14, a->mUsesSmallEffectStore != 0 ? 0xfc00 : 0x1c800), mState(0), mLineStopFrames(0),
      mRefusedTimer(0), mIsReleaseMap(a->mIsReleaseMap), mIcon13Shown(0), mSlowMotion(0), mCaptureLineEnabled(0),
      mCaptureStopped(0), mTimeCountsUp(a->mTimeCountsUp), mTimerEnabled(0), mIsPlayingState(1),
      mTimePenaltyEnabled(a->mTimePenaltyEnabled), mScoringEnabled(a->mScoringEnabled), mLineupToggleRequested(0),
      mMenuBackPressed(0), mStopRequested(0), mIcon18Forbidden(a->mIcon18Allowed == 0),
      mIcon19Forbidden(a->mIcon19Allowed == 0), mExperienceDisabled(a->mExperienceEnabled == 0),
      mEndCheckDisabled(a->mEndCheckDisabled), mCountsLoopStat(a->mCountsLoopStat),
      mAddsTargetsToLineup(a->mAddsTargetsToLineup), mIcon19Unlocked(0), mIcon18Unlocked(0), mIcon12Unlocked(0),
      mIsLineDrawing(0), mIcon18Off(0), mIcon19Off(0), mIcon12Off(0), mTimeLimit(a->mTime), mClock(a->mTime),
      mHighlightType(0), mHighlightTimer(0), mWaitTimer(0), mMosaicRamping(0), mMosaicLevel(0), mUnk_1b2c(0),
      mUnk_1b2d(0), mSpawningLineup(0), mShowingLineup(0), mFlashState(0), mCaptureCount(0), mTimeBonusMgr(0),
      mLineupList(0), mPartnerAssistPending(0), mHealAssistPending(0), mHpToLineTypeAssistPending(0),
      mHoldOthersAssistPending(0), mShakeEventRequested(0), mTelopEndRequested(0), mGainedExperience(0),
      mClearMessageId(a->mClearMessageId), mCameraOffsetZ(0), mDamageEffectLevel(0), mDamageEffectTimer(0),
      mDamageMosaicTimer(0), mMosaicSize(0), mDamageMosaicSize(0) {
    s32 d;
    s32 e;
    s32 f;
    MapTarget *q = mTargets;
    do {
        q->mCharacter.mCharacter = 0;
        q++;
    } while (q != &mTargets[8]);
    MapPendingScore *q2 = mPendingScores;
    do {
        q2->mCharacter.mCharacter = 0;
        q2++;
    } while (q2 != &mPendingScores[8]);
    mFlyingPokemon.mCharacter = 0;
    mPickedIndex = -1;
    mAssistType = 0;
    mRecordCount = 0;
    mMessageId = 0;
    mSavedVisiblePlanes = GetMainVisiblePlanes(gModeMgr);
    if (mScoringEnabled != 0) {
        mTimeBonusMgr = new TimeBonusMgr;
    }
    InitSizeAndOrigin();
    mHomeLookAt.x = mLookAt.x;
    mHomeLookAt.y = mLookAt.y;
    mHomeLookAt.z = mLookAt.z;
    mPlayerIndex = a->mPlayerIndex;
    if (a->mStartsDarkTinted != 0) {
        SetMapDarkTint(this, 1, 0, 0xffff);
    }
    if (a->mStartsGrayTinted != 0) {
        SetMapGrayTint(this, 1, 0, 0xffff);
    }
    if (a->mIsReleaseMap == 0) {
        s32 h = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[a->mPlayerIndex]].mLineLengthLimit;
        mCaptureLine = CreateMapCaptureLine(this);
        mCaptureLine->mLengthLimit = h;
        mCaptureLine->mNeedsAllAtOnce = a->mNeedsAllAtOnce;
        for (d = 0; d < 8; d++) {
            SetCharacterHandle(&mTargets[d].mCharacter, 0);
            mTargets[d].mScore = 0;
            mTargets[d].mTimeBonus = 0;
            mTargets[d].mStaysCounted = 0;
            mTargets[d].mCaptureRecorded = 0;
            mTargets[d].mFinished = 0;
        }
        if (a->mSpawnCount != 0) {
            Vec3 v = mOrigin;
            v.x += 0x11000;
            v.z += 0xc800;
            for (e = 0; e < a->mSpawnCount; e++) {
                PokemonSpawnParams s;
                Character *p;
                s.mSpecies = a->mSpawns[e].mSpecies;
                s.mKind = 2;
                s.mPokemonFlags = a->mSpawns[e].mPokemonFlags;
                s.mPosition.x = v.x + a->mSpawns[e].mPosX;
                s.mPosition.y = v.y + a->mSpawns[e].mPosY;
                s.mPosition.z = v.z + a->mSpawns[e].mPosZ;
                s.mHeading = a->mSpawns[e].mHeading;
                s.mSpawnMapId = 0;
                s.mSpawnId = -1;
                s.mPartyIndex = mPlayerIndex;
                s.mSourcePokemon = 0;
                s.mUnk_2a = 0;
                p = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&s, this);
                UpdateCharacterTintAndEffects(p);
                SetCharacterHandle(&mTargets[e].mCharacter, p);
                mTargets[e].mScore = a->mSpawns[e].mScore;
                mTargets[e].mTimeBonus = a->mSpawns[e].mTimeBonus;
                mTargets[e].mStaysCounted = a->mSpawns[e].mStaysCounted;
                mTargets[e].mCaptureRecorded = 0;
                mTargets[e].mFinished = 0;
            }
        }
        FindOrLoadEffectFile(mEffectMgr.mFileCache.mCache, "ef/dekai_kira_l.dat");
    }
    {
        Vec3 w;
        w.z = 0;
        w.y = 0;
        w.x = 0;
        mLineupCount = a->mSecondSpawnCount;
        for (f = 0; f < mLineupCount; f++) {
            mLineup[f].mPokemon = CreateLineupPokemon(this, a->mSecondSpawns[f].mSpecies, &w, 0);
            mLineup[f].mPosition.x = w.x;
            mLineup[f].mPosition.y = w.y;
            mLineup[f].mPosition.z = w.z;
            mLineup[f].mMemberIndex = a->mSecondSpawns[f].mMemberIndex;
            mLineup[f].mIsPartner = a->mSecondSpawns[f].mIsPartner;
            mLineup[f].mSpecies = a->mSecondSpawns[f].mSpecies;
        }
    }
    ArrangeLineup(this);
}

MapSnatch::~MapSnatch() {
    reg_G2_BG3CNT &= ~0x40;
    Unk02001af4 *t = &gInputMgr->mCaptureLineInput;
    t->mKeysDisabled = t->mDisabled = 0;
    Unk02001af4 *u = &gInputMgr->mInput;
    u->mKeysDisabled = u->mDisabled = 0;
    CaptureLine *p = mCaptureLine;
    if (p != 0) {
        if (p != 0) {
            p->~CaptureLine();
            ::operator delete(p);
        }
    }
    TimeBonusMgr *q = mTimeBonusMgr;
    if (q != 0) {
        if (q != 0) {
            q->~TimeBonusMgr();
            ::operator delete(q);
        }
    }
    if (mCountsLoopStat != 0) {
        Pokemon *r = GetPokemonList()->mFirst;
        while (r != 0) {
            AddStat(gPlayStats, 0x11000006, r->mTotalLoopCount);
            r = r->mNext;
        }
    }
}

void UpdateCaptureMessage(MapSnatch *mapSnatch) {
    u8 delay = mapSnatch->mMessageDelayTimer;
    if (delay != 0) {
        mapSnatch->mMessageDelayTimer = delay - 1;
    } else if (mapSnatch->mMessageId > 0) {
        if (IsMessageWindowClosed(3) != 0) {
            gMessageTextMgr->mNumber1 = mapSnatch->mMessageNumber1;
            gMessageTextMgr->mNumber2 = mapSnatch->mMessageNumber2;
            if (mapSnatch->mMessageStyle == 3) {
                if (mapSnatch->mMessageNoWait != 0) {
                    MessageWindow *window =
                        ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                } else {
                    ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                }
            } else if (mapSnatch->mMessageStyle == 1) {
                if (mapSnatch->mMessageNoWait != 0) {
                    MessageWindow *window =
                        ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                    window->SetSize(1, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                } else {
                    (ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0))->SetSize(1, 0);
                }
            }
        }
        mapSnatch->mMessageId = 0;
    }
}

void CloseCaptureMessage(MapSnatch *mapSnatch) {
    CloseMessageWindow(3);
    mapSnatch->mMessageId = 0;
    mapSnatch->mMessageDelayTimer = 4;
}

BOOL IsCaptureMessageBusy(MapSnatch *mapSnatch) {
    if (mapSnatch->mMessageId > 0) {
        return TRUE;
    }
    return IsMessageWindowBusy(3);
}

void RequestCaptureMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2) {
    mapSnatch->mMessageStyle = 3;
    mapSnatch->mMessageNoWait = 0;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = number1;
    mapSnatch->mMessageNumber2 = number2;
}

void RequestCaptureInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2) {
    mapSnatch->mMessageStyle = 3;
    mapSnatch->mMessageNoWait = 1;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = number1;
    mapSnatch->mMessageNumber2 = number2;
}

void RequestCaptureSizedMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg) {
    mapSnatch->mMessageStyle = 1;
    mapSnatch->mMessageNoWait = 0;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = 0;
    mapSnatch->mMessageNumber2 = 0;
}

void RequestCaptureSizedInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg) {
    mapSnatch->mMessageStyle = 1;
    mapSnatch->mMessageNoWait = 1;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = 0;
    mapSnatch->mMessageNumber2 = 0;
}

void ClearLineupPick(MapSnatch *mapSnatch) {
    mapSnatch->mPickedIndex = -1;
    mapSnatch->mAssistType = 0;
}

CaptureLine *CreateMapCaptureLine(MapSnatch *mapSnatch) {
    return new CaptureLine;
}

PokemonList *MapSnatch::GetPokemonList() {
    if (mSpawningLineup != 0) {
        return &mLineupList;
    }
    return &mPokemonList;
}

Pokemon *CreateLineupPokemon(MapSnatch *mapSnatch, s32 species, Vec3 *position, Pokemon *pokemon) {
    PokemonSpawnParams params;
    params.mSpecies = species;
    params.mKind = 3;
    params.mPokemonFlags = 0;
    params.mPosition = *position;
    params.mHeading = 0x3244;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = 0;
    params.mUnk_2a = 0;
    mapSnatch->mSpawningLineup = 1;
    if (pokemon != 0) {
        pokemon = new (pokemon) Pokemon(&params, mapSnatch);
    } else {
        pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    }
    mapSnatch->mSpawningLineup = 0;
    return pokemon;
}

void MapSnatch::InitSizeAndOrigin() {
    mSize.x = mBgParts[0].mMapWidth << 12;
    mSize.y = 0;
    mSize.z = 0x78000;
    mOrigin = gMapMgr->FindFreeMapOrigin(&mSize);
}

void MapSnatch::UpdateFgmVolume() {
    Map::UpdateFgmVolume();
}

BOOL MapSnatch::IsOnlyKind3ActiveOnMap() {
    return IsOnlyKind3Active(&mPokemonList);
}

BOOL MapSnatch::AreAllPokemonCaptured() {
    Pokemon *p = GetPokemonList()->mFirst;
    while (p != NULL) {
        if (p->mKind != 3) {
            if (p->IsCaptured() == 0 || (p->mCharacterFlags & 0x10) != 0) {
                return FALSE;
            }
        }
        p = p->mNext;
    }
    return TRUE;
}

struct Unk0204e0a4C {
    Vec3 m;
};

void ArrangeLineup(MapSnatch *mapSnatch) {
    RandomState randomState;
    Vec3 groupStart;
    Vec3 memberPos;
    LineupPlacement slots[32];
    LineupGroup groups[19];
    s32 i;
    s32 scale;
    s32 placeGroupIndex;
    s32 placeIndex;
    s32 j;
    s32 insertIndex;
    s32 shiftIndex;
    s32 partnerIndex;
    s32 slotCount;
    s32 halfOrShiftX;
    s32 totalWidth;
    s32 widthSum;
    s32 groupCount;
    s32 groupSize;
    s32 prevOrMaxExtent;
    s32 placeEnd;
    s32 sizeGroupIndex;
    s32 padIndex;
    randomState.mSeed = 1;
    randomState.mValue = 1;
    if (mapSnatch->mLineupCount == 0) {
        return;
    }
    slotCount = 0;
    partnerIndex = -1;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mPokemon == 0) {
            continue;
        }
        if (mapSnatch->mLineup[i].mIsPartner != 0) {
            partnerIndex = i;
            continue;
        }
        for (j = 0; j < slotCount; j++) {
            Pokemon *pokemon = slots[j].mPokemon;
            if (pokemon->GetLineType() > mapSnatch->mLineup[i].mPokemon->GetLineType()) {
                break;
            }
            if (pokemon->GetLineType() == mapSnatch->mLineup[i].mPokemon->GetLineType()) {
                if (pokemon->GetSpeciesId() > mapSnatch->mLineup[i].mPokemon->GetSpeciesId()) {
                    break;
                }
            }
        }
        for (insertIndex = slotCount; insertIndex > j; insertIndex--) {
            slots[insertIndex].mPokemon = slots[insertIndex - 1].mPokemon;
            slots[insertIndex].mExtent = slots[insertIndex - 1].mExtent;
            slots[insertIndex].mLineupIndex = slots[insertIndex - 1].mLineupIndex;
            slots[insertIndex].mX = slots[insertIndex - 1].mX;
            slots[insertIndex].mZ = slots[insertIndex - 1].mZ;
        }
        slots[j].mPokemon = mapSnatch->mLineup[i].mPokemon;
        slots[j].mLineupIndex = i;
        slots[j].mExtent = slots[j].mPokemon->mUnk_24_w + 4;
        slotCount++;
    }
    groupCount = 0;
    if (slotCount > 0) {
        groups[0].mFirstIndex = 0;
        groups[0].mLineType = slots[0].mPokemon->GetLineType();
        for (j = 1; j < slotCount; j++) {
            Pokemon *pokemon = slots[j].mPokemon;
            if (groups[groupCount].mLineType != pokemon->GetLineType()) {
                groups[groupCount].mLastIndex = j - 1;
                groupCount++;
                groups[groupCount].mFirstIndex = j;
                groups[groupCount].mLineType = pokemon->GetLineType();
            }
        }
        groups[groupCount].mLastIndex = slotCount - 1;
        groupCount++;
    }
    for (sizeGroupIndex = 0; sizeGroupIndex < groupCount; sizeGroupIndex++) {
        s32 span = groups[sizeGroupIndex].mLastIndex;
        span -= groups[sizeGroupIndex].mFirstIndex;
        groupSize = span + 1;
        if (groupSize == 1) {
            LineupPlacement *slot = &slots[groups[sizeGroupIndex].mFirstIndex];
            slot->mX = slot->mExtent;
            slot->mZ = RandomSigned(&randomState, 18);
        } else {
            for (s32 m0 = 0; m0 < groupSize; m0++) {
                if (m0 & 1) {
                    slots[m0 + groups[sizeGroupIndex].mFirstIndex].mZ = 18;
                } else {
                    slots[m0 + groups[sizeGroupIndex].mFirstIndex].mZ = -18;
                }
            }
            slots[groups[sizeGroupIndex].mFirstIndex].mX =
                ((LineupPlacement *) slots)[groups[sizeGroupIndex].mFirstIndex].mExtent;
            for (s32 m0 = 1; m0 < groupSize; m0++) {
                LineupPlacement *previous;
                LineupPlacement *slot;
                slot = &slots[m0 + groups[sizeGroupIndex].mFirstIndex];
                previous = &slots[m0 + groups[sizeGroupIndex].mFirstIndex - 1];
                s32 extent = slot->mExtent;
                prevOrMaxExtent = previous->mExtent;
                s32 extentSum = prevOrMaxExtent + extent;
                s32 spacing;
                if (prevOrMaxExtent < extent) {
                    prevOrMaxExtent = extent;
                }
                if (extentSum > 36) {
                    spacing = FX_Sqrt((extentSum * extentSum << 12) - 0x510000) >> 12;
                    if (spacing < prevOrMaxExtent) {
                        spacing = prevOrMaxExtent;
                    }
                } else {
                    spacing = prevOrMaxExtent;
                }
                slot->mX = spacing + previous->mX;
            }
        }
        groups[sizeGroupIndex].mWidth =
            (slots[groups[sizeGroupIndex].mLastIndex].mX + slots[groups[sizeGroupIndex].mLastIndex].mExtent) -
            (slots[groups[sizeGroupIndex].mFirstIndex].mX - slots[groups[sizeGroupIndex].mFirstIndex].mExtent);
    }
    totalWidth = 0;
    for (j = 0; j < groupCount; j++) {
        totalWidth += groups[j].mWidth;
    }
    if (partnerIndex != -1) {
        Pokemon *pokemon = mapSnatch->mLineup[partnerIndex].mPokemon;
        slots[slotCount].mPokemon = pokemon;
        slots[slotCount].mLineupIndex = partnerIndex;
        slots[slotCount].mExtent = pokemon->mUnk_24_w + 4;
        slots[slotCount].mX = slots[slotCount].mExtent;
        slots[slotCount].mZ = 0;
        halfOrShiftX = totalWidth >> 1;
        widthSum = 0;
        for (insertIndex = 0; insertIndex < groupCount; insertIndex++) {
            widthSum += groups[insertIndex].mWidth;
            if (widthSum > halfOrShiftX) {
                break;
            }
        }
        for (shiftIndex = groupCount; shiftIndex > insertIndex; shiftIndex--) {
            groups[shiftIndex].mLineType = groups[shiftIndex - 1].mLineType;
            groups[shiftIndex].mWidth = groups[shiftIndex - 1].mWidth;
            groups[shiftIndex].mFirstIndex = groups[shiftIndex - 1].mFirstIndex;
            groups[shiftIndex].mLastIndex = groups[shiftIndex - 1].mLastIndex;
        }
        groups[insertIndex].mLineType = 0;
        groups[insertIndex].mWidth = slots[slotCount].mExtent << 1;
        groups[insertIndex].mFirstIndex = slotCount;
        groups[insertIndex].mLastIndex = slotCount;
        groupCount++;
    }
    totalWidth = 0;
    for (j = 0; j < groupCount; j++) {
        padIndex = groups[j].mFirstIndex;
        s32 padEnd = groups[j].mLastIndex;
        for (; padIndex <= padEnd; padIndex++) {
            slots[padIndex].mX += 2;
        }
        groups[j].mWidth += 4;
        totalWidth += groups[j].mWidth;
    }
    if (totalWidth > 224) {
        scale = 0xe0000 / totalWidth;
        halfOrShiftX = 0x2000;
    } else if (totalWidth >= 128) {
        halfOrShiftX = ((256 - totalWidth) >> 1) << 9;
        scale = 0x1000;
    } else {
        scale = 0x80000 / totalWidth;
        halfOrShiftX = 0x8000;
    }
    *(Unk0204e0a4C *) &groupStart = *(Unk0204e0a4C *) &mapSnatch->mOrigin;
    groupStart.x += 0x1000;
    groupStart.z += 0x60800;
    groupStart.x += halfOrShiftX;
    groupStart.z += 0xb400;
    for (placeGroupIndex = 0; placeGroupIndex < groupCount; placeGroupIndex++) {
        placeIndex = groups[placeGroupIndex].mFirstIndex;
        placeEnd = groups[placeGroupIndex].mLastIndex;
        for (; placeIndex <= placeEnd; placeIndex++) {
            *(Unk0204e0a4C *) &memberPos = *(Unk0204e0a4C *) &groupStart;
            s32 offsetX = slots[placeIndex].mX << 9;
            memberPos.x += MUL_FIXED12_ROUNDED(offsetX, scale);
            memberPos.z -= slots[placeIndex].mZ << 9;
            s32 lineupIndex = slots[placeIndex].mLineupIndex;
            mapSnatch->mLineup[lineupIndex].mPokemon->SetPosition(&memberPos);
            Vec3 *entryPos = &mapSnatch->mLineup[lineupIndex].mPosition;
            *entryPos = memberPos;
        }
        s32 groupWidth = groups[placeGroupIndex].mWidth << 9;
        groupStart.x += MUL_FIXED12_ROUNDED(groupWidth, scale);
    }
}

s32 MapSnatch::CountLineupPokemon() {
    s32 n = 0;
    s32 i;
    s32 c = mLineupCount;
    for (i = 0; i < c; i++) {
        if (mLineup[i].mPokemon != NULL || mLineup[i].mIsPartner != 0) {
            n++;
        }
    }
    return n;
}

s32 MapSnatch::CountTargets() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            if (mTargets[i].mFinished == 0) {
                n++;
            }
        }
    }
    return n;
}

s32 MapSnatch::CountPendingScores() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (IsCharacterHandleValid(&mPendingScores[i])) {
            n++;
        }
    }
    return n;
}

BOOL MapSnatch::IsCaptureActive() {
    if (mTimerEnabled != 0) {
        if (mIsPlayingState != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MapSnatch::IsTimerRunning() {
    if (mTimerEnabled != 0) {
        if (mIsPlayingState != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MapSnatch::IsCapturePlaying() {
    return mState == 2;
}

void UpdateCaptureClock(MapSnatch *mapSnatch) {
    if (mapSnatch->IsTimerRunning() != 0) {
        if (mapSnatch->mTimeCountsUp != 0) {
            if (mapSnatch->mClock < 0x014996ff) {
                mapSnatch->mClock = mapSnatch->mClock + 1;
            }
        } else {
            if (mapSnatch->mClock != 0) {
                mapSnatch->mClock = mapSnatch->mClock - 1;
            }
        }
    }
}

void MoveDoneTargetToLineup(MapSnatch *mapSnatch) {
    s32 i;
    MapCreateParams params;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mapSnatch->mTargets[i])) {
            if (mapSnatch->mTargets[i].mFinished == 0) {
                Pokemon *pokemon = IsCharacterHandleValid(&mapSnatch->mTargets[i])
                                       ? (Pokemon *) mapSnatch->mTargets[i].mCharacter.mCharacter
                                       : 0;
                if (pokemon->IsCaptured() != 0) {
                    if ((pokemon->mCharacterFlags & 0x10) == 0) {
                        if (mapSnatch->mTargets[i].mStaysCounted == 0) {
                            if (mapSnatch->mTargets[i].mCaptureRecorded != 0) {
                                mapSnatch->mTargets[i].mFinished = 1;
                                if (mapSnatch->mAddsTargetsToLineup != 0) {
                                    if (pokemon->GetLineType() != 0) {
                                        params.mSpawnCount = 0;
                                        params.mStartsDarkTinted = 0;
                                        params.mStartsGrayTinted = 0;
                                        params.mAddsTargetsToLineup = 0;
                                        params.mSecondSpawnCount = 1;
                                        params.mSecondSpawns[0].mSpecies = pokemon->GetSpeciesId();
                                        mapSnatch->AddCaptureSpawns(&params);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void RecreatePartnerLineupPokemon(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mIsPartner != 0) {
            MapLineupEntry *entry = &mapSnatch->mLineup[i];
            if (mapSnatch->mLineup[i].mPokemon != NULL) {
                mapSnatch->mLineup[i].mPokemon->mCharacterFlags |= 4;
            }
            entry->mPokemon =
                CreateLineupPokemon(mapSnatch, mapSnatch->mLineup[i].mSpecies, &mapSnatch->mLineup[i].mPosition, 0);
            return;
        }
    }
}

void StartPartnerAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = 3;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = 0;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetState109WithValue(data_020f4724->mUnk_0b4.mPartnerGauge);
    func_0207082c(data_020f4724, 0);
    func_02070820(data_020f4724, 0);
    mapSnatch->SetMapIcon19Locked(1);
    mapSnatch->SetMapIcon18Locked(1);
    StartAssistTint(mapSnatch, 0);
}

void StartHealAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = 3;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = 0;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetState111();
    func_020707e8(data_020f4724);
    mapSnatch->SetMapIcon19Locked(1);
    mapSnatch->SetMapIcon18Locked(1);
    StartAssistTint(mapSnatch, 1);
}

void StartHpToLineTypeAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = 3;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = 0;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetState112();
    mapSnatch->mOldHp = data_020f4724->mUnk_204;
    mapSnatch->mHpCost = mapSnatch->mAssistPokemon->GetLineTypeHpCost();
    func_020707e8(data_020f4724);
    mapSnatch->SetMapIcon19Locked(1);
    mapSnatch->SetMapIcon18Locked(1);
    StartAssistTint(mapSnatch, 1);
}

void RefreshPartnerHighlight(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL) {
            if (mapSnatch->mLineup[i].mIsPartner != 0) {
                if (data_020f4724->mUnk_0b4.mPartnerGauge > 0) {
                    pokemon->SetState108();
                } else {
                    pokemon->LeaveState108();
                }
            } else {
                pokemon->LeaveState108();
            }
        }
    }
    mapSnatch->mHighlightTimer = 0;
}

void StartHoldOthersAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = 3;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = 0;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetState113();
    mapSnatch->SetMapIcon19Locked(1);
    mapSnatch->SetMapIcon18Locked(1);
    StartAssistTint(mapSnatch, 0);
}

void StartShakeEvent(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    mapSnatch->RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    StartShakePattern(&mapSnatch->mScreenShake, 7);
}

void DismissUnlinedPokemon(MapSnatch *mapSnatch) {
    s32 i;
    Pokemon *pokemon;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mapSnatch->mTargets[i])) {
            pokemon = IsCharacterHandleValid(&mapSnatch->mTargets[i])
                          ? (Pokemon *) mapSnatch->mTargets[i].mCharacter.mCharacter
                          : 0;
            if (pokemon != NULL) {
                if ((pokemon->mCharacterFlags & 0x10) != 0) {
                    if (pokemon->mCaptureStarted == 0) {
                        if (pokemon->IsCaptured() == 0) {
                            pokemon->StartForcedLeaveWithEffect();
                        }
                    }
                }
            }
        }
    }
}

void FinishShakeEvent(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    InputMgr *inputMgr = gInputMgr;
    Unk02001af4 *input;
    inputMgr->mCaptureLineInput.mDisabled = 0;
    input = &inputMgr->mCaptureLineInput;
    input->mKeysDisabled = input->mDisabled;
    ResetScreenShake(&mapSnatch->mScreenShake);
    mapSnatch->mShakeEventRequested = 0;
}

void StartTelopEnd(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    mapSnatch->RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    SetCaptureLineStopping(mapSnatch, 0);
    StartMapExtraTint(mapSnatch, 0, 30);
    gModeMgr->StartScreenTelop(mapSnatch->mTelopId, 0);
}

void FinishTelopEnd(MapSnatch *mapSnatch) {
    gModeMgr->StartScreenTelop(0, 0);
    mapSnatch->mTelopEndRequested = 0;
}

void UpdateLineupHighlight(MapSnatch *mapSnatch) {
    s32 typeMarks[18];
    s32 found;
    s32 i;
    s32 j;
    s32 type;
    s32 tried;
    s32 lastType;
    Pokemon *pokemon;
    if (mapSnatch->mPickedIndex != -1) {
        return;
    }
    if (mapSnatch->mHighlightTimer > 0) {
        mapSnatch->mHighlightTimer--;
        return;
    }
    found = 0;
    for (j = 0; j < 18; j++) {
        typeMarks[j] = 0;
    }
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mIsPartner == 0) {
            if (mapSnatch->mLineup[i].mPokemon != NULL) {
                u32 k = mapSnatch->mLineup[i].mPokemon->GetLineType();
                if (typeMarks[k] == 0) {
                    if (mapSnatch->mLineup[i].mPokemon->IsBestPercentOver100() != 0) {
                        found = 1;
                        typeMarks[k] = found;
                    } else {
                        typeMarks[k] = 2;
                    }
                }
            }
        }
    }
    lastType = mapSnatch->mHighlightType;
    type = lastType;
    if (found != 0) {
        for (tried = 0; tried < 18; tried++) {
            type++;
            if (type == 18) {
                type = 0;
            }
            if (typeMarks[type] == 1) {
                break;
            }
        }
        if (type == lastType) {
            if (typeMarks[type] != 1) {
                found = 0;
            }
        }
    }
    if (found != 0) {
        mapSnatch->mHighlightType = type;
        mapSnatch->mHighlightTimer = 300;
        for (i = 0; i < mapSnatch->mLineupCount; i++) {
            if (mapSnatch->mLineup[i].mIsPartner == 0) {
                pokemon = mapSnatch->mLineup[i].mPokemon;
                if (pokemon != NULL) {
                    if (mapSnatch->mHighlightType == pokemon->GetLineType()) {
                        pokemon->SetState108();
                    } else {
                        pokemon->LeaveState108();
                    }
                }
            }
        }
    } else {
        ClearLineupHighlight(mapSnatch);
    }
}

void ClearLineupHighlight(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL && mapSnatch->mLineup[i].mIsPartner == 0) {
            if (pokemon != NULL) {
                pokemon->LeaveState108();
            }
        }
    }
}

void UpdateCaptureMenuButtons(MapSnatch *mapSnatch) {
    s32 isIcon18Off;
    s32 isIcon19Off;
    s32 isIcon12Off;
    s32 hasUncaptured;
    Pokemon *pokemon;
    s32 isDrawing = mapSnatch->mIsLineDrawing;
    isIcon12Off = mapSnatch->mIcon12Off;
    if (isDrawing != 0) {
        isIcon18Off = 1;
        isIcon19Off = isIcon18Off;
    } else {
        if (mapSnatch->mPokemonList.mDiscLatch != 0) {
            isIcon18Off = 0;
        } else {
            isIcon18Off = 1;
        }
        isIcon19Off = 0;
        isIcon12Off = isIcon19Off;
    }
    hasUncaptured = 0;
    for (pokemon = mapSnatch->mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        if ((pokemon->mCharacterFlags & 0x10) != 0) {
            if (pokemon->mCaptureStarted != 0 && pokemon->IsCaptureRollWon() != 0) {
                continue;
            }
            if (pokemon->IsCaptured() != 0) {
                continue;
            }
            if (pokemon->mCaptureFinished != 0) {
                continue;
            }
            if (IsSpecies231Or233Or235Captured(pokemon) == 0) {
                hasUncaptured = 1;
                break;
            }
        }
    }
    if (hasUncaptured == 0) {
        isIcon18Off = 1;
        isIcon19Off = isIcon18Off;
    }
    if (mapSnatch->mIcon18Forbidden != 0) {
        isIcon18Off = 1;
    }
    if (mapSnatch->mIcon19Forbidden != 0) {
        isIcon19Off = 1;
    }
    if (mapSnatch->mIcon18Unlocked == 0) {
        isIcon18Off = 1;
    }
    if (mapSnatch->mIcon19Unlocked == 0) {
        isIcon19Off = 1;
    }
    if (mapSnatch->mIcon12Unlocked == 0) {
        isIcon12Off = 1;
    }
    if (mapSnatch->mCaptureStopped != 0) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (mapSnatch->mStopRequested != 0) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (IsCaptureInLevelUp(mapSnatch) != 0) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (IsMessageWindowClosed(6) == 0) {
        isIcon19Off = 1;
    }
    if (mapSnatch->CountLineupPokemon() > 0 || isIcon18Off == 0) {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->SetMenuIconKindParked(19, 0);
        }
    } else {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->SetMenuIconKindParked(19, 1);
        }
    }
    if (mapSnatch->mIcon18Off != isIcon18Off) {
        if (isIcon18Off != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->SlideOutMenuIcon(18);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->SlideInMenuIcon(18);
            }
        }
        mapSnatch->mIcon18Off = isIcon18Off;
    }
    if (mapSnatch->mIcon19Off != isIcon19Off) {
        if (isIcon19Off != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->SlideOutMenuIcon(19);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->SlideInMenuIcon(19);
            }
        }
        mapSnatch->mIcon19Off = isIcon19Off;
    }
    if (mapSnatch->mIcon12Off != isIcon12Off) {
        if (isIcon12Off != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->CloseMenuIconSet(12);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->OpenMenuIconSet(12);
            }
        }
        mapSnatch->mIcon12Off = isIcon12Off;
    }
}

void MapSnatch::StartLineDrawing() {
    mIsLineDrawing = 1;
    UpdateCaptureMenuButtons(this);
}

void MapSnatch::StopLineDrawing() {
    mIsLineDrawing = 0;
    UpdateCaptureMenuButtons(this);
}

void StartMosaicDecrease(MapSnatch *mapSnatch) {
    mapSnatch->mMosaicRamping = 1;
    mapSnatch->mTargetMosaicLevel = 0;
}

void StartMosaicIncrease(MapSnatch *mapSnatch) {
    mapSnatch->mMosaicRamping = 1;
    mapSnatch->mTargetMosaicLevel = 0xf000;
}

void UpdateMosaicRamp(MapSnatch *mapSnatch) {
    if (mapSnatch->mMosaicRamping != 0) {
        s32 gap = mapSnatch->mTargetMosaicLevel - mapSnatch->mMosaicLevel;
        if (gap > 0x1800) {
            mapSnatch->mMosaicLevel = mapSnatch->mMosaicLevel + 0x1800;
        } else if (gap < -0x1800) {
            mapSnatch->mMosaicLevel = mapSnatch->mMosaicLevel - 0x1800;
        } else {
            mapSnatch->mMosaicLevel = mapSnatch->mTargetMosaicLevel;
            mapSnatch->mMosaicRamping = 0;
        }
        mapSnatch->mMosaicSize = mapSnatch->mMosaicLevel >> 12;
    } else {
        mapSnatch->mMosaicSize = 0;
    }
}

void UpdateWhiteFlash(MapSnatch *mapSnatch) {
    if (IsWhiteFlashRunning(mapSnatch) == 0) {
        return;
    }
    if (mapSnatch->mFlashState == 1) {
        StopStream(gStreamSound, 0);
        StopAllWazaSounds(gWazaSound, 0);
        gStreamSoundVolumeFollowsFade = 1;
        gWazaVolumeFollowsFade = 0;
        PlayWazaSound(gWazaSound, 0x204b);
        StartMainScreenFadeToWhite(gModeMgr, 10);
        mapSnatch->mFlashState = 2;
        mapSnatch->mFlashStateFrames = 0;
    } else if (mapSnatch->mFlashState == 2) {
        if (IsMainScreenFadeDone(gModeMgr) != 0) {
            if (mapSnatch->mFlashStateFrames > 70) {
                FadeInMainScreen(gModeMgr, 20);
                mapSnatch->mFlashState = 3;
            }
        }
    } else if (mapSnatch->mFlashState == 3) {
        if (IsMainScreenFadeDone(gModeMgr) != 0) {
            gStreamSoundVolumeFollowsFade = 1;
            gWazaVolumeFollowsFade = 1;
            mapSnatch->mFlashState = 0;
        }
    }
    mapSnatch->mFlashStateFrames++;
}

BOOL IsWhiteFlashRunning(MapSnatch *mapSnatch) {
    return mapSnatch->mFlashState != 0;
}

void QueueCaptureMosaic(MapSnatch *mapSnatch) {
    s32 mosaicSize = mapSnatch->mMosaicSize;
    if (mosaicSize <= 0) {
        mosaicSize = mapSnatch->mDamageMosaicSize;
        if (mosaicSize <= 0) {
            mosaicSize = 0;
        }
    }
    reg_G2_BG3CNT |= 0x40;
    QueueCallTwoArgs(gCallQueue, 0x5d, mosaicSize, mosaicSize);
}

void SpawnAssistRateEffects(MapSnatch *mapSnatch) {
    if (mapSnatch->mAssistType != 0) {
        Pokemon *pokemon = mapSnatch->GetPokemonList()->mFirst;
        while (pokemon != NULL) {
            if (pokemon->mKind != 3) {
                if ((pokemon->mCharacterFlags & 0x10) != 0) {
                    pokemon->SpawnRateEffect(mapSnatch->mAssistType);
                }
            }
            pokemon = pokemon->mNext;
        }
    }
}

int CountMarkedLineupPokemon(MapSnatch *mapSnatch) {
    s32 count = 0;
    s32 i;
    s32 lineupCount = mapSnatch->mLineupCount;
    for (i = 0; i < lineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL) {
            if ((pokemon->mCharacterFlags & 0x3e0) != 0 || mapSnatch->mLineup[i].mSpecies == 0) {
                count++;
            }
        }
    }
    return count;
}

static inline PlayerRecord *GetMapPlayerRecord(s16 playerIndex) {
    return gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[playerIndex];
}

s32 MapSnatch::UpdateEffectsAndState() {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    Pokemon *p;
    Pokemon *q;
    Pokemon *r;
    MenuBase *o;
    LevelRow *g;
    PlayerRecord *x;
    Map::UpdateEffectsAndState();
    o = data_020f4724->mUnk_09c;
    if (o == 0) {
        b = -1;
    } else {
        b = o->GetMenuChoice();
    }
    if (b == 8) {
        mMenuBackPressed = 1;
    }
    if (mSlowMotion != 0) {
        mSlowMotionFrames++;
        SetCaptureLineStopping(this, 0);
    }
    a = 0;
    if (mUpdateDisabled == 0) {
        if (IsMainScreenFadedIn(gModeMgr) != 0) {
            if (mLineupToggleRequested != 0) {
                if (CountLineupPokemon() > 0) {
                    a = 1;
                }
                mLineupToggleRequested = 0;
                mMenuBackPressed = 0;
            }
        }
    }
    f = mCameraOffsetZ;
    switch (mState) {
        case 0:
            mIsPlayingState = 0;
            break;
        case 1:
            a = 0;
            mIsPlayingState = 0;
            if (IsMainScreenFadeDone(gModeMgr) != 0) {
                gStreamSoundVolumeFollowsFade = 1;
                gWazaVolumeFollowsFade = 1;
                FadeInMainScreen(gModeMgr, 10);
                StartMosaicDecrease(this);
                mCameraOffsetZ = 0;
                a = 1;
            }
            if (a != 0) {
                mShowingLineup = 0;
                UnlockMapCaptureMenu(this);
                SpawnAssistRateEffects(this);
                if (mPartnerAssistPending != 0) {
                    StartPartnerAssist(this);
                    mState = 15;
                } else if (mHealAssistPending != 0) {
                    StartHealAssist(this);
                    mState = 16;
                } else if (mHpToLineTypeAssistPending != 0) {
                    StartHpToLineTypeAssist(this);
                    mState = 17;
                } else if (mHoldOthersAssistPending != 0) {
                    StartHoldOthersAssist(this);
                    mState = 20;
                } else {
                    func_020707e8(data_020f4724);
                    if (CountLineupPokemon() > 0) {
                        SetMapIcon19Locked(0);
                    }
                    SetMapIcon18Locked(0);
                    mState = 2;
                }
            }
            break;
        case 2:
            mIsPlayingState = 1;
            if (CountLineupPokemon() > 0) {
                SetMapIcon19Locked(0);
            }
            SetMapIcon18Locked(0);
            if (ShouldEndCapture(this) != 0) {
                mStep = 0;
                mState = 8;
            } else if (mCaptureStopped != 0) {
                mState = 29;
            } else if (mShakeEventRequested != 0) {
                StartShakeEvent(this);
                mState = 21;
            } else if (mTelopEndRequested != 0) {
                StartTelopEnd(this);
                mState = 22;
            } else if (a != 0) {
                mUnk_1ba8 = 0;
                mStep = 10;
                func_020707c8(data_020f4724);
                StartMainFadeToBlack(gModeMgr, 10);
                StartMosaicIncrease(this);
                mFgmFadeState = 2;
                mFgmFadeTimer = 10;
                (&mLineupFgm)->Play(29);
                RefreshPartnerHighlight(this);
                mState = 3;
            } else if (RecordFreshCaptures(this) != 0) {
                SetMapIcon19Locked(1);
                SetMapIcon18Locked(1);
                mStep = 0;
                mState = 9;
            } else if (mStopRequested != 0) {
                StopCapture();
                mStopRequested = 0;
            }
            MoveDoneTargetToLineup(this);
            break;
        case 3:
            mIsPlayingState = 0;
            if (IsMainScreenFadeDone(gModeMgr) != 0) {
                StopStream(gStreamSound, 0);
                gStreamSoundVolumeFollowsFade = 1;
                gWazaVolumeFollowsFade = 0;
                mCameraOffsetZ = 0x60000;
                SetMapIcon19Locked(1);
                SetMapIcon18Locked(1);
                SetMapIcon12Locked(0);
                LockMapCaptureMenu(this);
                RefreshPartnerHighlight(this);
                FadeInMainScreen(gModeMgr, 10);
                StartMosaicDecrease(this);
                mShowingLineup = 1;
                ClearLineupPick(this);
                mState = 4;
            }
            break;
        case 4:
            mIsPlayingState = 0;
            UpdateLineupHighlight(this);
            if (mCaptureStopped != 0 || mStopRequested != 0 || ShouldEndCapture(this) != 0) {
                RequestLineupToggle();
            }
        L_case4:
            if (a != 0) {
                mUnk_1ba8 = 0;
                mStep = 10;
                StartMainFadeToBlack(gModeMgr, 10);
                StartMosaicIncrease(this);
                mFgmFadeState = 1;
                mFgmFadeTimer = 10;
                (&mLineupFgm)->Play(31);
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~0x200;
                    }
                }
                CloseCaptureMessage(this);
                mState = 1;
            }
            break;
        case 7:
            mIsPlayingState = 0;
            if (IsCharacterHandleValid(&mFlyingPokemon) != 0) {
                p = (Pokemon *) mFlyingPokemon.mCharacter;
            } else {
                p = 0;
            }
            if (p == 0 || p->IsOutOfPlay() != 0) {
                mStep = mStep - 1;
                if (mStep < 0) {
                    gWazaSound->mUseFullVolume = 0;
                    mUnk_1ba8 = 0;
                    mStep = 10;
                    StartMainFadeToBlack(gModeMgr, 10);
                    StartMosaicIncrease(this);
                    mFgmFadeState = 1;
                    mFgmFadeTimer = 10;
                    CloseCaptureMessage(this);
                    mState = 1;
                }
            }
            break;
        case 5:
            mIsPlayingState = 0;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->GetMenuChoice();
            }
            if (a != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(15);
                }
                CloseCaptureMessage(this);
                goto L_case4;
            }
            if (b == 0) {
                mState = 6;
            } else if (mCaptureStopped != 0 || ShouldEndCapture(this) != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(15);
                }
                CloseCaptureMessage(this);
                mState = 4;
            }
            break;
        case 6:
            mIsPlayingState = 0;
            if (IsMenuMgrChoiceOpen(data_020f4724) == 0) {
                q = mLineup[mPickedIndex].mPokemon;
                gWazaSound->mUseFullVolume = 1;
                SetCharacterHandle(&mFlyingPokemon, q);
                q->mCharacterFlags &= ~0x200;
                gModeMgr->AddUsedPokemon(mPlayerIndex, q,
                                         mLineup[mPickedIndex].mMemberIndex != -1 ? LINEUP_ENTRY_MEMBER
                                                                                  : LINEUP_ENTRY_NOT_MEMBER);
                q->StartFlyAway();
                if (mLineup[mPickedIndex].mIsPartner == 0) {
                    mLineup[mPickedIndex].mPokemon = 0;
                }
                SetMapIcon19Locked(1);
                mAssistType = q->GetLineType();
                if (mAssistType != 0) {
                    AddStatEntry(gPlayStats, 0x21000000, mAssistType, 1);
                }
                if (mLineup[mPickedIndex].mIsPartner != 0) {
                    mPartnerAssistPending = 1;
                } else if (mAssistType == 11) {
                    mHealAssistPending = 1;
                } else if (mAssistType == 14) {
                    mHoldOthersAssistPending = 1;
                } else if (mAssistType == 16) {
                    c = q->GetLineTypeValue();
                    d = q->GetLineTypeExtraValue();
                    SetLineType(mCaptureLine, mAssistType, c, d);
                    mHpToLineTypeAssistPending = 1;
                } else {
                    c = q->GetLineTypeValue();
                    d = q->GetLineTypeExtraValue();
                    SetLineType(mCaptureLine, mAssistType, c, d);
                }
                mStep = 40;
                mState = 7;
            }
            break;
        case 15:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInState109() != 0) {
                mPartnerAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = 0;
                RecreatePartnerLineupPokemon(this);
                func_020707e8(data_020f4724);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(0);
                }
                SetMapIcon18Locked(0);
                StopAssistTint(this);
                mState = 2;
            }
            break;
        case 16:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInState111() != 0) {
                mHealAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = 0;
                func_020707e8(data_020f4724);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(0);
                }
                SetMapIcon18Locked(0);
                StopAssistTint(this);
                mState = 2;
            }
            break;
        case 17:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInState112() != 0) {
                c = mAssistPokemon->GetSpeciesNo();
                RequestCaptureMessage(this, 0xd60017, c, mOldHp, mHpCost);
                delete mAssistPokemon;
                mAssistPokemon = 0;
                mState = 18;
            }
            break;
        case 18:
            mIsPlayingState = 0;
            if (IsCaptureMessageBusy(this) == 0) {
                CloseCaptureMessage(this);
                mHpToLineTypeAssistPending = 0;
                func_020707e8(data_020f4724);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(0);
                }
                SetMapIcon18Locked(0);
                StopAssistTint(this);
                mState = 2;
            }
            break;
        case 20:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInState113() != 0) {
                mHoldOthersAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = 0;
                func_020707e8(data_020f4724);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(0);
                }
                SetMapIcon18Locked(0);
                StopAssistTint(this);
                mState = 2;
            }
            break;
        case 21:
            a = 0;
            mIsPlayingState = 0;
            if (mStep < 120) {
                mStep = mStep + 1;
                if (mStep == 30) {
                    DismissUnlinedPokemon(this);
                }
            } else {
                for (s32 i = 0; i < 8; i++) {
                    if (IsCharacterHandleValid(&mTargets[i]) != 0) {
                        if (IsCharacterHandleValid(&mTargets[i]) != 0) {
                            p = (Pokemon *) mTargets[i].mCharacter.mCharacter;
                        } else {
                            p = 0;
                        }
                        if (p != 0) {
                            if ((p->mCharacterFlags & 0x10) != 0) {
                                if (p->mCaptureStarted == 0) {
                                    if (p->IsCaptured() == 0) {
                                        if (p->HasFinishedForcedLeave() == 0) {
                                            p->StartForcedLeaveWithEffect();
                                        }
                                    }
                                }
                            }
                        }
                        a = 1;
                        break;
                    }
                }
                if (a == 0) {
                    FinishShakeEvent(this);
                    mState = 2;
                }
            }
            break;
        case 22:
            mIsPlayingState = 0;
            if (mStep < 60) {
                mStep = mStep + 1;
            } else if (mStep == 60) {
                RequestCaptureSizedMessage(this, 0xda0019, 0);
                mStep = mStep + 1;
            } else {
                if (IsCaptureMessageBusy(this) == 0) {
                    CloseCaptureMessage(this);
                    FinishTelopEnd(this);
                    mState = 29;
                }
            }
            break;
        case 8:
            if (mStep == 0) {
                RemoveMapLineCharacters();
                gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
                SetCaptureLineStopping(this, 1);
                SetTimerEnabled(0);
                SetMapIcon19Locked(1);
                SetMapIcon18Locked(1);
                if (GetCaptureCount() > 0) {
                    gModeMgr->StartSoundSeqById(0x91001, 0);
                    mStep = 1;
                } else {
                    mStep = 0;
                    gModeMgr->StopCurrentSoundSeq(10);
                    mState = 29;
                }
            } else if (mStep == 1) {
                if (gModeMgr->IsModeSoundSeqPlaying() == 0) {
                    c = RecordFreshCaptures(this);
                    if (mIsCompe == 0) {
                        if (mClearMessageId != 0) {
                            RequestCaptureMessage(this, mClearMessageId, 0, mGainedExperience, 0);
                        } else if (mGainedExperience == 0 ||
                                   GetNextLevelExperience(GetMapPlayerRecord(mPlayerIndex)) == 0) {
                            RequestCaptureMessage(this, 0x12e0014, 0, mGainedExperience, 0);
                        } else {
                            RequestCaptureMessage(this, 0x12e000a, 0, mGainedExperience, 0);
                        }
                    }
                    if (c != 0) {
                        mStep = 2;
                    } else {
                        mStep = 3;
                    }
                }
            } else {
                if (gModeMgr->IsModeSoundSeqPlaying() == 0) {
                    gModeMgr->StartSoundSeqById(0x2c102c, 600);
                }
                if (IsCaptureMessageBusy(this) == 0) {
                    CloseCaptureMessage(this);
                    if (mStep == 2) {
                        SetMapIcon19Locked(1);
                        SetMapIcon18Locked(1);
                        mStep = 0;
                        mState = 9;
                    } else {
                        mStep = 0;
                        mState = 29;
                    }
                }
            }
            break;
        case 9:
            mIsPlayingState = 0;
            RemoveMapLineCharacters();
            gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
            SetCaptureLineStopping(this, 1);
            if (mStep == 0) {
                mFgmFadeState = 2;
                mFgmFadeTimer = 45;
            }
            mStep = mStep + 1;
            if (mStep > 60) {
                mStep = 0;
                mState = 10;
            }
            break;
        case 10:
            mIsPlayingState = 0;
            if (mStep == 0) {
                LevelRow *h;
                e = GetMapPlayerRecord(mPlayerIndex)->mLevel;
                if (e < 1) {
                    e = 1;
                } else if (e > gGameData->mLevelMax) {
                    e = gGameData->mLevelMax;
                }
                h = gGameData->mLevelTable + e - 1;
                g = GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex));
                j = g->mHpMax - h->mHpMax;
                k = g->mUnk_08 - h->mUnk_08;
                mSavedSoundSeqId = gModeMgr->GetSoundSeqId();
                gModeMgr->StartSoundSeqById(0x38103d, 0);
                RequestCaptureMessage(this, 0x12e000b, 0, j, k);
                mStep = 1;
            } else {
                if (gModeMgr->IsModeSoundSeqPlaying() == 0) {
                    gModeMgr->StartSoundSeqById(0x2c102c, 600);
                }
                if (IsCaptureMessageBusy(this) == 0) {
                    CloseCaptureMessage(this);
                    mStep = 0;
                    mState = 11;
                }
            }
            break;
        case 11:
            mIsPlayingState = 0;
            if (gModeMgr->IsModeSoundSeqPlaying() == 0) {
                gModeMgr->StartSoundSeqById(0x2c102c, 600);
            }
            if (mStep == 0) {
                func_02070878(data_020f4724, GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex))->mHpMax);
                mStep = 1;
            } else if (mStep < 60) {
                mStep = mStep + 1;
            } else if (mStep == 60) {
                gModeMgr->AddHealAmount(mPlayerIndex, data_020f4724->mUnk_0b4.mHpMax, 0);
                mStep = 100;
            } else if (mStep == 100) {
                if (gModeMgr->IsHealDone(mPlayerIndex) != 0) {
                    mStep = 0;
                    mState = 14;
                }
            }
            break;
        case 14:
            mIsPlayingState = 0;
            g = GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex));
            x = GetMapPlayerRecord(mPlayerIndex);
            x->mLevel = g->mLevel;
            RefreshLevelStats(x);
            SyncStatusVariables(x);
            SetHp(GetMapPlayerRecord(mPlayerIndex), data_020f4724->mUnk_204);
            if (AreAllPokemonCaptured() != 0) {
                mStep = 0;
                mState = 29;
            } else {
                SetCaptureLineStopping(this, 0);
                u8 *x = &gInputMgr->mCaptureLineInput.mDisabled;
                *x = 0;
                x[1] = *x;
                mFgmFadeState = 1;
                mFgmFadeTimer = 45;
                gModeMgr->StartSoundSeqById(mSavedSoundSeqId, 120);
                mStep = 0;
                mState = 2;
            }
            break;
        case 24:
            mShowingLineup = 1;
            mCameraOffsetZ = 0x60000;
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (IsMainScreenFadedIn(gModeMgr) != 0) {
                ClearReleaseSelection(this);
                func_02070aac(data_020f4724, 7, 128, 96, 0);
                CloseCaptureMessage(this);
                RequestCaptureInstantMessage(this, 0x12e0005, 0, GetPartyExcessCount(mPlayerIndex), 0);
                mState = 23;
            }
            break;
        case 23:
            mCameraOffsetZ = 0x60000;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->GetMenuChoice();
            }
            if (b == 0) {
                CloseCaptureMessage(this);
                mWaitTimer = 2;
                mState = 26;
            } else if (b == 1) {
                s32 n = GetPartyExcessCount(mPlayerIndex);
                s32 i = mLineupCount - 1;
                while (n > 0) {
                    if (mLineup[i].mPokemon != 0) {
                        if (IsRemovableMember(&gGameData->mParties[mPlayerIndex], mLineup[i].mMemberIndex) != 0) {
                            n = n - 1;
                            mLineup[i].mPokemon->mCharacterFlags |= 0x200;
                        }
                    }
                    i = i - 1;
                }
                CloseCaptureMessage(this);
                mWaitTimer = 2;
                mState = 27;
            }
            break;
        case 26:
            mShowingLineup = 1;
            mCameraOffsetZ = 0x60000;
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (IsMainScreenFadedIn(gModeMgr) != 0) {
                if (IsMenuMgrChoiceOpen(data_020f4724) == 0) {
                    ShowMapIcon12(this);
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0004, 0);
                    mRefusedTimer = 0;
                    ClearLineupPick(this);
                    mState = 25;
                }
            }
            break;
        case 25:
            mMenuBackPressed = 0;
            if (mRefusedTimer != 0) {
                if (mRefusedTimer == 200) {
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0002, mRefusedName);
                }
                mRefusedTimer = mRefusedTimer - 1;
                if (mRefusedTimer == 0) {
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0004, 0);
                }
            }
            if (CountMarkedLineupPokemon(this) > 0) {
                if (mIcon13Shown == 0) {
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->OpenMenuIconSet(13);
                    }
                    mIcon13Shown = 1;
                }
            } else if (mIcon13Shown != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(13);
                }
                mIcon13Shown = 0;
            }
            mCameraOffsetZ = 0x60000;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->GetMenuChoice();
            }
            if (b == 6 && CountMarkedLineupPokemon(this) > 0) {
                CloseCaptureMessage(this);
                if (CountMarkedLineupPokemon(this) <= 0) {
                    mState = 26;
                } else {
                    mWaitTimer = 60;
                    mState = 27;
                }
            } else if (b == 8) {
                CloseCaptureMessage(this);
                if (GetPartyExcessCount(mPlayerIndex) > 0) {
                    mWaitTimer = 2;
                    mState = 24;
                } else {
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->CloseMenuIconSet(12);
                    }
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->CloseMenuIconSet(13);
                    }
                    mIcon13Shown = 0;
                    mState = 29;
                }
            }
            break;
        case 27:
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (IsMenuMgrChoiceOpen(data_020f4724) == 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(12);
                }
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(13);
                }
                mIcon13Shown = 0;
                Pokemon *n = 0;
                for (s32 i = 0; i < mLineupCount; i++) {
                    p = mLineup[i].mPokemon;
                    if (p != 0) {
                        if ((p->mCharacterFlags & 0x3e0) != 0) {
                            if (n == 0) {
                                n = p;
                            } else {
                                n = 0;
                                break;
                            }
                        }
                    }
                }
                for (s32 i = 0; i < mLineupCount; i++) {
                    if (mLineup[i].mPokemon != 0) {
                        if ((*(const u32 *) &mLineup[i].mPokemon->mCharacterFlags & 0x3e0) != 0) {
                            mLineup[i].mPokemon->mCharacterFlags &= ~0x200;
                            mLineup[i].mPokemon->StartForcedLeave();
                            mLineup[i].mSpecies = 0;
                        }
                    }
                }
                CloseCaptureMessage(this);
                if (n != 0) {
                    RequestCaptureSizedInstantMessage(this, 0x12e0006, n->GetSpeciesNo());
                } else {
                    RequestCaptureSizedInstantMessage(this, 0x12e0007, 0);
                }
                mState = 28;
            }
            break;
        case 28: {
            s32 n = 0;
            for (s32 i = 0; i < mLineupCount; i++) {
                if (mLineup[i].mPokemon != 0) {
                    if (mLineup[i].mSpecies == 0) {
                        if (mLineup[i].mPokemon->HasFinishedForcedLeave() == 0) {
                            n = 1;
                            break;
                        }
                    }
                }
            }
            if (n == 0) {
                for (s32 i = 0; i < mLineupCount; i++) {
                    if (mLineup[i].mPokemon != 0) {
                        if (mLineup[i].mSpecies == 0) {
                            Player *t;
                            j = mLineup[i].mMemberIndex;
                            t = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], j);
                            if (t != 0) {
                                delete t;
                            }
                            RemoveMemberAt(&gGameData->mParties[mPlayerIndex], j);
                            delete mLineup[i].mPokemon;
                            mLineup[i].mPokemon = 0;
                            mLineup[i].mMemberIndex = -1;
                            for (l = 0; l < mLineupCount; l++) {
                                m = mLineup[l].mMemberIndex;
                                if (m != -1 && m > j) {
                                    mLineup[l].mMemberIndex = m - 1;
                                }
                            }
                        }
                    }
                }
                CloseCaptureMessage(this);
                if (CountRemovableMembers(&gGameData->mParties[mPlayerIndex]) == 0) {
                    mState = 29;
                } else if (mPartyOverLimit != 0 && GetPartyExcessCount(mPlayerIndex) < 1) {
                    mState = 29;
                } else {
                    mWaitTimer = 60;
                    mState = 26;
                }
            }
            break;
        }
        case 29:
            mIsPlayingState = 0;
            break;
        default:
            break;
    }
    if (f != mCameraOffsetZ) {
        Vec3 v = mOrigin;
        v.x += 0x11000;
        v.z += mCameraOffsetZ + 0xc800;
        gMapMgr->mMainCamera->LookAtPoint(&v, 0);
    }
    if (mState == 2 || mState == 8 || mState == 19 || mState == 21 || mState == 22 || mState == 29) {
        UpdateMapWeather(&mWeather);
    }
    UpdateMosaicRamp(this);
    UpdateWhiteFlash(this);
    UpdateCaptureClock(this);
    for (s32 i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mPendingScores[i]) != 0) {
            Pokemon *r2 =
                IsCharacterHandleValid(&mPendingScores[i]) ? (Pokemon *) mPendingScores[i].mCharacter.mCharacter : 0;
            if (r2->mCaptureFinished != 0) {
                if (mScoringEnabled != 0) {
                    s32 j2 = mPendingScores[i].mScore;
                    s32 k2 = mPendingScores[i].mTimeBonus;
                    s32 c2 = r2->mExtraLoopCount - 1;
                    s32 d2 = r2->mJointCaptureCount;
                    if (c2 < 0) {
                        c2 = 0;
                    } else if (c2 > 10) {
                        c2 = 10;
                    }
                    e = c2 * 60 + k2;
                    e = mClock + e;
                    if ((u32) e < 0x14996ff) {
                        mClock = e;
                    } else {
                        mClock = 0x14996ff;
                    }
                    if (d2 > 1) {
                        mTimeBonusMgr->SpawnTimeBonus(r2->GetPosition(), d2);
                        j2 = j2 * d2;
                    }
                    if (j2 > 0) {
                        gModeMgr->AddTrialScore(mPlayerIndex, j2);
                    }
                }
                SetCharacterHandle(&mPendingScores[i].mCharacter, 0);
            }
        }
    }
    return 0;
}

BOOL IsSlowMotionSkipFrame(MapSnatch *mapSnatch) {
    if (mapSnatch->mSlowMotion != 0) {
        if (mapSnatch->mSlowMotionFrames % 5 > 0) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 MapSnatch::UpdateAll() {
    s32 r;
    s32 b;
    UpdateCaptureMessage(this);
    r = UpdateEffectsAndState();
    UpdateLineStopFrames(this);
    if (IsSlowMotionSkipFrame(this) != 0) {
        return r;
    }
    if (IsWhiteFlashRunning(this) != 0) {
        return r;
    }
    if (IsCaptureInLevelUp(this) != 0) {
        if (mCaptureLineEnabled != 0) {
            if (IsCaptureLineStopped(this) == 0) {
                UpdateCaptureLine(mCaptureLine);
            }
        }
        return r;
    }
    if (mUpdateDisabled != 0) {
        UpdateEffectMgr(&mEffectMgr);
    } else {
        NopMapBg(mMapBg);
        if (mSecondMapBg != 0) {
            NopMapBg(mSecondMapBg);
        }
        if (mShowingLineup != 0) {
            UpdatePokemonList(&mLineupList);
            UpdatePokemonMovement(&mLineupList);
            PlacePokemonSprites(&mLineupList);
        } else {
            b = 1;
            if (mState == 19) {
                b = 0;
            }
            if (b != 0) {
                UpdatePokemonList(&mPokemonList);
            }
            if (b != 0) {
                UpdatePokemonList(&mLineupList);
            }
            UpdateEffectMgr(&mEffectMgr);
            UpdateCollisions(&gCollisionList);
            UpdateHitAreas(&mHitAreas);
            UpdateScreenShake(&mScreenShake);
            if (b != 0) {
                UpdatePokemonMovement(&mPokemonList);
            }
            if (b != 0) {
                UpdatePokemonMovement(&mLineupList);
            }
            if (b != 0) {
                PlacePokemonSprites(&mPokemonList);
            }
            if (b != 0) {
                PlacePokemonSprites(&mLineupList);
            }
            if (mState == 2 || mState == 8 || mState == 19 || mState == 21 || mState == 22 || mState == 29) {
                if (mCaptureLineEnabled != 0) {
                    if (IsCaptureLineStopped(this) == 0) {
                        UpdateCaptureLine(mCaptureLine);
                    }
                }
            }
        }
        UpdateDamageMosaic(this);
    }
    return r;
}

void MapSnatch::Animate() {
    CaptureLine *p;
    UpdateCaptureMenuButtons(this);
    if (IsSlowMotionSkipFrame(this) != 0) {
        return;
    }
    if (IsWhiteFlashRunning(this) != 0) {
        return;
    }
    if (IsCaptureInLevelUp(this) != 0) {
        return;
    }
    if (mShowingLineup != 0) {
        AnimatePokemonList(&mLineupList);
    } else {
        AnimatePokemonList(&mPokemonList);
        AdvanceAllEffectsAtPlayRate(&mEffectMgr);
    }
    AnimateMapWeather(&mWeather);
    if (mTimeBonusMgr != 0) {
        AdvanceTimeBonuses(mTimeBonusMgr);
    }
    if (mState == 2 || mState == 8 || mState == 19 || mState == 21 || mState == 22 || mState == 29) {
        if (mCaptureLineEnabled != 0) {
            p = mCaptureLine;
            AdvanceCaptureNumbers(&p->mNumberMgr);
            AdvanceEffectBase(&p->mAnchor);
            AdvanceEffectBase(&p->mLineFlash);
        }
    }
}

void SetCaptureLineStopping(MapSnatch *mapSnatch, s32 stopping) {
    if (stopping != 0) {
        if (mapSnatch->mLineStopFrames == 0) {
            mapSnatch->mLineStopFrames = 1;
        }
    } else {
        mapSnatch->mLineStopFrames = 0;
    }
}

void UpdateLineStopFrames(MapSnatch *mapSnatch) {
    if (mapSnatch->mLineStopFrames != 0) {
        if (mapSnatch->mLineStopFrames < 20) {
            mapSnatch->mLineStopFrames++;
        }
    }
}

BOOL IsCaptureLineStopped(MapSnatch *mapSnatch) {
    return mapSnatch->mLineStopFrames == 20;
}

BOOL ShouldDrawCaptureLine(MapSnatch *mapSnatch) {
    if (mapSnatch->mState == 2 || mapSnatch->mState == 8 || mapSnatch->mState == 9 || mapSnatch->mState == 10 ||
        mapSnatch->mState == 11 || mapSnatch->mState == 12 || mapSnatch->mState == 13 || mapSnatch->mState == 14 ||
        mapSnatch->mState == 29) {
        return TRUE;
    }
    return FALSE;
}

void MapSnatch::DrawAll(MapCamera *a) {
    s32 x = mLookAtInMap.x >> 9;
    s32 z = mLookAtInMap.z >> 9;
    QueueCaptureMosaic(this);
    SetFirstMapBgScroll(x, z);
    SetSecondMapBgScroll(x, z);
    AdvanceMapBgAnims(mMapBg);
    if (mSecondMapBg != 0) {
        AdvanceMapBgAnims(mSecondMapBg);
    }
    if (mDrawHidden == 0) {
        if (a->SetupMapView(this) != 0) {
            SetupShadowDraw(gShadowMgr);
            DrawPokemonShadows(&mPokemonList);
            DrawPokemonShadows(&mLineupList);
            DrawQueuedShadows(gShadowMgr);
            a->ReleaseMapView();
        }
        if (a->SetupMapView(this) != 0) {
            DrawPokemonList(&mPokemonList);
            DrawPokemonList(&mLineupList);
            DrawAllEffects(&mEffectMgr, 0x7fff);
            a->ReleaseMapView();
        }
        if (a->SetupMapView(this) != 0) {
            DrawPokemonDiscs(&mPokemonList);
            DrawPokemonDiscs(&mLineupList);
            a->ReleaseMapView();
        }
        if (mState != 1 && mState != 4 && mState != 5 && mState != 6 && mState != 7 && mState != 23 && mState != 24 &&
            mState != 25 && mState != 26 && mState != 27 && mState != 28) {
            DrawMapWeather(&mWeather);
        }
        if (ShouldDrawCaptureLine(this) != 0) {
            if (mCaptureLineEnabled != 0) {
                mCaptureLine->DrawLoops();
            }
        }
        if (ShouldDrawCaptureLine(this) != 0) {
            UpdateDamageFlash(this);
            if (mCaptureLineEnabled != 0) {
                mCaptureLine->Draw();
            }
        }
        if (a->SetupMapView(this) != 0) {
            if (mTimeBonusMgr != 0) {
                DrawTimeBonuses(mTimeBonusMgr);
            }
            a->ReleaseMapView();
        }
        DrawCoverPolygon();
    }
}

int ShowPickMessage(MapSnatch *mapSnatch, s32 checkOnly) {
    s32 isUsable;
    Pokemon *pokemon;
    s32 currentHp;
    s32 hpCost;
    s32 messageId;
    s32 typeSpeciesOrCost;
    isUsable = 1;
    if (mapSnatch->mPickedIndex != -1) {
        pokemon = mapSnatch->mLineup[mapSnatch->mPickedIndex].mPokemon;
        currentHp = 0;
        hpCost = 0;
        messageId = 0xd60000;
        typeSpeciesOrCost = pokemon->GetLineType();
        if (mapSnatch->mLineup[mapSnatch->mPickedIndex].mIsPartner != 0) {
            typeSpeciesOrCost = pokemon->GetCharacterId();
            if (data_020f4724->mUnk_0b4.mPartnerGauge < 1) {
                if (typeSpeciesOrCost == 191) {
                    messageId = 0xd6001e;
                } else if (typeSpeciesOrCost == 193) {
                    messageId = 0xd60020;
                }
                isUsable = 0;
            } else if (typeSpeciesOrCost == 191) {
                messageId = 0xd6001d;
            } else if (typeSpeciesOrCost == 193) {
                messageId = 0xd6001f;
            }
        } else if (typeSpeciesOrCost == 16) {
            typeSpeciesOrCost = pokemon->GetLineTypeHpCost();
            if (typeSpeciesOrCost == 0) {
                messageId = 0xd60015;
                isUsable = currentHp;
            } else {
                hpCost = typeSpeciesOrCost;
                messageId = 0xd60012;
                currentHp = data_020f4724->mUnk_204;
            }
        } else if (typeSpeciesOrCost == 9) {
            messageId = 0xd60001;
        } else if (typeSpeciesOrCost == 12) {
            messageId = 0xd60002;
        } else if (typeSpeciesOrCost == 2) {
            messageId = 0xd60003;
        } else if (typeSpeciesOrCost == 10) {
            messageId = 0xd60004;
        } else if (typeSpeciesOrCost == 4) {
            messageId = 0xd60005;
        } else if (typeSpeciesOrCost == 7) {
            messageId = 0xd60006;
        } else if (typeSpeciesOrCost == 13) {
            messageId = 0xd60007;
        } else if (typeSpeciesOrCost == 11) {
            messageId = 0xd6001b;
        } else if (typeSpeciesOrCost == 14) {
            messageId = 0xd60008;
        } else if (typeSpeciesOrCost == 5) {
            messageId = 0xd60021;
        } else if (typeSpeciesOrCost == 3) {
            messageId = 0xd60022;
        } else if (typeSpeciesOrCost == 6) {
            messageId = 0xd60023;
        } else if (typeSpeciesOrCost == 1) {
            messageId = 0xd60024;
        }
        if (checkOnly == 0) {
            CloseCaptureMessage(mapSnatch);
            RequestCaptureInstantMessage(mapSnatch, messageId, 0, currentHp, hpCost);
        }
    }
    return isUsable;
}

s32 MapSnatch::PickPokemon(Pokemon *pokemon) {
    s32 j;
    s32 i;
    s32 n;
    s32 k;
    s32 l;
    s32 m;
    s32 f;
    s32 x;
    s32 y;
    if (IsMainScreenFadedIn(gModeMgr) == 0) {
        return 0;
    }
    if (mCaptureStopped == 0 && mLineupToggleRequested == 0 && mMenuBackPressed == 0 && mStopRequested == 0) {
        if (pokemon == 0) {
            if (mState == 5) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->CloseMenuIconSet(0x12);
                }
                SetMapIcon12Locked(0);
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~0x200;
                    }
                }
                CloseCaptureMessage(this);
                ClearLineupPick(this);
                mState = 4;
            } else if (mState == 4) {
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~0x200;
                    }
                }
                CloseCaptureMessage(this);
                ClearLineupPick(this);
            }
            return 0;
        }
        if (mState == 4 || mState == 5) {
            for (i = 0; i < mLineupCount; i++) {
                if (mLineup[i].mPokemon == pokemon) {
                    if (mPickedIndex == i) {
                        f = 1;
                    } else {
                        f = 0;
                    }
                    if (f == 0) {
                        if (mPickedIndex != -1) {
                            if (mLineup[mPickedIndex].mPokemon != 0) {
                                mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~0x200;
                            }
                        }
                        pokemon->mCharacterFlags |= 0x200;
                        mPickedIndex = i;
                        ModeMgr *o = gModeMgr;
                        x = pokemon->GetCharacterId();
                        y = pokemon->GetNoInKind();
                        o->RequestMenu(2, x, y, 0);
                    }
                    n = ShowPickMessage(this, f);
                    if (mState == 4) {
                        if (n != 0) {
                            func_02070aac(data_020f4724, 9, 0x80, 0x60, 0);
                            SetMapIcon12Locked(1);
                            mState = 5;
                            if (mLineup[i].mMemberIndex != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        return 0;
                    } else if (mState == 5) {
                        if (n != 0) {
                            if (mLineup[i].mMemberIndex != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        if (data_020f4724->mUnk_09c != 0) {
                            data_020f4724->mUnk_09c->CloseMenuIconSet(0x12);
                        }
                        SetMapIcon12Locked(0);
                        mState = 4;
                        return 0;
                    }
                }
            }
        } else if (mState == 25) {
            n = mLineupCount;
            j = -1;
            for (i = 0; i < n; i++) {
                if (mLineup[i].mPokemon == pokemon) {
                    j = mLineup[i].mMemberIndex;
                    break;
                }
            }
            if (j != -1) {
                k = mPickedIndex;
                mPickedIndex = j;
                if (IsRemovableMember(&gGameData->mParties[mPlayerIndex], j) == 0) {
                    pokemon->mCharacterFlags &= ~0x200;
                    mRefusedTimer = 200;
                    mRefusedName = pokemon->GetSpeciesNo();
                    if (mPickedIndex != k) {
                        ModeMgr *o = gModeMgr;
                        l = pokemon->GetCharacterId();
                        m = pokemon->GetNoInKind();
                        o->RequestMenu(2, l, m, 0);
                    }
                    return 5;
                }
                if ((*(s32 *) &pokemon->mCharacterFlags & 0x3e0) == 0) {
                    pokemon->mCharacterFlags |= 0x200;
                    if (mPickedIndex != k) {
                        ModeMgr *o = gModeMgr;
                        l = pokemon->GetCharacterId();
                        m = pokemon->GetNoInKind();
                        o->RequestMenu(2, l, m, 0);
                    }
                    return 3;
                }
                pokemon->mCharacterFlags &= ~0x200;
                gModeMgr->RequestMenu(2, 0, 0, 0);
                ClearLineupPick(this);
                return 4;
            }
        }
    }
    return 0;
}

void MapSnatch::StartCapture() {
    mUpdateDisabled = 0;
    SetCaptureLineEnabled(1);
    if (mState != 0) {
        return;
    }
    mIcon18Off = 0;
    mIcon19Off = 0;
    mIcon12Off = 1;
    if (CountLineupPokemon() > 0 && mIcon19Forbidden == 0) {
        SetMapIcon19Locked(0);
    }
    if (mIcon19Forbidden != 0 && data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->SetMenuIconKindParked(19, 1);
    }
    if (mIcon18Forbidden == 0) {
        SetMapIcon18Locked(0);
    }
    StopLineDrawing();
    mState = 2;
}

void MapSnatch::StopCapture() {
    mCaptureStopped = 1;
    RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    if (gModeMgr->IsTrialRequested(mPlayerIndex) == 0) {
        SetCaptureLineStopping(this, 1);
    }
}

BOOL MapSnatch::IsCaptureFinished() {
    return mState == 29;
}

void MapSnatch::SetMapIcon19Locked(s32 locked) {
    mIcon19Unlocked = locked == 0;
}

void MapSnatch::SetMapIcon18Locked(s32 locked) {
    if (locked == 0 && mIcon18Forbidden != 0) {
        return;
    }
    mIcon18Unlocked = locked == 0;
}

void MapSnatch::SetMapIcon12Locked(s32 locked) {
    mIcon12Unlocked = locked == 0;
}

void LockMapCaptureMenu(MapSnatch *mapSnatch) {
    gModeMgr->SetCaptureMenuLocked(mapSnatch->mPlayerIndex, 1);
    mapSnatch->mIcon12Off = 0;
}

void UnlockMapCaptureMenu(MapSnatch *mapSnatch) {
    gModeMgr->SetCaptureMenuLocked(mapSnatch->mPlayerIndex, 0);
    mapSnatch->mIcon19Off = 0;
    mapSnatch->mIcon12Off = 1;
    mapSnatch->SetMapIcon12Locked(1);
}

void MapSnatch::AddCaptureSpawns(MapCreateParams *params) {
    s32 e;
    s32 j;
    s32 n;
    s32 k;
    if (params->mSpawnCount != 0) {
        Vec3 v = mHomeLookAt;
        for (e = 0; e < params->mSpawnCount; e++) {
            PokemonSpawnParams s;
            Pokemon *p;
            s.mSpecies = params->mSpawns[e].mSpecies;
            s.mKind = 2;
            s.mPokemonFlags = params->mSpawns[e].mPokemonFlags;
            s.mPosition.x = v.x + params->mSpawns[e].mPosX;
            s.mPosition.y = 0x19000;
            s.mPosition.z = v.z + params->mSpawns[e].mPosZ;
            s.mHeading = 0x3244;
            s.mSpawnMapId = 0;
            s.mSpawnId = -1;
            s.mPartyIndex = mPlayerIndex;
            s.mSourcePokemon = 0;
            s.mUnk_2a = 0;
            p = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&s, this);
            p->SetState15();
            for (j = 0; j < 8; j++) {
                if (IsCharacterHandleValid(&mTargets[j]) == 0) {
                    SetCharacterHandle(&mTargets[j].mCharacter, p);
                    mTargets[j].mScore = params->mSpawns[e].mScore;
                    mTargets[j].mTimeBonus = params->mSpawns[e].mTimeBonus;
                    mTargets[j].mStaysCounted = params->mSpawns[e].mStaysCounted;
                    mTargets[j].mCaptureRecorded = 0;
                    break;
                }
            }
        }
    }
    if (params->mSecondSpawnCount != 0) {
        n = mLineupCount;
        for (k = 0; k < params->mSecondSpawnCount; k++) {
            if (n < 32) {
                Vec3 w;
                SetVec(&w, 0, 0, 0);
                mLineup[n].mPokemon = CreateLineupPokemon(this, params->mSecondSpawns[k].mSpecies, &w, 0);
                mLineup[n].mSpecies = params->mSecondSpawns[k].mSpecies;
                mLineup[n].mMemberIndex = -1;
                mLineup[n].mIsPartner = 0;
                n++;
            }
        }
        mLineupCount = n;
        ArrangeLineup(this);
    }
}

void MapSnatch::StartSlowMotion() {
    gModeMgr->StopCurrentSoundSeq(0);
    mFgmFadeState = 2;
    mFgmFadeTimer = 0;
    mSlowMotion = 1;
    mSlowMotionFrames = 0;
}

void MapSnatch::SetBgColorsInverted(u8 a) {
    Map::SetBgColorsInverted(a);
}

void MapSnatch::DeleteTargetsOfSpecies(s32 species) {
    s32 i;
    Pokemon *p;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            p = IsCharacterHandleValid(&mTargets[i]) ? (Pokemon *) mTargets[i].mCharacter.mCharacter : 0;
            if (species == p->GetSpeciesId()) {
                if ((p->mCharacterFlags & 0x10) != 0) {
                    if (p->IsCaptured() == 0) {
                        delete p;
                        SetCharacterHandle(&mTargets[i].mCharacter, 0);
                    }
                }
            }
        }
    }
}

void MapSnatch::DeleteAllTargets() {
    s32 i;
    Pokemon *p;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            p = IsCharacterHandleValid(&mTargets[i]) ? (Pokemon *) mTargets[i].mCharacter.mCharacter : 0;
            delete p;
            SetCharacterHandle(&mTargets[i].mCharacter, 0);
        }
    }
}

void MapSnatch::SetLineLengthLimit(s32 lengthLimit) {
    mCaptureLine->mLengthLimit = lengthLimit;
}

void MapSnatch::ApplyLineBreakPenalty() {
    if (mTimePenaltyEnabled != 0) {
        if (mClock > 600) {
            mClock -= 600;
        } else {
            mClock = 0;
        }
    }
}

void MapSnatch::ApplyLineHitPenalty() {
    if (mTimePenaltyEnabled != 0) {
        if (mClock > 600) {
            mClock -= 600;
        } else {
            mClock = 0;
        }
    } else if (data_020f4724->mUnk_204 > 0) {
        func_0207085c(data_020f4724);
        AddStat(gPlayStats, 0x11000009, 1);
    }
}

s32 MapSnatch::GetMaxCapturedAtOnce() {
    return mCaptureLine->mMaxCapturedAtOnce;
}

void MapSnatch::SetLineNeedsAllAtOnce(u8 a) {
    mCaptureLine->mNeedsAllAtOnce = a;
}

void MapSnatch::AddCapture(Character *character, s32 b) {
    s16 x;
    s16 y;
    s32 k;
    s32 i;
    s32 j;
    k = -1;
    for (i = 0; i < 8; i++) {
        if ((IsCharacterHandleValid(&mTargets[i]) ? mTargets[i].mCharacter.mCharacter : 0) == character) {
            k = i;
            break;
        }
    }
    mCaptureCount++;
    if (mScoringEnabled != 0 && mCaptureStopped == 0) {
        if (k != -1) {
            x = mTargets[k].mScore;
            y = mTargets[k].mTimeBonus;
        } else {
            x = 0;
            y = 0;
        }
        for (j = 0; j < 8; j++) {
            if (IsCharacterHandleValid(&mPendingScores[j]) == 0) {
                SetCharacterHandle(&mPendingScores[j].mCharacter, character);
                mPendingScores[j].mScore = x;
                mPendingScores[j].mTimeBonus = y;
                break;
            }
        }
    }
}

void MapSnatch::StartHoldOthers(Pokemon *a) {
    Pokemon *p;
    StartMapExtraTint(this, 0x294a, 40);
    for (p = mPokemonList.mFirst; p != 0; p = p->mNext) {
        if (p != a) {
            SetWaitControl(gCharacterMgr, p);
        }
    }
}

void MapSnatch::StopHoldOthers() {
    Pokemon *p;
    StartMapExtraTint(this, 0x5294, 40);
    for (p = mPokemonList.mFirst; p != 0; p = p->mNext) {
        RemoveActionControl(gCharacterMgr, p);
    }
}

void StartAssistTint(MapSnatch *mapSnatch, s32 assistOnly) {
    Pokemon *pokemon;
    StartMapExtraTint(mapSnatch, 0x5294, 20);
    for (pokemon = mapSnatch->mPokemonList.mFirst; pokemon != 0; pokemon = pokemon->mNext) {
        if (assistOnly == 0 || pokemon == mapSnatch->mAssistPokemon) {
            pokemon->mCharacterFlags |= 0x20000;
        } else {
            pokemon->mCharacterFlags &= ~0x20000;
        }
    }
}

void StopAssistTint(MapSnatch *mapSnatch) {
    StartMapExtraTint(mapSnatch, 0x7fff, 20);
}

void MapSnatch::StartWhiteFlash() {
    mFlashState = 1;
}

void MapSnatch::RequestShakeEvent() {
    mShakeEventRequested = 1;
}

BOOL MapSnatch::IsShakeEventActive() {
    if (mShakeEventRequested != 0) {
        return TRUE;
    }
    return mState == 21;
}

void MapSnatch::RequestTelopEnd(s16 telopId) {
    mTelopEndRequested = 1;
    mTelopId = telopId;
}

BOOL MapSnatch::IsTelopEndActive() {
    if (mTelopEndRequested != 0) {
        return TRUE;
    }
    return mState == 22;
}

void MapSnatch::RequestStopCapture() {
    mStopRequested = 1;
}

s32 MapSnatch::GetCaptureRecords(MapCaptureRecord **a) {
    *a = mRecords;
    return mRecordCount;
}

s32 MapSnatch::RecordCapture(Pokemon *a) {
    s32 r;
    s32 j;
    s32 i;
    r = 0;
    j = -1;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            if ((IsCharacterHandleValid(&mTargets[i]) ? (Pokemon *) mTargets[i].mCharacter.mCharacter : 0) == a) {
                j = i;
                break;
            }
        }
    }
    if (j != -1) {
        if (mTargets[j].mCaptureRecorded != 0) {
            return 0;
        }
    }
    if (j != -1) {
        mTargets[j].mCaptureRecorded = 1;
        if (mRecordCount < 8) {
            mRecords[mRecordCount].mPokemon = a;
            mRecords[mRecordCount].mTargetIndex = j;
            mRecords[mRecordCount].mSpecies = a->GetCharacterId();
            mRecordCount++;
        }
    } else {
        a->mCharacterFlags |= 4;
        if (mRecordCount < 8) {
            mRecords[mRecordCount].mPokemon = 0;
            mRecords[mRecordCount].mTargetIndex = -1;
            mRecords[mRecordCount].mSpecies = a->GetCharacterId();
            mRecordCount++;
        }
    }
    if (mExperienceDisabled == 0) {
        s32 t = a->GetGrantedExperience();
        PlayerRecord *q;
        u32 nextLevelExperience;
        AddExperience(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]], t);
        mGainedExperience += t;
        q = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]];
        {
            u16 h = q->mLevel;
            if (h == GetLevelCap(q)) {
                return 0;
            }
        }
        nextLevelExperience =
            GetNextLevelExperience(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]]);
        if (nextLevelExperience == 0) {
            return 0;
        }
        if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]].mExperience >=
            nextLevelExperience) {
            r = 1;
        }
    }
    return r;
}

inline MapBase::~MapBase() {}

static inline u32 GetMapCsvBufferSize(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

static inline BOOL IsMapCsvFileOpen(CompressibleFile *compressibleFile) {
    return (compressibleFile->mStat & 0x10) != 0 ? TRUE : FALSE;
}

int RecordFreshCaptures(MapSnatch *mapSnatch) {
    s32 leveledUp = 0;
    Pokemon *pokemon = mapSnatch->GetPokemonList()->mFirst;
    while (pokemon != 0) {
        if (pokemon->IsCaptured() != 0) {
            u32 flags = pokemon->mCharacterFlags;
            if ((flags & 0x10) == 0 && (flags & 4) == 0) {
                if (mapSnatch->RecordCapture(pokemon) != 0) {
                    leveledUp = 1;
                }
            }
        }
        pokemon = pokemon->mNext;
    }
    return leveledUp;
}

BOOL IsCaptureInLevelUp(MapSnatch *mapSnatch) {
    return (u32) (mapSnatch->mState - 9) <= 5 ? TRUE : FALSE;
}

BOOL ShouldEndCapture(MapSnatch *mapSnatch) {
    if (mapSnatch->mEndCheckDisabled != 0) {
        return FALSE;
    }
    if (mapSnatch->AreAllPokemonCaptured() != 0) {
        return TRUE;
    }
    return mapSnatch->IsOnlyKind3ActiveOnMap();
}

void MapSnatch::StartDamageEffect(s32 level) {
    if (level == 0) {
        mDamageEffectLevel = 0;
        mDamageEffectTimer = 0;
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = 0;
        return;
    }
    u32 c = gDamageEffectParams[level].mShakePatternId;
    u32 d = gDamageEffectParams[level].mFrameCount;
    u32 e = gDamageEffectParams[level].mMosaicFrameCount;
    StartShakePattern(&mScreenShake, c);
    if (mDamageEffectLevel < level) {
        mDamageEffectLevel = level;
        mDamageEffectTimer = d;
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = e;
    } else if (mDamageEffectLevel == level) {
        if (mDamageEffectTimer < d) {
            mDamageEffectTimer = d;
        }
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = e;
    }
}

void UpdateDamageMosaic(MapSnatch *mapSnatch) {
    if (mapSnatch->mDamageMosaicTimer != 0) {
        mapSnatch->mDamageMosaicTimer--;
    }
    mapSnatch->mDamageMosaicSize = mapSnatch->mDamageMosaicTimer >> 2;
}

void UpdateDamageFlash(MapSnatch *mapSnatch) {
    if (mapSnatch->mDamageEffectLevel != 0) {
        if (mapSnatch->mDamageEffectTimer != 0) {
            mapSnatch->mDamageEffectTimer--;
        }
        if (mapSnatch->mDamageEffectTimer == 0) {
            mapSnatch->mDamageEffectLevel = 0;
        }
        mapSnatch->mDamageFlashFrames++;
    }
    if (mapSnatch->mDamageEffectLevel != 0) {
        if (mapSnatch->mDamageFlashFrames < 4) {
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_MTX_MODE = 0;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_COLOR = 0x318c;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_POLYGON_ATTR = 0x001f00c0;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0xf000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0x1000f000;
            reg_G3_END_VTXS = 0;
            SetMainVisiblePlanes(gModeMgr, 1);
        }
    } else {
        SetMainVisiblePlanes(gModeMgr, mapSnatch->mSavedVisiblePlanes);
    }
}

void MapSnatch::SetPickMessageHidden(s32 hidden) {
    if (hidden != 0) {
        if (IsCaptureMessageBusy(this) == 0) {
            return;
        }
        CloseCaptureMessage(this);
        return;
    }
    if (mState == 4 || mState == 5) {
        ShowPickMessage(this, 0);
    }
}

void ClearReleaseSelection(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mPokemon != 0) {
            mapSnatch->mLineup[i].mPokemon->mCharacterFlags &= ~0x200;
        }
    }
    gModeMgr->RequestMenu(2, 0, 0, 0);
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->CloseMenuIconSet(12);
    }
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->CloseMenuIconSet(13);
    }
    mapSnatch->mIcon13Shown = 0;
}

void ShowMapIcon12(MapSnatch *mapSnatch) {
    gModeMgr->RequestMenu(2, 0, 0, 0);
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->OpenMenuIconSet(12);
    }
}

void MapSnatch::StartReleaseSelection() {
    mPartyOverLimit = GetPartyExcessCount(mPlayerIndex) > 0;
    if (mPartyOverLimit != 0) {
        mState = 0x18;
    } else {
        mState = 0x1a;
    }
}

BOOL MapSnatch::IsReleaseSelectionDone() {
    return mState == 0x1d;
}

s32 MapSnatch::GetReleaseCount() {
    s32 r = 0;
    if (mIsReleaseMap != 0) {
        r = CountMarkedLineupPokemon(this);
    }
    return r;
}

MapMgr::MapMgr() : mCharacterMgr(0x5c) {
    gMapMgr = this;
    LoadMapCsv();
}

Billboard::Billboard() {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

void MapMgr::LoadMapCsv() {
    CompressibleFile compressibleFile;
    DataFile dataFile;
    InitAndOpenFile(&compressibleFile, "map/map_csv");
    mMapCsv = AllocBlock(GetMapCsvBufferSize(&compressibleFile, 1));
    ReadFileData(&compressibleFile, mMapCsv, 0);
    DC_FlushRange(mMapCsv, GetFileDataSize(&compressibleFile));
    {
        u32 fileDataSize = GetFileDataSize(&compressibleFile);
        void *t = mMapCsv;
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, t, fileDataSize);
    }
    mMapParams = (MapParams *) FindDataFileEntry(&dataFile, "mapparam");
    MapTerrainRecord *attrRows = (MapTerrainRecord *) FindDataFileEntry(&dataFile, "attrparam");
    MapTerrainRecord *attrRowsEnd = (MapTerrainRecord *) FindDataFileEntry(&dataFile, "attrparamend");
    s32 n = attrRowsEnd - attrRows;
    MapTerrainRecord *m = attrRows;
    s32 i;
    s32 k;
    for (k = 0; k < n; k++) {
        if (attrRows[k].mTerrainBit <= 1) {
            m = &attrRows[k];
            break;
        }
    }
    for (i = 0; i < 32; i++) {
        u32 b = 1 << i;
        s32 j;
        mAttrParams[i] = *m;
        for (j = 0; j < n; j++) {
            if (b == attrRows[j].mTerrainBit) {
                mAttrParams[i] = attrRows[j];
                break;
            }
        }
    }
    u8 *sectionStart = FindDataFileEntry(&dataFile, "mapeventlist");
    u8 *b = FindDataFileEntry(&dataFile, "mapeventlistend");
    if (sectionStart != 0 && b != 0) {
        mEvents = (Unk02003260Q *) sectionStart;
        mEventCount = (b - sectionStart) / 0x58;
    } else {
        mEvents = 0;
        mEventCount = 0;
    }
    sectionStart = FindDataFileEntry(&dataFile, "yakumsg");
    b = FindDataFileEntry(&dataFile, "yakumsgend");
    if (sectionStart != 0 && b != 0) {
        mYakumonoMessages = (YakumonoMessage *) sectionStart;
        mYakumonoMessageCount = (b - sectionStart) / 0x3c;
    } else {
        mYakumonoMessages = 0;
        mYakumonoMessageCount = 0;
    }
    mMapEnvs = (MapEnvEntry *) FindDataFileEntry(&dataFile, "mapenv");
    if (IsMapCsvFileOpen(&compressibleFile)) {
        FS_CloseFile(&compressibleFile);
    }
    mCurrentMap = 0;
    mViewMap = 0;
    mMainCamera = 0;
    for (i = 0; i < 4; i++) {
        mMaps[i] = 0;
    }
}

MapMgr::~MapMgr() {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mMaps[i] != 0) {
            delete mMaps[i];
        }
    }
    FreeBlock(mMapCsv);
    gMapMgr = 0;
}

void MapMgr::UpdateMaps(s32 a) {
    u8 f[4];
    s32 z = 0;
    s32 i;
    s32 j;
    s32 b;
    for (i = 0; i < 4; i++) {
        if (mMaps[i] != 0) {
            f[i] = z;
            for (j = 0; j < 5; j++) {
                if (mCameras[j].mEnabled != 0) {
                    Vec3 v = GetCameraLookAt(&mCameras[j]);
                    if (mMaps[i]->ContainsPoint(&v) != 0) {
                        f[i] = 1;
                        break;
                    }
                }
            }
        }
    }
    if (mMainCamera != 0) {
        if ((a & 1) != 0) {
            for (b = 0; b < 4; b++) {
                if (mMaps[b] != 0) {
                    if (f[b] != 0) {
                        mMaps[b]->SetLookAt(GetCameraLookAtInMap(mMainCamera, mMaps[b]));
                    } else {
                        mMaps[b]->SetLookAt(GetCameraLookAt(mMainCamera));
                    }
                    if (f[b] != 0 || mMaps[b]->mUpdateMode != 2) {
                        mCurrentMap = mMaps[b];
                        if (mCurrentMap->BindFgmList() != 0) {
                            mCurrentMap->UpdateAll();
                            mCurrentMap->UnbindFgmList();
                        }
                        mCurrentMap = 0;
                    }
                }
            }
        }
        for (b = 0; b < 5; b++) {
            if (mCameras[b].mEnabled != 0) {
                mCameras[b].AdvanceLookAt();
            }
        }
        if (gModeMgr->mPauseTimer == 0 && (a & 2) != 0) {
            for (b = 0; b < 4; b++) {
                if (mMaps[b] != 0) {
                    if (f[b] != 0 || mMaps[b]->mUpdateMode != 2) {
                        mCurrentMap = mMaps[b];
                        if (mCurrentMap->BindFgmList() != 0) {
                            mCurrentMap->Animate();
                            mCurrentMap->UnbindFgmList();
                        }
                        mCurrentMap = 0;
                    }
                }
            }
        }
        for (b = 0; b < 4; b++) {
            if (mMaps[b] != 0) {
                mCurrentMap = mMaps[b];
                if (mCurrentMap->BindFgmList() != 0) {
                    mCurrentMap->UpdateFgmVolume();
                    mCurrentMap->UnbindFgmList();
                }
                mCurrentMap = 0;
            }
        }
    }
    UpdateCharacters(&mCharacterMgr, mCameras, 5);
}

void MapMgr::UpdateAndAnimateMaps() {
    UpdateMaps(3);
}

void MapMgr::AnimateMapsOnly() {
    UpdateMaps(2);
}

void MapMgr::UpdateMapCamerasAndVolume() {
    UpdateMaps(0);
}

static inline Map *FindLoadedMapAtPosition(MapMgr *mapMgr, Vec3 *position) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return 0;
}

void MapMgr::DrawViewMap() {
    mViewMap = 0;
    if (mMainCamera != 0) {
        Vec3 v = GetCameraLookAt(mMainCamera);
        mViewMap = FindLoadedMapAtPosition(this, &v);
        if (mViewMap != 0) {
            if (mViewMap->BindFgmList() != 0) {
                Vec3 w = GetCameraLookAtInMap(mMainCamera, mViewMap);
                mViewMap->SetLookAt(w);
                mViewMap->DrawAll(mMainCamera);
                mViewMap->UnbindFgmList();
            }
        }
    }
    if (mViewMap != 0) {
        ModeMgr *g = gModeMgr;
        SetMapVolumeLimit(g, mViewMap->GetFgmVolume());
    } else {
        SetMapVolumeLimit(gModeMgr, 0x7f);
    }
}

MapCamera *MapMgr::AllocCamera(s32 a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (mCameras[i].mEnabled == 0) {
            MapCamera *p = &mCameras[i];
            p->FollowParty(a, 0);
            mCameras[i].mEnabled = 1;
            return p;
        }
    }
    return 0;
}

void MapMgr::FreeCamera(MapCamera *a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (&mCameras[i] == a) {
            mCameras[i].mEnabled = 0;
            break;
        }
    }
    if (mMainCamera == a) {
        mMainCamera = 0;
    }
}

Vec3 MapMgr::FindFreeMapOrigin(Vec3 *a) {
    s32 b = 0;
    s32 c = 0;
    Vec3 r;
    s32 v1 = a->x >> 1;
    s32 v2 = a->z >> 1;
    for (s32 y = 0; y < 0x200000; y += 0x20000) {
        s32 x;
        for (x = b; x < 0x200000; x += 0x20000) {
            s32 u = x + v1;
            s32 i;
            for (i = c; i < 4; i++) {
                if (mMaps[i] != 0) {
                    Vec3 p = mMaps[i]->mOrigin;
                    Vec3 q = mMaps[i]->mSize;
                    s32 v4;
                    s32 v3;
                    s32 v5 = (a->x + q.x) >> 1;
                    v3 = u - (p.x + (q.x >> 1));
                    v4 = y + v2 - (p.z + (q.z >> 1));
                    s32 v6 = (*(const s32 *) &a->z + q.z) >> 1;
                    if (v3 < 0) {
                        v3 = -v3;
                    }
                    if (v3 < v5) {
                        if (v4 < 0) {
                            v4 = -v4;
                        }
                        if (v4 < v6) {
                            break;
                        }
                    }
                }
            }
            if (i == 4) {
                r.x = x;
                r.y = 0;
                r.z = y;
                return r;
            }
        }
    }
    r.z = 0;
    r.y = 0;
    r.x = 0;
    return r;
}

void SpawnMapPartyCharacter(void *mapMgr, s32 playerIndex, s32 index, Map *map) {
    SpawnPartyCharacter(&gGameData->mParties[playerIndex], index, map);
}

void SpawnMapPartyCharacters(void *mapMgr, s32 playerIndex, Map *map, s32 leaderOnly) {
    u32 i;
    if (leaderOnly != 0) {
        SpawnMapPartyCharacter(mapMgr, playerIndex, 0, map);
    } else {
        s32 partyOffset = playerIndex * 0x1340;
        for (i = 0; i < ((Party *) ((u8 *) gGameData->mParties + partyOffset))->mMemberCount; i++) {
            SpawnMapPartyCharacter(mapMgr, playerIndex, i, map);
        }
    }
}

void ReleaseMapPartyCharacter(void *mapMgr, s32 playerIndex, u32 index) {
    ReleasePartyCharacter(&gGameData->mParties[playerIndex], index);
}

void ReleaseMapPartyCharacters(void *mapMgr, s32 playerIndex) {
    u32 i;
    s32 partyOffset = playerIndex * 0x1340;
    for (i = 0; i < ((Party *) ((u8 *) gGameData->mParties + partyOffset))->mMemberCount; i++) {
        ReleaseMapPartyCharacter(mapMgr, playerIndex, i);
    }
}

static inline Map *func_02047acc_inline(MapMgr *mapMgr, s32 mapId) {
    int i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map && mapId == map->mMapId) {
            return map;
        }
    }
    return NULL;
}

Vec3 GetMapMgrPointPosition(MapMgr *mapMgr, u32 pointId) {
    Vec3 position;
    SetVec(&position, 0, 0, 0);
    MissionDataView *loadedData = gMissionData->mLoadedData;
    MissionPoint *points = loadedData ? loadedData->mPointList : 0;
    if (points) {
        Map *map;
        map = func_02047acc_inline(gMapMgr, points[pointId].mMapId);
        if (map) {
            Vec3 originCopy;
            Vec3 origin = map->mOrigin;
            originCopy.x = origin.x;
            originCopy.y = origin.y;
            originCopy.z = origin.z;
            CopyVec(&position, &originCopy);
            position.x += points[pointId].mX << 9;
            position.z += points[pointId].mZ << 9;
        }
    }
    return position;
}

MapCreateParams MakeCaptureMapParams(s16 playerIndex, Map *map, Vec3 *pos) {
    MapCreateParams params;
    params.mMapId = 2;
    if (pos != 0) {
        params.mMapId = GetMapTerrainCaptureMapId(map, GetMapTerrainAt(pos));
    }
    s32 isIcon19Allowed = 1;
    s32 addsTargets = 0;
    params.mUpdateMode = 1;
    params.mReusesLoadedMap = 0;
    params.mIsFreeMode = 0;
    u8 isCompe = map->mIsCompe;
    params.mIsCompe = isCompe;
    params.mUsesSmallEffectStore = 1;
    params.mTime = 0;
    params.mTimeCountsUp = 0;
    params.mTimePenaltyEnabled = 0;
    params.mScoringEnabled = 0;
    params.mNeedsAllAtOnce = 0;
    params.mStartsDarkTinted = map->mDarkTintActive;
    params.mStartsGrayTinted = map->mGrayTintOn;
    if (isCompe != 0) {
        isIcon19Allowed = 0;
    }
    if (isIcon19Allowed != 0) {
        s32 usesRide4;
        if (map->mParams != 0) {
            usesRide4 = map->mParams->mUseRide4 != 0;
        } else {
            usesRide4 = 0;
        }
        if (usesRide4 == 0) {
            addsTargets = 1;
        }
    }
    params.mAddsTargetsToLineup = addsTargets;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mPlayerIndex = playerIndex;
    params.mIcon18Allowed = 1;
    params.mIcon19Allowed = isIcon19Allowed;
    params.mExperienceEnabled = 1;
    params.mEndCheckDisabled = 0;
    params.mClearMessageId = 0;
    params.mIsReleaseMap = 0;
    params.mCountsLoopStat = 1;
    return params;
}

void ForceMapSpawns(MapMgr *mapMgr) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map != 0 && map->mSpawnMgr != 0) {
            UpdateSpawnSlots(map->mSpawnMgr, map, 1);
        }
    }
}

BOOL AreMapsInSameGroup(MapMgr *mapMgr, s32 firstMapId, s32 secondMapId) {
    if ((u32) (gMissionState->mMissionId - 0x101f) <= 7) {
        return TRUE;
    }
    return mapMgr->mMapParams[firstMapId].mMapGroup == mapMgr->mMapParams[secondMapId].mMapGroup;
}

void SaveMapRandomValue(MapMgr *mapMgr, SaveData *saveData) {
    saveData->mMapRandomValue = mapMgr->mRandom.mValue;
}

Map *LoadFieldMap(MapMgr *mapMgr, Unk0201c46cA *params, SaveData *reloadState) {
    s32 i;
    if (params->mReusesLoadedMap != 0) {
        for (i = 0; i < 4; i++) {
            Map *map = mapMgr->mMaps[i];
            if (map != 0) {
                enum Unk02047814A { Unk02047814A_0 };
                Unk02047814A mapId = (Unk02047814A) map->mMapId;
                if (params->mMapId == mapId) {
                    map->mRefCount++;
                    return mapMgr->mMaps[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == 0) {
            mapMgr->mMaps[i] = new Map(params, reloadState, 0x1c, 10, 0x7000);
            return mapMgr->mMaps[i];
        }
    }
    return 0;
}

Map *LoadCaptureMap(MapMgr *mapMgr, MapCreateParams *params) {
    s32 i;
    if (params->mReusesLoadedMap != 0) {
        for (i = 0; i < 4; i++) {
            Map *map = mapMgr->mMaps[i];
            if (map != 0) {
                enum Unk0204774cA { Unk0204774cA_0 };
                Unk0204774cA mapId = (Unk0204774cA) map->mMapId;
                if (params->mMapId == mapId) {
                    map->mRefCount++;
                    return mapMgr->mMaps[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == 0) {
            mapMgr->mMaps[i] = new MapSnatch(params);
            return mapMgr->mMaps[i];
        }
    }
    return 0;
}

void ReleaseLoadedMap(MapMgr *mapMgr, Map *map) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == map) {
            Map *slotMap = mapMgr->mMaps[i];
            slotMap->mRefCount--;
            if (slotMap->mRefCount == 0) {
                mapMgr->mMaps[i] = 0;
                delete map;
            }
            break;
        }
    }
}

s32 GetMapSoundSeqId(MapMgr *mapMgr, s32 missionId, Map *map) {
    if (map != 0 && map->mIsCompe != 0) {
        return 0xe100d;
    }
    return mapMgr->mMapParams[missionId].mSoundSeqId;
}

void Map::SetLookAtInMap(Vec3 *a) {
    mLookAtInMap = *a;
    VEC_Add(&mLookAtInMap, &mOrigin, &mLookAt);
}

Vec3 *Map::GetLookAt() {
    return &mLookAt;
}

void Map::SetLookAt(const Vec3 &a) {
    mLookAt = a;
    VEC_Subtract(&mLookAt, &mOrigin, &mLookAtInMap);
}

BOOL Map::TryMapFollowWithCamera(MapCamera *a, s32 b) {
    if (mSpecial == 0) {
        return FALSE;
    }
    return mSpecial->TryFollowWithCamera(a, b);
}

BOOL MapSnatch::IsMapIcon12Locked() {
    return mIcon12Unlocked == 0;
}

BOOL MapSnatch::IsMapIcon18Locked() {
    return mIcon18Unlocked == 0;
}

BOOL MapSnatch::IsMapIcon19Locked() {
    return mIcon19Unlocked == 0;
}

void MapSnatch::RemoveMapLineCharacters() {
    RemoveAllLineCharacters(mCaptureLine);
}

void MapSnatch::SetLineTypeTimerEnabled(u8 enabled) {
    mCaptureLine->mTypeTimerEnabled = enabled;
}

Character *MapSnatch::GetTarget(s32 a) {
    if (IsCharacterHandleValid(&mTargets[a])) {
        return mTargets[a].mCharacter.mCharacter;
    }
    return 0;
}

PokemonList *MapSnatch::GetLineupList() {
    return &mLineupList;
}

s64 MapSnatch::GetTotalLineLength() {
    return mCaptureLine->mTotalLength;
}

void MapSnatch::SetScoringEnabled(u8 enabled) {
    mScoringEnabled = enabled;
}

void MapSnatch::SetTimePenaltyEnabled(u8 enabled) {
    mTimePenaltyEnabled = enabled;
}

s32 MapSnatch::GetCaptureCount() {
    return mCaptureCount;
}

void MapSnatch::SetMapIcon18Allowed(s32 allowed) {
    mIcon18Forbidden = allowed == 0;
}

void MapSnatch::RequestLineupToggle() {
    mLineupToggleRequested = 1;
}

void MapSnatch::SetCaptureLineEnabled(s32 a) {
    mCaptureLineEnabled = a;
}

BOOL MapSnatch::IsTimeUp() {
    if (HasTimeLimit()) {
        if (GetTimeRemaining() == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void MapSnatch::SetTimeLimit(s32 frames) {
    mClock = frames;
    mTimeLimit = mClock;
}

u32 MapSnatch::GetTimeRemaining() {
    if (HasTimeLimit()) {
        if (mTimeCountsUp == 0) {
            return mClock;
        }
    }
    return 0x14996ff;
}

s32 MapSnatch::GetClockFrames() {
    return mClock;
}

s32 MapSnatch::GetTimeLimit() {
    if (HasTimeLimit()) {
        return mTimeLimit;
    }
    return 0;
}

void MapSnatch::SetTimeCountsUp(u8 countsUp) {
    mTimeCountsUp = countsUp;
}

void MapSnatch::SetTimerEnabled(s32 enabled) {
    mTimerEnabled = enabled;
}

BOOL MapSnatch::HasTimeLimit() {
    return mTimeLimit != -1;
}

Vec3 *MapSnatch::GetHomeLookAt() {
    return &mHomeLookAt;
}

s32 Map::RecordCapture(Pokemon *a) {
    return 0;
}
s32 Map::GetCaptureRecords(MapCaptureRecord **a) {
    return 0;
}
void Map::RemoveMapLineCharacters() {}
BOOL Map::IsCapturePlaying() {
    return FALSE;
}
BOOL Map::IsTimerRunning() {
    return FALSE;
}
void Map::SetLineTypeTimerEnabled(u8 a) {}
s32 Map::GetReleaseCount() {
    return 0;
}
BOOL Map::IsReleaseSelectionDone() {
    return TRUE;
}
void Map::StartReleaseSelection() {}
void Map::SetPickMessageHidden(s32 a) {}
Character *Map::GetTarget(s32 a) {
    return 0;
}
s64 Map::GetTotalLineLength() {
    return 0;
}
BOOL Map::IsTelopEndActive() {
    return FALSE;
}
void Map::RequestTelopEnd(s16 a) {}
BOOL Map::IsShakeEventActive() {
    return FALSE;
}
void Map::RequestShakeEvent() {}
s32 Map::GetCaptureCount() {
    return 0;
}
s32 Map::GetMaxCapturedAtOnce() {
    return 0;
}
BOOL Map::IsMapIcon12Locked() {
    return FALSE;
}
void Map::SetMapIcon12Locked(s32 a) {}
BOOL Map::IsMapIcon18Locked() {
    return FALSE;
}
void Map::SetMapIcon18Locked(s32 a) {}
BOOL Map::IsMapIcon19Locked() {
    return FALSE;
}
void Map::SetMapIcon19Locked(s32 a) {}
void Map::SetLineNeedsAllAtOnce(u8 a) {}
void Map::SetScoringEnabled(u8 a) {}
void Map::SetTimePenaltyEnabled(u8 a) {}
void Map::SetLineLengthLimit(s32 a) {}
void Map::SetMapIcon18Allowed(s32 a) {}
void Map::StartSlowMotion() {}
void Map::AddCaptureSpawns(MapCreateParams *a) {}
s32 Map::CountTargets() {
    return 0;
}
s32 Map::CountPendingScores() {
    return 0;
}
s32 Map::CountLineupPokemon() {
    return 0;
}
BOOL Map::IsCaptureFinished() {
    return FALSE;
}
void Map::StopCapture() {}
void Map::SetCaptureLineEnabled(s32 a) {}
void Map::StartCapture() {}
BOOL Map::IsTimeUp() {
    return FALSE;
}
void Map::SetTimeLimit(s32 a) {}
s32 Map::GetClockFrames() {
    return 0;
}
s32 Map::GetTimeLimit() {
    return 0;
}
void Map::SetTimeCountsUp(u8 a) {}
void Map::SetTimerEnabled(s32 a) {}
BOOL Map::HasTimeLimit() {
    return FALSE;
}
BOOL Map::AreAllPokemonCaptured() {
    return FALSE;
}
BOOL Map::IsOnlyKind3ActiveOnMap() {
    return FALSE;
}
void Map::RequestLineupToggle() {}
s32 Map::PickPokemon(Pokemon *a) {
    return 0;
}
void Map::DeleteAllTargets() {}
void Map::DeleteTargetsOfSpecies(s32 a) {}

Vec3 *Map::GetHomeLookAt() {
    return GetLookAt();
}

PokemonList *Map::GetLineupList() {
    return 0;
}
