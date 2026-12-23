#pragma once

#include "types.h"
#include "Message/text_printer.h"
#include "Sound/fgm_handle_class.h"

// Frames of one scenery, its intro included; the next scenery follows.
#define TITLE_CYCLE_FRAMES 3180
#define TITLE_INTRO_FRAMES 300
// Frame the scenery takes over from the white screen.
#define TITLE_SCENERY_START_FRAME 360
#define TITLE_FADE_FRAMES 0x5a
#define TITLE_STREAM_FADE_FRAMES 60
#define TITLE_STREAM_VOLUME_MAX 127
// Screen centre in fx32 pixels.
#define TITLE_CENTER_X 0x80000
#define TITLE_CENTER_Y 0x60000
// Values of TitleAnimation::mSceneryKind.
#define TITLE_SCENERY_LAND 0
#define TITLE_SCENERY_SEA 1
#define TITLE_SCENERY_FOREST 2
#define TITLE_SCENERY_COUNT 3
enum TitleTexFormat {
    TITLE_TEX_FORMAT_0,
    TITLE_TEX_FORMAT_1,
    TITLE_TEX_FORMAT_2,
    TITLE_TEX_FORMAT_3,
    TITLE_TEX_FORMAT_4,
    TITLE_TEX_FORMAT_5,
    TITLE_TEX_FORMAT_6,
    TITLE_TEX_FORMAT_7
};

// One title texture in VRAM, drawn as a textured quad.
struct TitleBillboard {
    TitleBillboard *Upload(TitleTexFormat format, const void *texels, s32 width, s32 height, const void *palette,
                           s32 paletteSize);
    TitleBillboard *Load(TitleTexFormat format, const char *texPath, s32 width, s32 height, const char *plttPath,
                         s32 plttSize);
    void Draw(s32 x, s32 y, s32 z);
    void DrawScaled(s32 x, s32 y, s32 z, s32 scale);

    /* 00 */ TitleTexFormat mFormat;
    /* 04 */ u32 mWidth;
    /* 08 */ u32 mHeight;
    /* 0c */ u32 mTexOffset;
// mPlttOffset is -1 when the texture has no palette.
    /* 10 */ u32 mPlttOffset;
};

// The star burst and picture that open each cycle; also tracks the next free texture and palette VRAM.
struct TitleIntro {
    TitleIntro();
    ~TitleIntro();
    void Draw(s32 frame);
    void DrawStar(s32 kind, s32 x, s32 y, s32 depth, s32 scale);

    /* 00 */ s32 mNextTexOffset;
    /* 04 */ s32 mNextPlttOffset;
    /* 08 */ TitleBillboard mPokemonD;
    /* 1c */ TitleBillboard mStarC;
};

#include "registers.h"
#include "Character/character_mgr.h"

static inline void SetTitleTexParamWrap(TitleTexFormat format, s32 sizeS, s32 sizeT, u32 texOffset, u32 wrapBits) {
    reg_G3_TEXIMAGE_PARAM = ((sizeT << 23) | ((sizeS << 20) | ((texOffset >> 3) | (format << 26) | 0x40000000))) |
                            (wrapBits << 16) | 0x20000000;
}

// Scenery base: logo, copyright and shine over the layers of DrawScenery.
class Back {
public:
    Back();
    virtual void DrawScenery(u32 frame) = 0;
    void Draw(s32 frame);

    /* 04 */ TitleBillboard mRangerLogo;
    /* 18 */ TitleBillboard mRangerLogoBack;
// mTitleMainBack and mTitleMainStar are loaded and not drawn.
    /* 2c */ TitleBillboard mTitleMainBack;
    /* 40 */ TitleBillboard mTitleMainStar;
    /* 54 */ TitleBillboard mShine;
    /* 68 */ TitleBillboard mCopyright;
};

// Scenery with clouds, stars and onidrill1, a figure that circles with changing frames.
class Land : public Back {
public:
    void DrawTitleBillboardAlpha(TitleBillboard *sprite, s32 x, s32 y, s16 alpha);
    Land();
    virtual void DrawScenery(u32 frame);
    void DrawCloud(s32 kind, s16 offsetX, s16 phase);
    void DrawOnidrill(s32 frame, s32 x, s32 y, s32 z, s32 scale, s32 angle);

