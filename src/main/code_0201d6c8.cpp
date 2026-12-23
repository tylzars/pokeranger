#include "main/code_0201dba4.h"
#include "ov000/code_020fa3a0.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov005/code_020fa3a0_ov005.h"
#include "ov007/code_020fa3a0_ov007.h"
#include "ov012/code_020fa3a0_ov012.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "ov001/code_020fa3a0_ov001.h"
#include "ov008/code_020fa3a0_ov008.h"
#include "ov011/code_020fa3a0_ov011.h"
#include "ov006/code_020fa3a0_ov006.h"
#include "ov009/code_020fa3a0_ov009.h"
#include "ov010/code_020fa3a0_ov010.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_0201f150.h"
#include "main/code_020b6508.h"
#include "main/code_020621d8.h"
#include "registers.h"
#include "main/code_02096248.h"
#include "main/code_0201f8d4.h"
#include "code_020c22f0.h"
#include "main/code_0201f034.h"
#include "cpu_copy_fill.h"
#include "main/code_020af688.h"
#include "main/code_020a8bb4.h"
#include "main/code_0202aab8.h"
#include "code_020cc1b8.h"
#include "code_020c1f28.h"
#include "code_020bc990.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_0201b854.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201d38c.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201a654.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0206fd84.h"
#include "main/code_020a6d18.h"
#include "main/code_020b0820.h"
#include "main/code_02001184.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201d4e4.h"
#include "main/code_02065d68.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020a5c54.h"
#include "main/code_020b7ce0.h"
#include "main/code_020b494c.h"
#include "main/code_020346f0.h"
#include "main/code_020296f4.h"

#pragma thumb off

extern "C" void _ZN7ModeMgrD0Ev(ModeMgr *a);

void func_0201f8c8(ModeMgr *a) {
    a->ModeMgr::~ModeMgr();
}

void func_0201f8ac(ModeMgr *a) {
    _ZN7ModeMgrD0Ev(a);
}

template <class F, class M> Mode *Factory<F, M>::func_v0() {
    return new M();
}

#pragma thumb on

FactoryModeTitle *data_020f18fc;
FactoryModeNameselect *data_020f18f4;
FactoryModeWarning *data_020f18e8;
FactoryModeField *data_020f18f8;
FactoryModeCopyright *data_020f18e4;
FactoryModeLetter *data_020f18ec;
FactoryModeCheckSystem *data_020f18d4;
FactoryModeDictionary *data_020f18cc;
FactoryModeStaffroll *data_020f18dc;
FactoryModeDistselect *data_020f18f0;
FactoryModeSaveComplete *data_020f18d8;
FactoryModeTravel *data_020f18e0;
FactoryModeCommu *data_020f18d0;
UnkStruct_020f18c8 *data_020f18c8;

UnkStruct_0201f3d0 *func_0201f4d4(UnkStruct_0201f3d0 *a) {
    Unk0201f3d0B *p = a->mPokemon.mUnk_00;
    Unk0201f3d0B *q = &a->mPokemon.mUnk_00[8];
    do {
        p->mUnk_0c.mCharacter = 0;
        p++;
    } while (p != &a->mPokemon.mUnk_00[8]);
    return a;
}

enum Unk0201f3d0C { Unk0201f3d0C_0 };
enum Unk0201f3d0D { Unk0201f3d0D_0 };

UnkStruct_0201f3d0::UnkStruct_0201f3d0(const UnkStruct_0201f3d0 &a) {
    s32 i;
    Unk0201f3d0B *p = mPokemon.mUnk_00;
    do {
        p->mUnk_0c.mCharacter = 0;
        p++;
    } while (p != &mPokemon.mUnk_00[8]);
    mPartyIndex = a.mPartyIndex;
    mUnk_02 = a.mUnk_02;
    mUnk_04 = a.mUnk_04;
    mPokemonCount = a.mPokemonCount;
    mUnk_08.x = a.mUnk_08.x;
    mUnk_08.y = a.mUnk_08.y;
    mUnk_08.z = a.mUnk_08.z;
    mUnk_14 = a.mUnk_14;
    mUnk_18 = a.mUnk_18;
    mUnk_1c = a.mUnk_1c;
    mUnk_20 = a.mUnk_20;
    mUnk_24 = a.mUnk_24;
    mUnk_26 = a.mUnk_26;
    mUnk_27 = a.mUnk_27;
    mUnk_28 = a.mUnk_28;
    mUnk_29 = a.mUnk_29;
    mUnk_2a = a.mUnk_2a;
    mUnk_2b = a.mUnk_2b;
    mUnk_2c = a.mUnk_2c;
    mUnk_2d = a.mUnk_2d;
    mUnk_2e = a.mUnk_2e;
    mUnk_2f = a.mUnk_2f;
    for (i = 0; i < 8; i++) {
        mPokemon.mUnk_00[i].mUnk_00 = a.mPokemon.mUnk_00[i].mUnk_00;
        mPokemon.mUnk_00[i].mUnk_04 = a.mPokemon.mUnk_00[i].mUnk_04;
        mPokemon.mUnk_00[i].mUnk_08 = a.mPokemon.mUnk_00[i].mUnk_08;
        mPokemon.mUnk_00[i].mUnk_09 = a.mPokemon.mUnk_00[i].mUnk_09;
        Unk0201f3d0C t = (Unk0201f3d0C) a.mPokemon.mUnk_00[i].mUnk_0c.mCharacter;
        Unk0201f3d0D u = (Unk0201f3d0D) a.mPokemon.mUnk_00[i].mUnk_0c.mSerial;
        mPokemon.mUnk_00[i].mUnk_0c.mCharacter = (Unk02003260A *) t;
        mPokemon.mUnk_00[i].mUnk_0c.mSerial = u;
    }
}

