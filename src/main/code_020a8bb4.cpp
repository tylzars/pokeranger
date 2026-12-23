#include "main/code_020a8bb4.h"
#include "main/code_020a6d18.h"
#include "main/code_02006e80.h"
#include "main/code_02001650.h"
#include "main/code_02047210.h"
#include "main/code_020148d4.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02007818.h"
#include "main/code_02048acc.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_0204307c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b132c.h"
#include "main/code_020a7f7c.h"
#include "code_020c7d94.h"
#include "file_archive_access_7.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_020a604c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

Unk020f4fbc *gTrialData;
static char data_020ef204[] = "demo/arrow.dat";

static inline u32 func_020a92d8_inline(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

static inline s32 func_020a92d8_inline2(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

inline DemoArrow::DemoArrow(char *a) : EffectBase(a) {
    Vec3 v;
    mUnk_2b8 = func_02066a98(this, "standObjDesc");
    SetBillboardDataAndRestart(this, mUnk_2b8);
    func_020b1468(&v, 0, 0, 0x800);
    SetBillboardPosition(this, &v);
    func_020669d8(this, 21);
}

Unk020f4fbc *func_020a92d8(Unk020f4fbc *a) {
    DataFile c;
    CompressibleFile f;
    u8 *r;
    s32 i;
    s32 j;
    s32 k;
    u8 *m;
    gTrialData = a;
    InitAndOpenFile(&f, "trial/trial_csv.dat");
    a->mUnk_08 = func_020b20e8(func_020a92d8_inline(&f, 1));
    ReadFileData(&f, a->mUnk_08, 0);
    DC_FlushRange(a->mUnk_08, GetFileDataSize(&f));
    k = GetFileDataSize(&f);
    m = (u8 *) a->mUnk_08;
    ClearDataFile(&c);
    LoadDataFileData(&c, m, k);
    a->mUnk_0c = (Unk020f4fbcB *) FindDataFileEntry(&c, "table");
    r = FindDataFileEntry(&c, "group");
    a->mUnk_00 = *(s32 *) FindDataFileEntry(&c, "trial_max");
    a->mUnk_04 = *(s32 *) FindDataFileEntry(&c, "trial_group_max");
    a->mUnk_10 = (Unk020f4fbcE *) func_020b20e8(a->mUnk_00 << 3);
    for (i = 0; i < a->mUnk_00; i++) {
        TrialCommand *q;
        a->mUnk_10[i].mUnk_00 = 0;
        a->mUnk_10[i].mUnk_02 = 0;
        a->mUnk_10[i].mUnk_04 = 0;
        a->mUnk_10[i].mUnk_06 = 0;
        q = a->mUnk_0c[i].mUnk_04;
        if (q != 0) {
            TrialCommand *p = q;
            while (p->mKind != 6) {
                if (p->mKind == 2) {
                    if (p->mVariant == 21) {
                        a->mUnk_10[i].mUnk_02 = p->mArg1;
                    } else if (p->mVariant == 9) {
                        a->mUnk_10[i].mUnk_04 = p->mArg1;
                    } else if (p->mVariant == 10) {
                        a->mUnk_10[i].mUnk_06 = p->mArg1;
                    }
                }
                p++;
            }
            a->mUnk_10[i].mUnk_00 = (p - q + 1) << 4;
        }
    }
    a->mUnk_14 = (TrialGroup *) func_020b20e8((a->mUnk_04 - 1000) << 3);
    for (j = 0; ((TrialGroupEntry *) r)->mGroupId != a->mUnk_04; j++) {
        u16 x = 0;
        u16 y = 0;
        a->mUnk_14[j].mEntries = (TrialGroupEntry *) r;
        do {
            x += ((TrialGroupEntry *) r)->mWeight;
            r += 12;
            y++;
        } while (((TrialGroupEntry *) r)->mGroupId == 0);
        a->mUnk_14[j].mTotalWeight = x;
        a->mUnk_14[j].mEntryCount = y;
    }
    if (func_020a92d8_inline2(&f)) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4fbc *func_020a92b4(Unk020f4fbc *a) {
    gTrialData = 0;
    func_020b20b0(a->mUnk_14);
    func_020b20b0(a->mUnk_10);
    func_020b20b0(a->mUnk_08);
    return a;
}

inline DemoArrow::~DemoArrow() {}

void func_020a9110(Trial *a) {
    Vec3 v;
    s32 i;
    a->mRandom.mUnk_04 = (s32) OS_GetTick() | 1;
    a->mRandom.mUnk_00 = a->mRandom.mUnk_04;
    a->mPlayerIndex = 0;
    a->mTrialId = 0;
    a->mMap = 0;
    a->mHasMap = 0;
    a->mKeepsBestResults = 0;
    a->mUnk_2f5 = 0;
    a->mUnk_2e0 = 0xffff0000;
    a->mUseDemoPen = 0;
    a->mUsedDemoPen = 0;
    a->mArrow.mUnk_84 |= 1;
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    a->mArrow.mUnk_70 = v.x;
    a->mArrow.mUnk_74 = v.y;
    a->mArrow.mUnk_78 = v.z;
    for (i = 0; i < 16; i++) {
        a->mConditions[i].mUsed = 0;
    }
    ClearRemovedRecords(a);
    a->mSpawnCount = 0;
    a->mUnk_36c = 0;
    a->mLastPickGroup = 0;
    a->mSpawnGroup = 0;
    a->mSpawnInterval = 0;
    a->mUnk_344 = 0;
    a->mIntervalCut = 0;
    a->mMinSpawnInterval = 0;
    a->mUnk_370 = 0;
    a->mPendingHp = 0;
    a->mHpTimer = 0;
    a->mHpEffectOn = 0;
    a->mExtraGroup = 0;
    a->mScore = 0;
    a->mStartHp = -1;
    a->mStartTime = -1;
    a->mPlayFrames = 0;
    a->mUnk_308 = 0;
    a->mUnk_2f6 = 0;
    a->mEnding = 0;
    a->mEndDone = 0;
    a->mMapActionRunning = 0;
    a->mStarted = 0;
    a->mSpawnLimit = 5;
    a->mQuitState = 0;
    a->mNextTrialId = 0;
}

enum Unk020a8f84A { Unk020a8f84A_0 };
enum Unk020a8f84C { Unk020a8f84C_0 };
enum Unk020a8f84D { Unk020a8f84D_0 };
enum Unk020a8f84E { Unk020a8f84E_0 };

Trial::Trial(Unk020fb90cC *b) : mRandom(7), mArrow(data_020ef204), mSound() {
    TrialCharacter *p = mCharacters;
    do {
        p->mRef.mUnk_00 = 0;
        p++;
    } while (p != &mCharacters[8]);
    func_020a9110(this);
    mTrialId = b->mUnk_04;
    mPlayerIndex = b->mUnk_00;
    mUnk_2e6 = b->mUnk_08;
    mUseEndEffect = b->mUnk_09;
    if (b->mUnk_0a != 0) {
        mScore = b->mUnk_0c.mUnk_0c;
        mStartTime = b->mUnk_0c.mUnk_00;
        mStartHp = b->mUnk_0c.mUnk_08;
        mPlayFrames = b->mUnk_0c.mUnk_04;
        mUnk_308 = b->mUnk_0c.mUnk_10;
    }
    Unk020a8f84A i0 = (Unk020a8f84A) b->mUnk_04;
    mCommands = gTrialData->mUnk_0c[(s32) i0].mUnk_04;
    Unk020a8f84C i1 = (Unk020a8f84C) b->mUnk_04;
    mKeepsBestResults = gTrialData->mUnk_0c[(s32) i1].mUnk_15 != 0 ? 1 : 0;
    Unk020a8f84D i2 = (Unk020a8f84D) b->mUnk_04;
    mKeepsStats = gTrialData->mUnk_0c[(s32) i2].mUnk_12 != 0 ? 1 : 0;
    mSavedMapSeed = data_020f44bc->mUnk_04.mUnk_04;
    Unk020a8f84E i3 = (Unk020a8f84E) b->mUnk_04;
    if (gTrialData->mUnk_0c[(s32) i3].mUnk_11 != 0) {
        MapMgr *g = data_020f44bc;
        Unk020b2bfc *t = &g->mUnk_04;
        t->mUnk_04 = 15;
        t->mUnk_00 = t->mUnk_04;
    }
    ResetTrial(this);
}

Trial::~Trial() {
    MapMgr *g = data_020f44bc;
    Unk020b2bfc *t;
    Unk02048accH *a;
    t = &g->mUnk_04;
    a = (Unk02048accH *) t;
    t->mUnk_04 = mSavedMapSeed;
    a->mUnk_00 = t->mUnk_04;
    if (mMap != 0) {
        func_020476d4(data_020f44bc, (Unk02003260C *) mMap);
    }
    ResetTrial(this);
    data_020f18c8->vfunc_92(0, 0);
    if (mUseDemoPen != 0) {
        func_0200188c(data_020f1878, 0);
    }
}

void func_020a8e64(Trial *a) {
    s32 i;
    for (i = 0; i < a->mCharacterCount; i++) {
        Unk02003260A *p = IsCharacterHandleValid(&a->mCharacters[i]) != 0 ? a->mCharacters[i].mRef.mUnk_00 : 0;
        if (p != 0 && a->mCharacters[i].mPinned != 0) {
            Vec3 v = *p->vfunc_130();
            v.x = a->mCharacters[i].mPinX;
            v.z = a->mCharacters[i].mPinZ;
            p->vfunc_128(&v);
        }
    }
}

void func_020a8df0(Trial *a, UnkStruct_0204774c *b, s32 c) {
    TrialCharacter *g = &a->mCharacters[c - 1];
    Unk02003260A *p = IsCharacterHandleValid(g) != 0 ? g->mRef.mUnk_00 : 0;
    if (p != 0) {
        func_02002e00(data_020f1884, p);
        a->mCharacters[c - 1].mPinned = 1;
        a->mCharacters[c - 1].mPinX = p->vfunc_130()->x;
        a->mCharacters[c - 1].mPinZ = p->vfunc_130()->z;
    }
}

void func_020a8d60(Trial *a, UnkStruct_0204774c *b, s32 c, s32 d, s32 e, s32 f) {
    TrialCharacter *g = &a->mCharacters[c - 1];
    Unk02003260A *p = IsCharacterHandleValid(g) != 0 ? g->mRef.mUnk_00 : 0;
    if (p != 0) {
        Vec3 v;
        Vec3 t = b->mUnk_19ec;
        v.x = t.x;
        v.y = t.y;
        v.z = t.z;
        v.x += (d + 128) << 9;
        v.z += (96 - e) << 9;
        func_02002e6c(data_020f1884, p);
        p->vfunc_e4(&v, f);
        a->mCharacters[c - 1].mPinned = 0;
    }
}

void func_020a8d10(Trial *a, UnkStruct_0204774c *b, s32 c) {
    TrialCharacter *g = &a->mCharacters[c - 1];
    Unk02003260A *p = IsCharacterHandleValid(g) != 0 ? g->mRef.mUnk_00 : 0;
    if (p != 0) {
        func_02002e6c(data_020f1884, p);
        p->vfunc_ec();
        a->mCharacters[c - 1].mPinned = 0;
    }
}

void func_020a8cb4(Trial *a, UnkStruct_0204774c *b, s32 c, s32 d) {
    TrialCharacter *g = &a->mCharacters[c - 1];
    Unk02003260A *p = IsCharacterHandleValid(g) != 0 ? g->mRef.mUnk_00 : 0;
    if (p != 0) {
        func_02002e6c(data_020f1884, p);
        ((UnkStruct_020346f0 *) p)->SetState110WithValue(d);
        a->mCharacters[c - 1].mLeaving = 1;
        a->mCharacters[c - 1].mPinned = 0;
    }
}

s32 func_020a8c6c(Trial *a, UnkStruct_0204774c *b) {
    s32 i;
    for (i = 0; i < a->mCharacterCount; i++) {
        if (IsCharacterHandleValid(&a->mCharacters[i]) != 0 && a->mCharacters[i].mLeaving != 0) {
            return 0;
        }
    }
    return 1;
}

void func_020a8bf0(Trial *a) {
    s32 i;
    for (i = 0; i < a->mCharacterCount; i++) {
        TrialCharacter *g = &a->mCharacters[i];
        Unk02003260A *p = IsCharacterHandleValid(g) != 0 ? a->mCharacters[i].mRef.mUnk_00 : 0;
        if (p != 0 && a->mCharacters[i].mLeaving != 0 && ((UnkStruct_020346f0 *) p)->IsNotInState110() != 0) {
            a->mCharacters[i].mLeaving = 0;
            if (p != 0) {
                p->vfunc_04();
            }
            SetCharacterHandle(&g->mRef, 0);
        }
    }
}

u32 func_020a8bb4(Trial *a, s32 b) {
    if (b == 236) {
        return func_020194f4(gGameData->mPlayerRecords + gGameData->mUnk_56e6[a->mPlayerIndex]);
    }
    return b;
}