    /* 7c */ TitleBillboard mPokemonA;
    /* 90 */ TitleBillboard mCloudA;
    /* a4 */ TitleBillboard mCloudB;
    /* b8 */ TitleBillboard mCloudC;
    /* cc */ TitleBillboard mStarA;
    /* e0 */ TitleBillboard mStarB;
    /* f4 */ TitleBillboard mOnidrill1;
};

// Scenery with a rippling background, mantain (one swimming figure), lovecass (eight more) and bubbles.
class Sea : public Back {
public:
    Sea();
    virtual void DrawScenery(u32 frame);
    void DrawMantainOrLovecass(s32 kind, s32 x, s32 y, s32 depth, s32 scale, s32 angle);
    void DrawBubble(s32 x, s32 y, s32 phase, s32 size);

    /* 7c */ TitleBillboard mPokemonB;
    /* 90 */ TitleBillboard mLight;
    /* a4 */ TitleBillboard mBubble;
// mFish is loaded and not drawn.
    /* b8 */ TitleBillboard mFish;
    /* cc */ TitleBillboard mLovecass;
    /* e0 */ TitleBillboard mMantain;
};

// Scenery with swaying trees, a leaf, sun light, onidrill2 and manky, a hopping figure.
class Forest : public Back {
public:
    Forest();
    virtual void DrawScenery(u32 frame);
    void DrawManky(s16 x, s16 y, s32 depth, s16 scale, s16 hopFrame, u8 isFlipped);
    void DrawLeaf(s16 x, s16 y, s32 scale, s32 angle);

    /* 7c */ TitleBillboard mPokemonC;
    /* 90 */ TitleBillboard mSunLight;
    /* a4 */ TitleBillboard mTreeA00;
    /* b8 */ TitleBillboard mTreeA01;
    /* cc */ TitleBillboard mTreeB00;
    /* e0 */ TitleBillboard mTreeC00;
    /* f4 */ TitleBillboard mTreeC01;
    /* 108 */ TitleBillboard mTreeD00;
    /* 11c */ TitleBillboard mTreeE00;
    /* 130 */ TitleBillboard mTreeE01;
    /* 144 */ TitleBillboard mTreeE02;
    /* 158 */ TitleBillboard mTreeE03;
    /* 16c */ TitleBillboard mLeaf00;
    /* 180 */ TitleBillboard mOnidrill2;
    /* 194 */ TitleBillboard mManky;
};

void ComputeMankyHop(s32 startX, s32 startY, s32 endX, s32 endY, u32 time, s32 *outX, s32 *outY, s32 *outFrame);
void DrawTitleBillboardPartScaled(TitleBillboard *sprite, s32 left, s16 top, s32 right, s16 bottom, s32 x, s32 y, s32 z,
                                  s32 scale);
void DrawTitleBillboardPart(TitleBillboard *sprite, s32 left, s32 top, s32 right, s16 bottom, s32 x, s32 y, s32 z);
void SetWaveTexCoord(s32 frame, s16 column, s16 row);

s16 TitleCos(s32 angle);
s16 TitleSin(s32 angle);

// The title screen animation: an intro, then Land, Sea or Forest scenery, in turn, with a sound stream.
class TitleAnimation {
public:
    TitleAnimation();
    ~TitleAnimation();
    void Update();
    void StoreStreamVolume(s32 volume);
    s32 GetStreamVolume();
    void FadeOutStream(s32 frames);
    void RequestStream();
    void Draw();

    /* 00 */ TitleIntro *mIntro;
    /* 04 */ Back *mScenery;
    /* 08 */ u32 mElapsedFrames;
    /* 0c */ u16 mSceneryKind;
// TRUE: the cycle runs, with intro, fades and a change of scenery; FALSE: only the current scenery is drawn.
    /* 0e */ u8 mPlaysFullCycle;
    /* 0f */ u8 mStreamRestartBlocked;
    /* 10 */ u8 mStream[0x4];
    /* 14 */ u32 mStreamVolume;
    /* 18 */ u32 mStreamFadeTimer;
    /* 1c */ u8 mStreamRequested;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ HSN::FgmHandle mSoundPlayer;
};

void DrawTitleFade(BOOL isBlack, s16 strength);
