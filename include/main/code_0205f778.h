#pragma once

#include "types.h"
#include "main/code_0205f2c4.h"
#include "main/code_020b62ac.h"

struct Unk0205f738;
// Fade length used when a caller passes -1.
#define MAP_WEATHER_DEFAULT_FADE_FRAMES 0x78
struct Unk0205f2c4F;
struct Unk0205f2c4G;
struct Unk0205f778B;
struct Unk02061324B;
class Map;

class MapWeatherSmoke {
public:
    MapWeatherSmoke(Map *a);
    virtual ~MapWeatherSmoke();
    virtual void Update();
    virtual void Animate();
    virtual void Draw();
    virtual void StartFadeIn(s32 a);
    virtual void StartFadeOut(s32 a);

    /* 04 */ Unk020b63a0 mKiri3Dat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 pad_11;
    /* 12 */ u16 mPulseAngle;
    /* 14 */ u16 mPulsePauseTimer;
    /* 16 */ u16 mFadeFrames;
    /* 18 */ u16 mFadeFrameCount;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ s32 mFadeLevel;
    /* 20 */ s32 mFadeStartLevel;
    /* 24 */ s32 mFadeTargetLevel;
    /* 28 */ s32 mProximityLevel;
    /* 2c */ s32 mTexOffsetX;
    /* 30 */ s32 mTexOffsetY;
    /* 34 */ Map *mMap;
    /* 38 */ u8 mPulses;
    /* 39 */ u8 mDrawsTint;
    /* 3a */ u16 mColor;
    /* 3c */ s32 mScrollXPerFrame;
    /* 40 */ s32 mScrollYPerFrame;
    /* 44 */ u8 mPulseKiriAlphaMin;
    /* 45 */ u8 mPulseKiriAlphaMax;
    /* 46 */ u8 mKiriAlpha;
    /* 47 */ u8 mPulseTintAlphaMin;
    /* 48 */ u8 mPulseTintAlphaMax;
    /* 49 */ u8 mTintAlpha;
    /* 4a */ u8 mHasPosition;
    /* 4b */ u8 mAutoFadeOut;
};

class MapWeatherSmokeWhite : public MapWeatherSmoke {
public:
    MapWeatherSmokeWhite(Map *a, s32 b);
    virtual ~MapWeatherSmokeWhite();
    virtual void Update();

    /* 4c */ s32 mHoldTimer;
    /* 50 */ Vec3 mPosition;
    /* 5c */ u8 pad_5c[0x4];
};

void *func_02060c48(void *a, Map *b, s32 c);
void DrawMapWeatherWCircle(Unk0205f778B *circle);
void SetupWCircleDraw(Unk0205f778B *circle, s32 color);
void NopMapWeatherWCircle(Unk0205f778B *circle);
void UpdateMapWeatherWCircle(Unk0205f778B *circle);
Unk0205f778B *ReleaseMapWeatherWCircle(Unk0205f778B *circle);
Unk0205f778B *InitMapWeatherWCircle(Unk0205f778B *circle, Map *map);
void DrawMapWeatherSandstorm(Unk0205f2c4G *sandstorm);
void AnimateMapWeatherSandstorm(Unk0205f2c4G *sandstorm);
void UpdateMapWeatherSandstorm(Unk0205f2c4G *layer);
Unk0205f2c4G *ReleaseMapWeatherSandstorm(Unk0205f2c4G *sandstorm);
Unk0205f2c4G *InitMapWeatherSandstorm(Unk0205f2c4G *sandstorm, Map *map);
void DrawMapWeatherKaze(Unk0205f2c4F *kaze);
void AnimateMapWeatherKaze(Unk0205f2c4F *kaze);
void UpdateMapWeatherKaze(Unk0205f2c4F *kaze);
void StopMapWeatherKaze(Unk0205f2c4F *kaze, s32 frames);
void StartMapWeatherKaze(Unk0205f2c4F *kaze, s32 frames);
Unk0205f2c4F *ReleaseMapWeatherKaze(Unk0205f2c4F *kaze);
Unk0205f2c4F *InitMapWeatherKaze(Unk0205f2c4F *kaze, Map *map);
void DrawMapWeatherPulseKiri(Unk02061324B *kiri);
void AnimateMapWeatherPulseKiri(Unk02061324B *kiri);
void UpdateMapWeatherPulseKiri(Unk02061324B *kiri);

struct PulseKiriView {
    /* 00 */ u8 pad_00[0x11];
    /* 11 */ u8 mFastScroll;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mFadeLevel;
    /* 18 */ u8 pad_18[4];
    /* 1c */ u16 mFadeFrames;
    /* 1e */ u16 mFadeFrameCount;
    /* 20 */ s32 mFadeStartLevel;
    /* 24 */ s32 mFadeTargetLevel;
};

class Map;

struct Unk02061324B {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mKiri3Dat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 mFastScroll;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mFadeLevel;
    /* 18 */ u16 mPulseAngle;
    /* 1a */ u16 mPulsePauseTimer;
    /* 1c */ u16 mFadeFrames;
    /* 1e */ u16 mFadeFrameCount;
    /* 20 */ s32 mFadeStartLevel;
    /* 24 */ s32 mFadeTargetLevel;
    /* 28 */ s32 mTexOffsetX;
    /* 2c */ s32 mTexOffsetY;
    /* 30 */ s32 mExtraScrollPerFrame;
};

void FadeOutMapWeatherPulseKiri(PulseKiriView *view, s32 frames);
void FadeInMapWeatherPulseKiri(PulseKiriView *view, s32 frames);