inline ModeBase::ModeBase() {
    mUnk_04 = -0x10000;
}

Mode::Mode() {}

Mode::~Mode() {}

inline FactoryModeTitle::FactoryModeTitle() : Factory<FactoryModeTitle, ModeTitle>(&data_020f18fc) {}

inline FactoryModeField::FactoryModeField() : Factory<FactoryModeField, ModeField>(&data_020f18f8) {}

inline FactoryModeNameselect::FactoryModeNameselect()
    : Factory<FactoryModeNameselect, ModeNameselect>(&data_020f18f4) {}

inline FactoryModeDistselect::FactoryModeDistselect()
    : Factory<FactoryModeDistselect, ModeDistselect>(&data_020f18f0) {}

inline FactoryModeLetter::FactoryModeLetter() : Factory<FactoryModeLetter, ModeLetter>(&data_020f18ec) {}

inline FactoryModeWarning::FactoryModeWarning() : Factory<FactoryModeWarning, ModeWarning>(&data_020f18e8) {}

inline FactoryModeCopyright::FactoryModeCopyright() : Factory<FactoryModeCopyright, ModeCopyright>(&data_020f18e4) {}

inline FactoryModeTravel::FactoryModeTravel() : Factory<FactoryModeTravel, ModeTravel>(&data_020f18e0) {}

inline FactoryModeStaffroll::FactoryModeStaffroll() : Factory<FactoryModeStaffroll, ModeStaffroll>(&data_020f18dc) {}

inline FactoryModeSaveComplete::FactoryModeSaveComplete()
    : Factory<FactoryModeSaveComplete, ModeSaveComplete>(&data_020f18d8) {}

inline FactoryModeCheckSystem::FactoryModeCheckSystem()
    : Factory<FactoryModeCheckSystem, ModeCheckSystem>(&data_020f18d4) {}

inline FactoryModeCommu::FactoryModeCommu() : Factory<FactoryModeCommu, ModeCommu>(&data_020f18d0) {}

inline FactoryModeDictionary::FactoryModeDictionary()
    : Factory<FactoryModeDictionary, ModeDictionary>(&data_020f18cc) {}

void func_0201f15c(UnkStruct_020f18c8 *a) {
    new FactoryModeTitle;
    new FactoryModeField;
    new FactoryModeNameselect;
    new FactoryModeDistselect;
    new FactoryModeLetter;
    new FactoryModeWarning;
    new FactoryModeCopyright;
    new FactoryModeTravel;
    new FactoryModeStaffroll;
    new FactoryModeSaveComplete;
    new FactoryModeCheckSystem;
    new FactoryModeCommu;
    new FactoryModeDictionary;
    func_0201f150(a, data_020f18d4);
}

void func_0201f158(UnkStruct_020f18c8 *a, FactoryBase *b) {
    a->mUnk_6c = b;
}

void func_0201f150(UnkStruct_020f18c8 *a, FactoryBase *b) {
    func_0201f158(a, b);
}

ModeBank::ModeBank() {
    mUnk_00 = 0;
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = 0;
}

void func_0201f114(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 1, b);
    a.mUnk_00 = b;
}

void func_0201f0f4(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 2, b);
    a.mUnk_04 = b;
}

void func_0201f0d4(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 3, b);
    a.mUnk_08 = b;
}

void func_0201f0b4(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 5, b);
    a.mUnk_10 = b;
}

void func_0201f094(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 6, b);
    a.mUnk_14 = b;
}

void func_0201f074(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 8, b);
    a.mUnk_1c = b;
}

void func_0201f054(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 9, b);
    a.mUnk_20 = b;
}

void func_0201f034(ModeBank &a, s32 b) {
    QueueCallOneArg(gCallQueue, 10, b);
    a.mUnk_24 = b;
}

#pragma thumb off

void func_0201f008(void *a, u32 b) {
    vu32 m = 0;
    MIi_CpuClearFast(m, a, b);
}

void func_0201efe8(void *a, u32 b, u32 c) {
    vu32 m = b;
    MIi_CpuClearFast(m, a, c);
}

#pragma thumb on

