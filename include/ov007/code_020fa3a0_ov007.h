#pragma once

#include "types.h"
#include "main/code_0201f8d4.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

class EffectFadeBase : public EffectBase {
public:
    EffectFadeBase();
    virtual ~EffectFadeBase();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 mUnk_2ba;
};

#include "main/code_020b494c.h"
#include "main/code_020075cc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02064648.h"
#include "main/code_02007340.h"
#include "main/code_02098a3c.h"
#include "main/code_0202c330.h"
#include "main/code_02048acc.h"
#include "main/code_02097f4c.h"
#include "main/code_0206fd84.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_020b7ac8.h"

void func_ov007_020fafb4();

class DistselectPlayer : public EffectFadeBase {
public:
    DistselectPlayer(s32 b);
    virtual ~DistselectPlayer();
    virtual void func_v4();
    virtual void func_v6();
    void func_020fafcc();
    void func_020fb00c();
    void func_020fb038();
    void func_020fb0c0(s32 b);
    void func_020fb1e4();

    /* 2bb */ u8 pad_2bb[0x1];
    /* 2bc */ Unk02007048B *mUnk_2bc;
    /* 2c0 */ ColorFade mUnk_2c0;
    /* 2d4 */ Vec3 mUnk_2d4;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUnk_2ed;
};

class ModeDistselectInit : public Mode {
public:
    ModeDistselectInit();
};

class ModeDistselect : public ModeDistselectInit {
public:
    ModeDistselect();
    virtual ~ModeDistselect();
    virtual FactoryBase *func_v118();
    virtual void func_v119();
    s32 func_020fa3e8(s32 b, s32 c);

    /* 0034 */ DataFileCache mUnk_0034;
    /* 003c */ UnkStruct_020b4d5cB mUnk_003c;
    /* 0080 */ Unk02007340B mUnk_0080;
    /* 009c */ UnkStruct_020b7ac8 mUnk_009c;
    /* 00ac */ SaveData mUnk_00ac;
    /* 3180 */ BgMgr mUnk_3180;
    /* 31d0 */ Unk020f4fd0 mUnk_31d0;
    /* 31d4 */ ModeMessageArgs mUnk_31d4;
    /* 3200 */ MessageTextMgr mUnk_3200;
    /* 3230 */ Unk020f4754B mUnk_3230;
    /* 329c */ MessageWindow *mUnk_329c;
    /* 32a0 */ u8 mUnk_32a0[0x800];
    /* 3aa0 */ void *mUnk_3aa0;
    /* 3aa4 */ Bg mUnk_3aa4;
    /* 3acc */ BillboardPool mUnk_3acc;
    /* 90d4 */ DistselectPlayer mUnk_90d4;
    /* 93c4 */ DistselectPlayer mUnk_93c4;
    /* 96b4 */ UnkStruct_0208eebc mUnk_96b4;
    /* 9724 */ s32 mUnk_9724;
    /* 9728 */ u8 mUnk_9728;
};
