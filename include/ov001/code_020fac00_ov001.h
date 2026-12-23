#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"
#include "code_020c1718.h"
#include "code_020c1734.h"
#include "main/sin_cos.h"

extern "C" void VBlankIntrWait();

void DrawWarningTitleFade(BOOL isBlack, s16 strength);

enum WarningTitleTexFormat {
    WARNING_TITLE_TEX_FORMAT_0,
    WARNING_TITLE_TEX_32_COLORS,
    WARNING_TITLE_TEX_4_COLORS,
    WARNING_TITLE_TEX_16_COLORS,
    WARNING_TITLE_TEX_256_COLORS,
    WARNING_TITLE_TEX_FORMAT_5,
    WARNING_TITLE_TEX_8_COLORS,
    WARNING_TITLE_TEX_DIRECT_COLOR
};

struct WarningTitleBillboard {
    void DrawScaled(s32 b, s32 c, s32 d, s32 e);
    void Draw(s32 b, s32 c, s32 d);
    WarningTitleBillboard *Load(WarningTitleTexFormat b, const char *c, s32 d, s32 e, const char *f, s32 g);
    WarningTitleBillboard *Upload(WarningTitleTexFormat b, const void *c, s32 d, s32 e, const void *f, s32 g);

    /* 00 */ WarningTitleTexFormat mFormat;
    /* 04 */ u32 mWidth;
    /* 08 */ u32 mHeight;
    /* 0c */ s32 mTexOffset;
    /* 10 */ u32 mPlttOffset;
};

static inline u32 MakeWarningTitleTexParam(WarningTitleTexFormat f, s32 y, s32 x, u32 p, u32 k) {
    return ((x << 23) | ((y << 20) | ((p >> 3) | (f << 26) | 0x40000000))) | k;
}

class WarningTitleIntro {
public:
    WarningTitleIntro();
    ~WarningTitleIntro();
    void DrawStar(s32 b, s32 c, s32 d, s32 e, s32 f);
    void Draw(s32 b);

    /* 00 */ s32 mNextTexOffset;
    /* 04 */ s32 mNextPlttOffset;
    /* 08 */ WarningTitleBillboard mPokemonD;
    /* 1c */ WarningTitleBillboard mStarC;
};

class Land2;

class Back2 {
public:
    Back2();
    virtual void DrawScenery(u32 a) = 0;
    void Draw(s32 b);

    /* 04 */ WarningTitleBillboard mRangerLogo;
    /* 18 */ WarningTitleBillboard mRangerLogoBack;
    /* 2c */ WarningTitleBillboard mTitleMainBack;
    /* 40 */ WarningTitleBillboard mTitleMainStar;
    /* 54 */ WarningTitleBillboard mShine;
    /* 68 */ WarningTitleBillboard mCopyright;
};

class Land2 : public Back2 {
public:
    Land2();
    virtual void DrawScenery(u32 b);
    void DrawOnidrill(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void DrawCloud(s32 b, s16 c, s16 d);

    /* 7c */ WarningTitleBillboard mPokemonA;
    /* 90 */ WarningTitleBillboard mCloudA;
    /* a4 */ WarningTitleBillboard mCloudB;
    /* b8 */ WarningTitleBillboard mCloudC;
    /* cc */ WarningTitleBillboard mStarA;
    /* e0 */ WarningTitleBillboard mStarB;
    /* f4 */ WarningTitleBillboard mOnidrill1;
};

class Sea2 : public Back2 {
public:
    Sea2();
    virtual void DrawScenery(u32 b);
    void DrawMantainOrLovecass(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void DrawBubble(s32 b, s32 c, s32 d, s32 e);

    /* 7c */ WarningTitleBillboard mPokemonB;
    /* 90 */ WarningTitleBillboard mLight;
    /* a4 */ WarningTitleBillboard mBubble;
    /* b8 */ WarningTitleBillboard mFish;
    /* cc */ WarningTitleBillboard mLovecass;
    /* e0 */ WarningTitleBillboard mMantain;
};

class Forest2 : public Back2 {
public:
    Forest2();
    virtual void DrawScenery(u32 b);
    void DrawManky(s16 b, s16 c, s32 d, s16 e, s16 f, u8 g);
    void DrawLeaf(s16 b, s16 c, s32 d, s32 e);

    /* 7c */ WarningTitleBillboard mPokemonC;
    /* 90 */ WarningTitleBillboard mSunLight;
    /* a4 */ WarningTitleBillboard mTreeA00;
    /* b8 */ WarningTitleBillboard mTreeA01;
    /* cc */ WarningTitleBillboard mTreeB00;
    /* e0 */ WarningTitleBillboard mTreeC00;
    /* f4 */ WarningTitleBillboard mTreeC01;
    /* 108 */ WarningTitleBillboard mTreeD00;
    /* 11c */ WarningTitleBillboard mTreeE00;
    /* 130 */ WarningTitleBillboard mTreeE01;
    /* 144 */ WarningTitleBillboard mTreeE02;
    /* 158 */ WarningTitleBillboard mTreeE03;
    /* 16c */ WarningTitleBillboard mLeaf00;
    /* 180 */ WarningTitleBillboard mOnidrill2;
    /* 194 */ WarningTitleBillboard mManky;
};

class WarningTitleAnim {
public:
    WarningTitleAnim();
    ~WarningTitleAnim();
    void Draw();
    void Update();

    /* 00 */ WarningTitleIntro *mIntro;
    /* 04 */ Back2 *mScenery;
    /* 08 */ u32 mElapsedFrames;
    /* 0c */ u16 mSceneryKind;
    /* 0e */ u8 mPlaysFullCycle;
    /* 0f */ u8 mStreamRestartBlocked;
    /* 10 */ s32 mStreamSoundOwner;
    /* 14 */ u32 mStreamVolume;
    /* 18 */ u32 mStreamFadeTimer;
    /* 1c */ u8 mStreamRequested;
    /* 20 */ HSN::FgmHandle mFgmHandle;
};

void ComputeWarningTitleMankyHop(s32 startX, s32 startY, s32 endX, s32 endY, u32 time, s32 *outX, s32 *outY,
                                 s32 *outFrame);

void SetWarningWaveTexCoord(s32 frame, s16 column, s16 row);
void DrawWarningTitleBillboardAlpha(Land2 *owner, WarningTitleBillboard *billboard, s32 x, s32 y, s16 alpha);
void DrawWarningTitleBillboardPartScaled(WarningTitleBillboard *billboard, s32 left, s16 top, s32 right, s16 bottom,
                                         s32 x, s32 y, s32 z, s32 scale);
void DrawWarningTitleBillboardPart(WarningTitleBillboard *billboard, s32 left, s16 top, s32 right, s16 bottom, s32 x,
                                   s32 y, s32 z);

s16 WarningTitleSin(s32 angle);
s16 WarningTitleCos(s32 angle);