enum Unk0201ef40A { Unk0201ef40A_0 };
enum Unk0201ef40B { Unk0201ef40B_0 };
enum Unk0201ef40C { Unk0201ef40C_0 };
enum Unk0201ef40D { Unk0201ef40D_0 };
void func_0201ef40(ModeBank &a) {
    QueueCallOneArg(gCallQueue, 13, 0x1ff);
    Unk0201ef40A f = (Unk0201ef40A) (s32) func_0201f008;
    QueueCallThreeArgs(gCallQueue, 149, (s32) f, 0x6800000, 0xa4000);
    QueueCall(gCallQueue, 38);
    Unk0201ef40D k = (Unk0201ef40D) 0x400;
    Unk0201ef40C c = (Unk0201ef40C) 0xc0;
    Unk0201ef40B g = (Unk0201ef40B) (s32) func_0201efe8;
    QueueCallFourArgs(gCallQueue, 150, (s32) g, 0x7000000, (s32) c, (s32) k);
    QueueCallThreeArgs(gCallQueue, 149, (s32) f, 0x5000000, (s32) k);
    QueueCallFourArgs(gCallQueue, 150, (s32) g, 0x7000400, (s32) c, (s32) k);
    QueueCallThreeArgs(gCallQueue, 149, (s32) f, 0x5000400, (s32) k);
}

void func_0201eec4(ModeBank *a) {
    QueueCall(gCallQueue, 26);
    QueueCall(gCallQueue, 27);
    QueueCall(gCallQueue, 28);
    QueueCall(gCallQueue, 29);
    QueueCall(gCallQueue, 30);
    QueueCall(gCallQueue, 31);
    QueueCall(gCallQueue, 32);
    QueueCall(gCallQueue, 33);
    QueueCall(gCallQueue, 34);
    QueueCall(gCallQueue, 35);
    QueueCall(gCallQueue, 36);
}

inline ModeSoundLoad::~ModeSoundLoad() {}

ModeMgr::ModeMgr() : mUnk_00064(NULL), mUnk_00068(0), mUnk_0006c(0) {
    InitWazaSound(&mUnk_0c850);
    gPlayStats = &mUnk_0c9a4;
    LoadPokemonDataTable(&mUnk_0ce9c);
    LoadYakumonoCsv(&mUnk_0ceac);
    InitItemTable(&mUnk_0cec0);
    LoadTrialData(&mUnk_0ced4);
    InitLineScroll(&mUnk_0ceec);
    InitMicrophoneHistory(&mUnk_0cf14);
    mUnk_0cf64.Init();
    InitMissionData(&mUnk_143e0);
    mUnk_14604 = 1;
    mUnk_14605 = 1;
    mUnk_14606 = 0;
    mUnk_14607 = 0;
    mUnk_14608 = 0;
    data_020f18c8 = (UnkStruct_020f18c8 *) this;
    QueueCall(gCallQueue, 42);
    QueueCall(gCallQueue, 46);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, 16);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, 16);
    StartMainScreenFadeToWhite(this, 0);
    StartSubScreenFadeToWhite(this, 0);
}

ModeMgr::~ModeMgr() {
    if (mUnk_00064 != NULL) {
        delete mUnk_00064;
    }
    data_020f18c8 = NULL;
    ReleaseMissionData(&mUnk_143e0);
    mUnk_0cf64.Release();
    ReleaseMicrophoneHistory(&mUnk_0cf14);
    gLineScrollMgr = NULL;
    ReleaseTrialData(&mUnk_0ced4);
    ReleaseItemTable(&mUnk_0cec0);
    ReleaseYakumonoCsv(&mUnk_0ceac);
    ReleasePokemonDataTable(&mUnk_0ce9c);
    gPlayStats = NULL;
    ReleaseWazaSound(&mUnk_0c850);
}

void ModeMgr::func_0201e8d0() {
    FactoryBase *r = mUnk_0006c;
    if (r != NULL) {
        mUnk_0006c = NULL;
        if (mUnk_00064 != NULL) {
            ModeBank t = *mUnk_00064;
            delete mUnk_00064;
            func_0201eec4(&t);
            if (mUnk_0006c != NULL) {
                r = mUnk_0006c;
                mUnk_0006c = NULL;
            }
        }
        if (mUnk_00068 != NULL) {
            DC_FlushAll();
            IC_InvalidateAll();
            FS_UnloadOverlay(0, mUnk_00068->func_v1());
        }
        FS_LoadOverlay(0, r->func_v1());
        DC_FlushAll();
        IC_InvalidateAll();
        mUnk_00068 = r;
        mUnk_00064 = r->func_v0();
    }
    if (mUnk_00064 != NULL) {
        FactoryBase *t = mUnk_00064->func_v118();
        if (mUnk_0006c == NULL) {
            mUnk_0006c = t;
        }
    }
    if (mUnk_14606 != 0) {
        mUnk_14606--;
    }
    if (mUnk_14607 != 0) {
        mUnk_14607--;
        if (mUnk_14607 == 0) {
            mUnk_14606 = mUnk_14608;
            mUnk_14608 = 0;
        }
    }
    UpdateAllObjs(&mUnk_01360.mUnk_0000);
    UpdateAllObjs(&mUnk_01360.mUnk_5a78);
    AnimateAllObjs(&mUnk_01360.mUnk_0000);
    AnimateAllObjs(&mUnk_01360.mUnk_5a78);
    DrawAllObjs(&mUnk_01360.mUnk_0000);
    DrawAllObjs(&mUnk_01360.mUnk_5a78);
    func_0201ffac(this);
    UpdateMicrophoneHistory(&mUnk_0cf14);
    UpdateLineScrolls(&mUnk_0ceec);
}

s32 ModeMgr::func_v0(s32 a, u8 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v0((&gGameData->mPlayerInputIndices)[a], b);
        return b;
    }
    return 0;
}

