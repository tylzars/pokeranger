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

inline s32 State2::func_v2() {
    mUnk_04++;
    if (mUnk_04 == 270) {
        StartMainScreenFadeToWhite(data_020f18c8, 30);
        StartSubScreenFadeToWhite(data_020f18c8, 30);
    }
    return mUnk_04 > 300;
}

inline s32 State1::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if (mUnk_04 > 120 && ((mUnk_04 / 30) & 1)) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (mUnk_04 > 90 && (mUnk_04 > 0xe10 || data_020f1874->mUnk_10 != 0)) {
            mUnk_08 = 1;
            StartSubScreenFadeToWhite(data_020f18c8, 30);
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

inline s32 State0::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if ((mUnk_04 / 30) & 1) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (data_020f1874->mUnk_10 != 0) {
            mUnk_08 = 1;
            StartSubScreenFadeToWhite(data_020f18c8, 30);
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
    FadeInSubScreen(data_020f18c8, 30);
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
    FadeInSubScreen(data_020f18c8, 30);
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
        mUnk_00 = 0;
        Unk020fa684B r;
        r.mUnk_00 = p;
        return r;
    }

    UnkStruct_020fb6cc *mUnk_00;
};

static inline void func_ov001_020fa684_inline2(ModeWarning *t, Unk020fa684B a) {
    UnkStruct_020fb6cc *b = a.mUnk_00;
    UnkStruct_020fb6cc *o = t->mUnk_34;
    if (o != a.mUnk_00) {
        delete o;
        t->mUnk_34 = b;
    }
}

ModeWarning::ModeWarning() {
    State0 *p;
    CompressibleFile f1;
    CompressibleFile f2;
    CompressibleFile f3;
    mUnk_34 = 0;
    p = new State0;
    mUnk_38 = p;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    func_0201ef40(*this);
    func_0201f074(*this, 4);
    func_0201f0b4(*this, 3);
    func_0201f094(*this, 0x70);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x8084;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    VBlankIntrWait();
    InitAndOpenFile(&f1, "/title/warning_c.dat");
    {
        Unk020af304<u8> g1((GetFileDataSize(&f1) + 15) & ~15);
        ReadFileData(&f1, g1.mUnk_00, 0);
        DC_FlushRange(g1.mUnk_00, g1.mUnk_04);
        LoadBG0CharSub(g1.mUnk_00, 0, g1.mUnk_04);
    }
    if ((f1.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f1);
    }
    InitAndOpenFile(&f2, "/title/warning_p.dat");
    {
        Unk020af304<u8> g2((GetFileDataSize(&f2) + 15) & ~15);
        ReadFileData(&f2, g2.mUnk_00, 0);
        DC_FlushRange(g2.mUnk_00, g2.mUnk_04);
        GXS_LoadBGPltt(g2.mUnk_00, 0, g2.mUnk_04);
    }
    if ((f2.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f2);
    }
    InitAndOpenFile(&f3, "/title/warning_s.dat");
    {
        Unk020af304<u8> g3((GetFileDataSize(&f3) + 15) & ~15);
        ReadFileData(&f3, g3.mUnk_00, 0);
        DC_FlushRange(g3.mUnk_00, g3.mUnk_04);
        LoadBG0ScrSub(g3.mUnk_00, 0, g3.mUnk_04);
    }
    if ((f3.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f3);
    }
    data_020f18c8->mUnk_08.func_0201e754();
    data_020f18c8->mUnk_08.func_0201e590(3);
    data_020f18c8->mUnk_08.func_0201e590(2);
    data_020f18c8->mUnk_08.func_0201e584(6);
    data_020f18c8->mUnk_08.func_0201e54c(4);
    {
        Unk020fa684A m(new UnkStruct_020fb6cc);
        func_ov001_020fa684_inline2(this, m.func_ov001_020fa684_inline3());
    }
    FadeInMainScreen(data_020f18c8, 30);
    FadeInSubScreen(data_020f18c8, 30);
}

ModeWarning::~ModeWarning() {
    VBlankIntrWait();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, 0);
    if (mUnk_38 != 0) {
        delete mUnk_38;
    }
    delete mUnk_34;
}

FactoryBase *ModeWarning::func_v118() {
    if (mUnk_38->func_v2()) {
        if (dynamic_cast<State0 *>(mUnk_38)) {
            delete mUnk_38;
            mUnk_38 = new State1;
        } else if (dynamic_cast<State1 *>(mUnk_38)) {
            delete mUnk_38;
            mUnk_38 = new State2;
        } else if (dynamic_cast<State2 *>(mUnk_38)) {
            return data_020f18e4;
        }
    }
    mUnk_34->func_ov001_020fad9c();
    return 0;
}

void ModeWarning::func_v119() {
    mUnk_34->func_ov001_020fac00();
}