Unk02061324B *ReleaseMapWeatherPulseKiri(Unk02061324B *kiri);
Unk02061324B *InitMapWeatherPulseKiri(Unk02061324B *kiri, Map *map);
void DrawMapWeatherKiri3(Unk0205f2c4C *kiri);

class Unk020519ccC;

struct HeapByteSwap {
    /* 00 */ u8 mSecondByte;
    /* 01 */ u8 mFirstByte;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mHeap;
    /* 08 */ u8 mOldFirstByte;
    /* 09 */ u8 mOldSecondByte;
};

struct KomorebiBeam {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ s16 mWidth;
    /* 06 */ s16 mAlpha;
    /* 08 */ s32 mStartLevel;
    /* 0c */ s32 mFullLevel;
};

void DrawKiriQuad(Map *map, Unk020b63a0 *texture, u32 color, s32 level, s32 maxAlpha, s32 offsetX, s32 offsetY);
void AnimateMapWeatherKiri3(Unk0205f2c4C *kiri);
void UpdateMapWeatherKiri3(Unk0205f2c4C *kiri);
void FadeOutMapWeatherKiri3(Unk0205f2c4C *kiri, s32 frames);
void FadeInMapWeatherKiri3(Unk0205f2c4C *kiri, s32 frames);
Unk0205f2c4C *ReleaseMapWeatherKiri3(Unk0205f2c4C *kiri);
Unk0205f2c4C *InitMapWeatherKiri3(Unk0205f2c4C *kiri, Map *map);
Unk0205f2c4D *InitMapWeatherKiriBlack(Unk0205f2c4D *kiri, Map *map);
void DrawMapWeatherKiri(Unk0205f2c4D *kiri);
void NopMapWeatherKiri(Unk0205f2c4D *kiri);
void ScrollMapWeatherKiri(Unk0205f2c4D *kiri);
Unk0205f2c4D *ReleaseMapWeatherKiri(Unk0205f2c4D *kiri);
Unk0205f2c4E *ReleaseMapWeatherKiriWhite(Unk0205f2c4E *kiri);
Unk0205f2c4E *InitMapWeatherKiriWhite(Unk0205f2c4E *kiri, Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha);
Unk0205f2c4D *InitMapWeatherKiri(Unk0205f2c4D *kiri, Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha);
void DrawMapWeatherKomorebi(Unk0205f2c4B *layer);
void AnimateMapWeatherKomorebi(Unk0205f2c4B *komorebi);
void NopMapWeatherKomorebi(Unk0205f2c4B *komorebi);
Unk0205f2c4B *ReleaseMapWeatherKomorebi(Unk0205f2c4B *komorebi);
Unk0205f2c4B *InitMapWeatherKomorebi(Unk0205f2c4B *komorebi, Map *map);
void LoadWipeTexture(Unk020519ccC *set, Unk020b63a0 *texture, const char *path, s32 format);
void UpdateWipeFileBuffers(Unk020519ccC *set);
u8 *FindOrAddWipeFileBuffer(Unk020519ccC *set, u8 *name, u32 size);

class Unk020519ccC;
class Map;

struct Unk0205f778B {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mWCircleDat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 mFadeToBlack;
    /* 12 */ u16 mFrames;
    /* 14 */ s32 mCenterX;
    /* 18 */ s32 mCenterY;
    /* 1c */ s32 mUnk_1c;
};

struct Unk0205f778C {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mNoiseDat;
    /* 10 */ s32 mRandomSeed;
    /* 14 */ s32 mRandomState;
    /* 18 */ u8 mLoaded;
    /* 19 */ u8 mVisible;
    /* 1a */ s16 mTexOffsetX;
    /* 1c */ s16 mTexOffsetY;
    /* 1e */ u16 mJitterTimer;
    /* 20 */ u16 mStopTimer;
    /* 22 */ u8 pad_22[0x2];
};

struct Unk0205f778D {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mKiriZentaiDat;
    /* 10 */ u8 mVisible;
    /* 11 */ u8 mLoaded;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mCornerTexOffset;
    /* 18 */ s32 mZoomTimer;
};

void SetMapWeatherKiri3(Unk0205f738 *view, s32 shown, s32 frames);
void StopMapWeatherNoise(Unk0205f778C *noise);
void DrawMapWeatherNoise(Unk0205f778C *layer);
void AnimateMapWeatherNoise(Unk0205f778C *noise);
void UpdateMapWeatherNoise(Unk0205f778C *noise);
Unk0205f778C *ReleaseMapWeatherNoise(Unk0205f778C *noise);
Unk0205f778C *InitMapWeatherNoise(Unk0205f778C *noise, Map *map);
void func_0205fbe8(Unk0205f778D *kiri);
void func_0205fbf4(Unk0205f778D *kiri);
void func_0205fbfc(Unk0205f778D *kiri);
void DrawMapWeatherKiriZentai(Unk0205f778D *kiri);
void AnimateMapWeatherKiriZentai(Unk0205f778D *kiri);
void UpdateMapWeatherKiriZentai(Unk0205f778D *kiri);
Unk0205f778D *ReleaseMapWeatherKiriZentai(Unk0205f778D *kiri);
Unk0205f778D *InitMapWeatherKiriZentai(Unk0205f778D *kiri, Map *map);
s32 func_0205ff18(Unk0205f778B *circle);
void StartMapWeatherWCircle(Unk0205f778B *circle);