s32 ModeMgr::func_0201e868(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        s32 t = (&gGameData->mPlayerInputIndices)[a];
        if (b != 0) {
            mUnk_00064->func_v1(t, 7);
        } else {
            mUnk_00064->func_v1(t, 3);
        }
        return b;
    }
    return 0;
}

s32 ModeMgr::func_0201e834(s32 a) {
    s32 n = gGameData->mPlayerCount;
    s32 i = 0;
    for (; i < n; i++) {
        func_0201e868(i, a);
    }
    return a;
}

s32 ModeMgr::func_0201e7f8(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        s32 t = (&gGameData->mPlayerInputIndices)[a];
        if (b != 0) {
            mUnk_00064->func_v1(t, 7);
        } else {
            mUnk_00064->func_v1(t, 3);
        }
        return b;
    }
    return 0;
}

s32 ModeSoundLoad::func_0201e7cc(s32 b) {
    s32 i = 0;
    s32 n = mGroupCount;
    for (; i < n; i++) {
        if (mGroups[i].mUnk_00 != 3 && b == mGroups[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

s32 ModeSoundLoad::func_0201e7a4(s32 b, s32 c) {
    s32 i = 0;
    s32 n = mGroupCount;
    for (; i < n; i++) {
        if (b == mGroups[i].mUnk_00 && c == mGroups[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

s32 ModeSoundLoad::func_0201e784(s32 b) {
    s32 i = 0;
    s32 n = mGroupCount;
    for (; i < n; i++) {
        if (b == mGroups[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

void ModeSoundLoad::func_0201e754() {
    s32 i;
    StopAllSoundSeqs(gSound, 0);
    ReloadSoundArchive(gSound);
    mPendingHeapState = -1;
    mGroupCount = 0;
    for (i = 0; i < 4; i++) {
        mKindHeapStates[i] = -1;
    }
}

enum Unk0201e6fcA { Unk0201e6fcA_0 };

void ModeSoundLoad::func_0201e6fc(s32 b) {
    s32 v = mKindHeapStates[b];
    if (v != -1) {
        s32 i;
        s32 n;
        mPendingHeapState = v;
        LoadSoundHeapState(gSound, mPendingHeapState);
        for (i = 0, n = mGroupCount; i < n; i++) {
            if (b == mGroups[i].mUnk_00) {
                mGroupCount = i;
                break;
            }
        }
        Unk0201e6fcA m = (Unk0201e6fcA) -1;
        for (; b < 4; b++) {
            mKindHeapStates[b] = m;
        }
    }
}

void ModeSoundLoad::func_0201e6f0() {
    func_0201e6fc(1);
}

void ModeSoundLoad::func_0201e6e4() {
    func_0201e6fc(2);
}

void ModeSoundLoad::func_0201e65c(s32 b) {
    LoadedSoundGroup t[8];
    s32 i;
    s32 n = mGroupCount;
    for (i = 0; i < n; i++) {
        t[i] = mGroups[i];
    }
    func_0201e754();
    for (i = 0; i < n; i++) {
        if (b == t[i].mUnk_00) {
            return;
        }
        switch (t[i].mUnk_00) {
            case 0:
                func_0201e590(t[i].mUnk_04);
                break;
            case 1:
                func_0201e584(t[i].mUnk_04);
                break;
            case 2:
                func_0201e578(t[i].mUnk_04);
                break;
            case 3:
                func_0201e54c(t[i].mUnk_04);
                break;
        }
    }
}

s32 ModeSoundLoad::func_0201e5d0(s32 b, s32 c) {
    s32 v;
    s32 i;
    if (mGroupCount < 8) {
        if (func_0201e784(c) != 0) {
            return 1;
        }
        if (mKindHeapStates[b] == -1) {
            v = mPendingHeapState;
            if (v == -1) {
                v = SaveSoundHeapState(gSound);
            }
            for (i = 0; i <= b; i++) {
                if (mKindHeapStates[i] == -1) {
                    mKindHeapStates[i] = v;
                }
            }
        }
        LoadSoundGroup(gSound, c);
        mGroups[mGroupCount].mUnk_00 = b;
        mGroups[mGroupCount].mUnk_04 = c;
        mGroupCount++;
        mPendingHeapState = -1;
    } else {
        return 0;
    }
}

s32 ModeSoundLoad::func_0201e59c(s32 b, s32 c) {
    if (func_0201e7a4(b, c) == 0 && mKindHeapStates[b] != -1) {
        func_0201e6fc(b);
    }
    return func_0201e5d0(b, c);
}

void ModeSoundLoad::func_0201e590(s32 b) {
    func_0201e5d0(0, b);
}

void ModeSoundLoad::func_0201e584(s32 b) {
    func_0201e5d0(1, b);
}

void ModeSoundLoad::func_0201e578(s32 b) {
    func_0201e59c(2, b);
}

void ModeSoundLoad::func_0201e54c(s32 b) {
    if (func_0201e59c(3, b) == 0) {
        func_0201e65c(3);
        func_0201e59c(3, b);
    }
}

void ModeSoundLoad::func_0201e4d4(s32 b, s32 c, s32 d) {
    func_0201e54c(b);
    c &= 0xffff0fff;
    if (StartSoundSeq(gSound, c, d) == 0) {
        data_020f18c8->mUnk_08.func_0201e754();
        data_020f18c8->mUnk_08.func_0201e590(3);
        data_020f18c8->mUnk_08.func_0201e590(2);
        data_020f18c8->mUnk_08.func_0201e584(6);
        func_0201e54c(b);
        StartSoundSeq(gSound, c, d);
    }
}

s32 ModeSoundLoad::func_0201e4c4(s32 b) {
    return StopSoundSeq(gSound, b);
}

s32 ModeSoundLoad::func_0201e4b4() {
    return IsSoundSeqPlaying(gSound);
}

void ModeBase::func_v82(s32 a, s32 b) {
    mUnk_04 = a;
    data_020f18c8->mUnk_08.func_0201e4d4(a, b, 0);
}

void ModeBase::func_v83(s32 a, s32 b) {
    mUnk_04 = a;
    data_020f18c8->mUnk_08.func_0201e4d4(a, b, 0);
}

void ModeBase::func_v84(s32 a, s32 b) {
    mUnk_04 = a;
    data_020f18c8->mUnk_08.func_0201e4d4((u32) a >> 16, a & 0xffff, b);
}

void ModeBase::func_v85(s32 a) {
    mUnk_04 = -0x10000;
    data_020f18c8->mUnk_08.func_0201e4c4(a);
}

void ModeBase::func_v2(s32 a, s32 b) {
    volatile Unk0201e330 t;
    GameData *q;
    PlayerRecord *p;
    s32 i;
    gGameData->SetupNewGame();
    InitParty(gGameData->mParties, 0);
    p = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0];
    if (a > 0x1000) {
        p->mMissionRecords[a - 0x1000].mUnk_00 = 2;
        SetProgressVariable(p);
    }
    for (i = 0; i < gGameData->mPlayerCount; i++) {
        SetupStartMembers((*(GameData **) &gGameData)->mParties + i, 1);
    }
    func_02018864(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], a);
    if (a >= DELIVERY_MISSION_FIRST_ID && a <= DELIVERY_MISSION_LAST_ID) {
        gGameData->SetupForMission(a);
    }
    gMissionData->mUnk_002 = a;
    t.mUnk_08 = 0;
    t.mUnk_0d = 0;
    t.mUnk_0c = 0;
    q = gGameData;
    q->mNextMissionId = a;
    q->mNextMissionInfoIndex = b;
    q->mNextMapId = t.mUnk_08;
    q->mNextIsFreeMode = t.mUnk_0c;
    q->mUnk_7429 = t.mUnk_0d;
}

void func_0201e320(void *a, s32 b) {
    gGameData->SetupForMission(b);
}

s32 ModeBase::func_v1(s32 player, s32 limit) {
    return 1;
}

s32 ModeMgr::func_v114(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v114(player);
    }
    return 0;
}

s32 ModeMgr::func_v113(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v113(request, requestArg1, requestArg2, requestArg3);
    }
    return 0;
}

void ModeMgr::func_v110(s32 player) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v110(player);
    }
}

BOOL ModeMgr::func_v109(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v109(player);
    }
    return 0;
}

void ModeMgr::func_v108(s32 player, s32 amount, u8 showsEffect) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v108(player, amount, showsEffect);
    }
}

u8 ModeMgr::func_v107() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v107();
    }
    return 1;
}

void ModeMgr::func_v106(u8 value) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v106(value);
    }
}

