#include "ov001/code_020fa3a0_ov001.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5c54.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "ov001/code_020fac00_ov001.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"
#include "code_020c39b8.h"
#include "code_020c5094.h"
#include "code_020c1f28.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_020b46d8.h"
#include "code_020c4954.h"
#include "main/code_020b46fc.h"
#include "main/code_02003260.h"
#include "main/code_0201e754.h"
#include "main/code_02047210.h"
#include "main/code_020b27dc.h"
#include "main/code_020af4c8.h"
#include "main/code_02001418.h"
#include "main/code_020b44a0.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_020d93b4.h"
#include "main/code_020af21c.h"
#include "main/code_020a5584.h"

// Third page: held for 270 frames, faded to white and finished after 300.
inline s32 State2::func_v2() {
    mUnk_04++;
    if (mUnk_04 == 270) {
        StartMainScreenFadeToWhite(gModeMgr, 30);
        StartSubScreenFadeToWhite(gModeMgr, 30);
    }
    return mUnk_04 > 300;
}

// Second page: fades out on a press or after 3600 frames, not before 90.
inline s32 State1::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if (mUnk_04 > 120 && ((mUnk_04 / 30) & 1)) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (mUnk_04 > 90 && (mUnk_04 > 0xe10 || gController->mPressedKeys != 0)) {
            mUnk_08 = 1;
            StartSubScreenFadeToWhite(gModeMgr, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// First page: a window blinks until a press, then the sub screen fades out.
inline s32 State0::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if ((mUnk_04 / 30) & 1) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (gController->mPressedKeys != 0) {
            mUnk_08 = 1;
            StartSubScreenFadeToWhite(gModeMgr, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

inline State0::State0() : mUnk_04(0), mUnk_08(0) {
    VBlankIntrWait();
    reg_G2S_DB_BG0OFS = 0xaa0000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x5d67;
}

inline State1::State1() : mUnk_04(0), mUnk_08(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 1;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0xa0b4;
    FadeInSubScreen(gModeMgr, 30);
}

inline State2::State2() : mUnk_04(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0x840000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x3c82;
    FadeInSubScreen(gModeMgr, 30);
}

struct Unk020fa684B {
    UnkStruct_020fb6cc *mUnk_00;
};

struct Unk020fa684A {
    Unk020fa684A(UnkStruct_020fb6cc *a) : mUnk_00(a) {}
    ~Unk020fa684A() {
        delete mUnk_00;
    }
    Unk020fa684B func_ov001_020fa684_inline3() {
        UnkStruct_020fb6cc *p = mUnk_00;
        mUnk_00 = NULL;
        Unk020fa684B r;
        r.mUnk_00 = p;
        return r;
    }

    UnkStruct_020fb6cc *mUnk_00;
};

static inline void func_ov001_020fa684_inline2(ModeWarning *mode, Unk020fa684B result) {
    UnkStruct_020fb6cc *title = result.mUnk_00;
    UnkStruct_020fb6cc *previous = mode->mUnk_34;
    if (previous != result.mUnk_00) {
        delete previous;
        mode->mUnk_34 = title;
    }
}

ModeWarning::ModeWarning() {
    State0 *state;
    CompressibleFile charsFile;
    CompressibleFile paletteFile;
    CompressibleFile screenFile;
    mUnk_34 = NULL;
    state = new State0;
    mCurrentState = state;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    QueueClearVideoMemory(*this);
    SetSubBgBank(*this, 4);
    SetTexBank(*this, 3);
    SetTexPlttBank(*this, 0x70);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x8084;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    VBlankIntrWait();
    InitAndOpenFile(&charsFile, "/title/warning_c.dat");
    {
        Unk020af304<u8> chars((GetFileDataSize(&charsFile) + 15) & ~15);
        ReadFileData(&charsFile, chars.mUnk_00, 0);
        DC_FlushRange(chars.mUnk_00, chars.mUnk_04);
        LoadBG0CharSub(chars.mUnk_00, 0, chars.mUnk_04);
    }
    if ((charsFile.mStat & 0x10) != 0 ? TRUE : FALSE) {
        FS_CloseFile(&charsFile);
    }
    InitAndOpenFile(&paletteFile, "/title/warning_p.dat");
    {
        Unk020af304<u8> palette((GetFileDataSize(&paletteFile) + 15) & ~15);
        ReadFileData(&paletteFile, palette.mUnk_00, 0);
        DC_FlushRange(palette.mUnk_00, palette.mUnk_04);
        GXS_LoadBGPltt(palette.mUnk_00, 0, palette.mUnk_04);
    }
    if ((paletteFile.mStat & 0x10) != 0 ? TRUE : FALSE) {
        FS_CloseFile(&paletteFile);
    }
    InitAndOpenFile(&screenFile, "/title/warning_s.dat");
    {
        Unk020af304<u8> screenMap((GetFileDataSize(&screenFile) + 15) & ~15);
        ReadFileData(&screenFile, screenMap.mUnk_00, 0);
        DC_FlushRange(screenMap.mUnk_00, screenMap.mUnk_04);
        LoadBG0ScrSub(screenMap.mUnk_00, 0, screenMap.mUnk_04);
    }
    if ((screenFile.mStat & 0x10) != 0 ? TRUE : FALSE) {
        FS_CloseFile(&screenFile);
    }
    gModeMgr->mUnk_08.ResetSoundGroups();
    gModeMgr->mUnk_08.LoadKind0SoundGroup(3);
    gModeMgr->mUnk_08.LoadKind0SoundGroup(2);
    gModeMgr->mUnk_08.LoadKind1SoundGroup(6);
    gModeMgr->mUnk_08.LoadKind3SoundGroup(4);
    {
        Unk020fa684A m(new UnkStruct_020fb6cc);
        func_ov001_020fa684_inline2(this, m.func_ov001_020fa684_inline3());
    }
    FadeInMainScreen(gModeMgr, 30);
    FadeInSubScreen(gModeMgr, 30);
}

ModeWarning::~ModeWarning() {
    VBlankIntrWait();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, 0);
    if (mCurrentState != NULL) {
        delete mCurrentState;
    }
    delete mUnk_34;
}

// Steps the three pages in turn, then asks for the next mode; the title picture runs beside them.
FactoryBase *ModeWarning::UpdateMode() {
    if (mCurrentState->func_v2()) {
        if (dynamic_cast<State0 *>(mCurrentState)) {
            delete mCurrentState;
            mCurrentState = new State1;
        } else if (dynamic_cast<State1 *>(mCurrentState)) {
            delete mCurrentState;
            mCurrentState = new State2;
        } else if (dynamic_cast<State2 *>(mCurrentState)) {
            return gFactoryModeCopyright;
        }
    }
    mUnk_34->Update();
    return NULL;
}

void ModeWarning::DrawMode() {
    mUnk_34->Draw();
}