void ModeMgr::func_v105(u8 requested) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v105(requested);
    }
}

void ModeMgr::func_v103(Unk02003260A *character) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v103(character);
    }
}

void ModeMgr::func_v102(u8 disabled) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v102(disabled);
    }
}

void ModeMgr::func_v101(u8 disabled) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v101(disabled);
    }
}

void ModeMgr::func_v100(s32 openMode) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v100(openMode);
    }
}

void ModeMgr::func_v99(s32 player) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v99(player);
    }
}

s32 ModeMgr::func_v97() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v97();
    }
    return 0;
}

s32 ModeMgr::func_v96(s32 saveKind, s32 saveArgument) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v96(saveKind, saveArgument);
    }
    return 0;
}

void ModeMgr::func_v95(s32 player, s32 frames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v95(player, frames);
    }
}

s32 ModeMgr::func_v91(s32 x, s32 y) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v91(x, y);
    }
    return 0;
}

s32 ModeMgr::func_v93() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v93();
    }
    return 0;
}

void ModeMgr::func_v92(s32 rowId, s32 variant) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v92(rowId, variant);
    }
}

s32 ModeMgr::func_v90(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v90(player);
    }
    return 0;
}

s32 ModeMgr::func_v89(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v89(player);
    }
    return 0;
}

s32 ModeMgr::func_v88(s32 player, u32 memberIndex) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v88(player, memberIndex);
    }
    return 0;
}

s32 ModeMgr::func_v87() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v87();
    }
    return -0x10000;
}

s32 ModeMgr::func_v86() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v86();
    }
    return -0x10000;
}

void ModeMgr::func_v85(s32 fadeFrames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v85(fadeFrames);
    }
}

void ModeMgr::func_v84(s32 seqId, s32 fadeFrames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v84(seqId, fadeFrames);
    }
}

void ModeMgr::func_v83(s32 seqId, s32 fadeFrames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v83(seqId, fadeFrames);
    }
}

void ModeMgr::func_v82(s32 seqId, s32 fadeFrames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v82(seqId, fadeFrames);
    }
}

void ModeMgr::func_v81(s32 player) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v81(player);
    }
}

void ModeMgr::func_v80(s32 player) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v80(player);
    }
}

s32 ModeMgr::func_v79(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v79(player);
    }
    return 0;
}

s32 ModeMgr::func_v78(s32 player, Pokemon *character) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v78(player, character);
    }
    return 0;
}

s32 ModeMgr::func_v77(s32 player, Pokemon *character, s32 entryKind) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v77(player, character, entryKind);
    }
    return 0;
}

s32 ModeMgr::func_v76(s32 player, Pokemon *character) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v76(player, character);
    }
    return 0;
}

void ModeMgr::func_v75(s32 player, s32 scriptId) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v75(player, scriptId);
    }
}

void ModeMgr::func_v74(s32 player, s32 scriptId) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v74(player, scriptId);
    }
}

s32 ModeMgr::func_v73(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v73(player);
    }
    return 0;
}

void ModeMgr::func_v72(s32 player, s32 scriptId, s32 delayFrames) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v72(player, scriptId, delayFrames);
    }
}

s32 ModeMgr::func_v71(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v71(player);
    }
    return 0;
}

void ModeMgr::func_v70(s32 player, s32 scriptId, s32 delayFrames, u8 cancelsOnMove) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v70(player, scriptId, delayFrames, cancelsOnMove);
    }
}

s32 ModeMgr::func_v69(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v69(player);
    }
    return 0;
}

void ModeMgr::func_v68(s32 player, s32 scriptId, u8 keepsScript) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v68(player, scriptId, keepsScript);
    }
}

void ModeMgr::func_v67(s32 player) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v67(player);
    }
}

u8 ModeMgr::func_v65(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v65(player);
    }
    return FALSE;
}

u8 ModeMgr::func_v64(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v64(player);
    }
    return FALSE;
}

s32 ModeMgr::func_v63(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v63(player);
    }
    return 0;
}

void ModeMgr::func_v62(s32 player, u8 effectCount) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v62(player, effectCount);
    }
}

void ModeMgr::func_v61(s32 player, s32 itemKind) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v61(player, itemKind);
    }
}

void ModeMgr::func_v60(s32 player, s32 requested) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v60(player, requested);
    }
}

s32 ModeMgr::func_v59(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v59(player);
    }
    return 1;
}

void ModeMgr::func_v58(s32 player, s32 telopCode) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v58(player, telopCode);
    }
}

u8 *ModeMgr::func_v57(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v57(player);
    }
    return 0;
}

u8 *ModeMgr::func_v56(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v56(player);
    }
    return 0;
}

s32 ModeMgr::func_v55(Unk020fb90cC *params) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v55(params);
    }
    return 0;
}

s32 *ModeMgr::func_v54(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v54(player);
    }
    return 0;
}

s32 ModeMgr::func_v53(UnkStruct_0201f3d0 *request) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v53(request);
    }
    return 0;
}

UnkStruct_0201f3d0 ModeMgr::func_v50(Vec3 *pos, Pokemon *character) {
    return mUnk_00064 != NULL ? mUnk_00064->func_v50(pos, character) : func_v50(pos, character);
}

s32 ModeMgr::func_v49(s32 frozen) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v49(frozen);
    }
    return 0;
}

s32 ModeMgr::func_v48(s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v48(enabled);
    }
    return 0;
}

s32 ModeMgr::func_v47(s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v47(enabled);
    }
    return 0;
}

s32 ModeMgr::func_v46(s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v46(enabled);
    }
    return 0;
}

s32 ModeMgr::func_v45(s32 player, s32 locked) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v45(player, locked);
    }
    return 0;
}

s32 ModeMgr::func_v44(s32 player, s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v44(player, enabled);
    }
    return 0;
}

s32 ModeMgr::func_v43(s32 player, s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v43(player, enabled);
    }
    return 0;
}

s32 ModeMgr::func_v42(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v42(player);
    }
    return 0;
}

s32 ModeMgr::func_v41(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v41(player);
    }
    return 0;
}

s32 ModeMgr::func_v40(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v40(player);
    }
    return 0;
}

s32 ModeMgr::OpenPlayerCaptureMenu(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->OpenPlayerCaptureMenu(player);
    }
    return 0;
}

s32 ModeMgr::func_v38(s32 player, Pokemon *character) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v38(player, character);
    }
    return 0;
}

s32 ModeMgr::func_v37(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v37(player);
    }
    return 0;
}

void ModeMgr::func_v36(s32 player, u8 blocked) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v36(player, blocked);
    }
}

s32 ModeMgr::func_v35(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v35(player);
    }
    return 0;
}

s32 ModeMgr::func_v34(s32 player, s32 open) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v34(player, open);
    }
    return 0;
}

s32 ModeMgr::func_v33(s32 player, s32 scriptId) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v33(player, scriptId);
    }
    return 0;
}

s32 ModeMgr::func_v32(s32 player, s32 messageId, Pokemon *firstCharacter, Pokemon *secondCharacter,
                      Pokemon *thirdCharacter) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v32(player, messageId, firstCharacter, secondCharacter, thirdCharacter);
    }
    return 0;
}

s32 ModeMgr::func_v31(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v31(player, firstCharacter, secondCharacter);
    }
    return 0;
}

void ModeMgr::func_v29(s32 player, s32 unused) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v29(player, unused);
    }
}

s32 ModeMgr::func_v28(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v28(player);
    }
    return 0;
}

s32 ModeMgr::func_v27(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v27(player);
    }
    return 0;
}

void ModeMgr::func_v26(s32 player, s32 score) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v26(player, score);
    }
}

s32 ModeMgr::func_v25(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v25(player);
    }
    return 0;
}

s32 ModeMgr::func_v24(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v24(player);
    }
    return 0;
}

s32 ModeMgr::func_v23(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v23(player);
    }
    return 0;
}

s32 ModeMgr::func_v22(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v22(player);
    }
    return 0;
}

s32 ModeMgr::func_v21(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v21(player);
    }
    return 0;
}

s32 ModeMgr::func_v20(s32 player) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v20(player);
    }
    return 0;
}

s32 ModeMgr::func_v19(s32 player, s32 scriptId) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v19(player, scriptId);
    }
    return 0;
}

s32 ModeMgr::func_v18(s32 player, s32 mapIndex, u8 recordIndex) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v18(player, mapIndex, recordIndex);
    }
    return 0;
}

s32 ModeMgr::func_v14(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v14(player, mapId, recordName, exitKind);
    }
    return 0;
}

s32 ModeMgr::func_v15(s32 player, s32 mapId, Pokemon *character, u8 fades, u8 isolatesCharacter) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v15(player, mapId, character, fades, isolatesCharacter);
    }
    return 0;
}

s32 ModeMgr::func_v12(s32 player, s32 memberIndex) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v12(player, memberIndex);
    }
    return 0;
}

s32 ModeMgr::func_v11(s32 player, u32 memberIndex, s32 enabled) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v11(player, memberIndex, enabled);
    }
    return 0;
}

void ModeMgr::func_v10() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v10();
    }
}

void ModeMgr::func_v9() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v9();
    }
}

void ModeMgr::func_v8() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v8();
    }
}

void ModeMgr::func_v7() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v7();
    }
}

void ModeMgr::func_v6() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v6();
    }
}

void ModeMgr::func_v5(s32 missionId, s32 arg) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v5(missionId, arg);
    }
}

void ModeMgr::func_v3() {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v3();
    }
}

void ModeMgr::func_v4(s32 mapIndex, u8 recordIndex) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v4(mapIndex, recordIndex);
    }
}

void ModeMgr::func_v2(s32 missionId, s32 arg) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v2(missionId, arg);
    }
}

s32 ModeBase::func_v114(s32 player) {
    return 0;
}

s32 ModeBase::func_v113(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    return 0;
}

void ModeBase::func_v110(s32 player) {}

BOOL ModeBase::func_v109(s32 player) {
    return TRUE;
}

void ModeBase::func_v108(s32 player, s32 amount, u8 showsEffect) {}

u8 ModeBase::func_v107() {
    return 1;
}

void ModeBase::func_v106(u8 value) {}

void ModeBase::func_v105(u8 requested) {}

void ModeBase::func_v103(Unk02003260A *character) {}

void ModeBase::func_v102(u8 disabled) {}

void ModeBase::func_v101(u8 disabled) {}

void ModeBase::func_v100(s32 openMode) {}

void ModeBase::func_v99(s32 player) {}

s32 ModeBase::func_v97() {
    return 0;
}

s32 ModeBase::func_v96(s32 saveKind, s32 saveArgument) {
    return 0;
}

void ModeBase::func_v95(s32 player, s32 frames) {}

s32 ModeBase::func_v93() {
    return 0;
}

void ModeBase::func_v92(s32 rowId, s32 variant) {}

s32 ModeBase::func_v91(s32 x, s32 y) {
    return 0;
}

s32 ModeBase::func_v90(s32 player) {
    return 0;
}

s32 ModeBase::func_v89(s32 player) {
    return 0;
}

s32 ModeBase::func_v88(s32 player, u32 memberIndex) {
    return 0;
}

s32 ModeBase::func_v87() {
    return mUnk_04;
}

s32 ModeBase::func_v86() {
    return mUnk_04;
}

void ModeBase::func_v81(s32 player) {}

void ModeBase::func_v80(s32 player) {}

s32 ModeBase::func_v79(s32 player) {
    return 0;
}

s32 ModeBase::func_v78(s32 player, Pokemon *character) {
    return 0;
}

s32 ModeBase::func_v77(s32 player, Pokemon *character, s32 entryKind) {
    return 0;
}

s32 ModeBase::func_v76(s32 player, Pokemon *character) {
    return 0;
}

void ModeBase::func_v75(s32 player, s32 scriptId) {}

void ModeBase::func_v74(s32 player, s32 scriptId) {}

s32 ModeBase::func_v73(s32 player) {
    return 0;
}

void ModeBase::func_v72(s32 player, s32 scriptId, s32 delayFrames) {}

s32 ModeBase::func_v71(s32 player) {
    return 0;
}

void ModeBase::func_v70(s32 player, s32 scriptId, s32 delayFrames, u8 cancelsOnMove) {}

s32 ModeBase::func_v69(s32 player) {
    return 0;
}

void ModeBase::func_v68(s32 player, s32 scriptId, u8 keepsScript) {}

void ModeBase::func_v67(s32 player) {}

u8 ModeBase::func_v65(s32 player) {
    return FALSE;
}

u8 ModeBase::func_v64(s32 player) {
    return FALSE;
}

s32 ModeBase::func_v63(s32 player) {
    return 0;
}

void ModeBase::func_v62(s32 player, u8 effectCount) {}

void ModeBase::func_v61(s32 player, s32 itemKind) {}

void ModeBase::func_v60(s32 player, s32 requested) {}

s32 ModeBase::func_v59(s32 player) {
    return 1;
}

void ModeBase::func_v58(s32 player, s32 telopCode) {}

u8 *ModeBase::func_v57(s32 player) {
    return NULL;
}

u8 *ModeBase::func_v56(s32 player) {
    return NULL;
}

s32 ModeBase::func_v55(Unk020fb90cC *params) {
    return 0;
}

s32 *ModeBase::func_v54(s32 player) {
    return NULL;
}

s32 ModeBase::func_v53(UnkStruct_0201f3d0 *request) {
    return 0;
}

UnkStruct_0201f3d0 ModeBase::func_v50(Vec3 *pos, Pokemon *character) {
    return UnkStruct_0201f3d0();
}

s32 ModeBase::func_v49(s32 frozen) {
    return frozen;
}

s32 ModeBase::func_v48(s32 enabled) {
    return enabled;
}

s32 ModeBase::func_v47(s32 enabled) {
    return enabled;
}

s32 ModeBase::func_v46(s32 enabled) {
    return enabled;
}

s32 ModeBase::func_v45(s32 player, s32 locked) {
    return 0;
}

s32 ModeBase::func_v44(s32 player, s32 enabled) {
    return 0;
}

s32 ModeBase::func_v43(s32 player, s32 enabled) {
    return 0;
}

s32 ModeBase::func_v42(s32 player) {
    return 0;
}

s32 ModeBase::func_v41(s32 player) {
    return 0;
}

s32 ModeBase::func_v40(s32 player) {
    return 0;
}

s32 ModeBase::OpenPlayerCaptureMenu(s32 player) {
    return 0;
}

s32 ModeBase::func_v38(s32 player, Pokemon *character) {
    return 0;
}

s32 ModeBase::func_v37(s32 player) {
    return 0;
}

void ModeBase::func_v36(s32 player, u8 blocked) {}

s32 ModeBase::func_v35(s32 player) {
    return 1;
}

s32 ModeBase::func_v34(s32 player, s32 open) {
    return 0;
}

s32 ModeBase::func_v33(s32 player, s32 scriptId) {
    return 0;
}

s32 ModeBase::func_v32(s32 player, s32 messageId, Pokemon *firstCharacter, Pokemon *secondCharacter,
                       Pokemon *thirdCharacter) {
    return 0;
}

s32 ModeBase::func_v31(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    return 0;
}

void ModeBase::func_v29(s32 player, s32 unused) {}

s32 ModeBase::func_v28(s32 player) {
    return 0;
}

s32 ModeBase::func_v27(s32 player) {
    return 0;
}

void ModeBase::func_v26(s32 player, s32 score) {}

s32 ModeBase::func_v25(s32 player) {
    return 0;
}

s32 ModeBase::func_v24(s32 player) {
    return 0;
}

s32 ModeBase::func_v23(s32 player) {
    return 0;
}

s32 ModeBase::func_v22(s32 player) {
    return 0;
}

s32 ModeBase::func_v21(s32 player) {
    return 0;
}

s32 ModeBase::func_v20(s32 player) {
    return 0;
}

s32 ModeBase::func_v19(s32 player, s32 scriptId) {
    return 0;
}

s32 ModeBase::func_v18(s32 player, s32 mapIndex, u8 recordIndex) {
    return 0;
}

s32 ModeBase::func_v14(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    return 0;
}

s32 ModeBase::func_v15(s32 player, s32 mapId, Pokemon *character, u8 fades, u8 isolatesCharacter) {
    return 0;
}

s32 ModeBase::func_v12(s32 player, s32 memberIndex) {
    return 0;
}

s32 ModeBase::func_v11(s32 player, u32 memberIndex, s32 enabled) {
    return 0;
}

void ModeBase::func_v10() {}

void ModeBase::func_v9() {}

void ModeBase::func_v8() {}

void ModeBase::func_v7() {}

void ModeBase::func_v6() {}

void ModeBase::func_v5(s32 missionId, s32 arg) {}

void ModeBase::func_v3() {}

void ModeBase::func_v4(s32 mapIndex, u8 recordIndex) {}

s32 ModeBase::func_v0(s32 player, u8 visible) {
    return 1;
}

void Obj::vfunc_0c() {
    AdvanceObjAnim(this);
}

void Obj::vfunc_08() {}

#pragma thumb off
