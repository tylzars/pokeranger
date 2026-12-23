#pragma once

#include "types.h"
#include "main/code_020b2bfc.h"
#include "main/code_0205f2c4.h"
#include "main/code_020b62ac.h"

namespace HSN {
class HeapExpBase;
}
class MapWeatherLayers;
// Fade length used when a caller passes -1.
#define MAP_WEATHER_DEFAULT_FADE_FRAMES 0x78
struct MapWeatherKaze;
struct MapWeatherSandstorm;
struct MapWeatherWCircle;
struct MapWeatherPulseKiri;
class Map;

// Distances from the view point between which a placed smoke fades, and its largest change per call.
#define SMOKE_NEAR_DISTANCE 0x10000
#define SMOKE_FAR_DISTANCE 0x20000
#define SMOKE_PROXIMITY_CHANGE_MAX 68
class MapWeatherSmoke {
public:
    MapWeatherSmoke(Map *map);
    virtual ~MapWeatherSmoke();
    virtual void Update();
    virtual void Animate();
    virtual void Draw();
    virtual void StartFadeIn(s32 frames);
    virtual void StartFadeOut(s32 frames);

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
    MapWeatherSmokeWhite(Map *map, s32 color);
    virtual ~MapWeatherSmokeWhite();
    virtual void Update();

    /* 4c */ s32 mHoldTimer;
    /* 50 */ Vec3 mPosition;
    /* 5c */ u8 pad_5c[0x4];
};

void DrawMapWeatherWCircle(MapWeatherWCircle *circle);
void SetupWCircleDraw(MapWeatherWCircle *circle, s32 color);
void NopMapWeatherWCircle(MapWeatherWCircle *circle);
void UpdateMapWeatherWCircle(MapWeatherWCircle *circle);
MapWeatherWCircle *ReleaseMapWeatherWCircle(MapWeatherWCircle *circle);
MapWeatherWCircle *InitMapWeatherWCircle(MapWeatherWCircle *circle, Map *map);
void DrawMapWeatherSandstorm(MapWeatherSandstorm *sandstorm);
void AnimateMapWeatherSandstorm(MapWeatherSandstorm *sandstorm);
void UpdateMapWeatherSandstorm(MapWeatherSandstorm *layer);
MapWeatherSandstorm *ReleaseMapWeatherSandstorm(MapWeatherSandstorm *sandstorm);
MapWeatherSandstorm *InitMapWeatherSandstorm(MapWeatherSandstorm *sandstorm, Map *map);
void DrawMapWeatherKaze(MapWeatherKaze *kaze);
void AnimateMapWeatherKaze(MapWeatherKaze *kaze);
void UpdateMapWeatherKaze(MapWeatherKaze *kaze);
void StopMapWeatherKaze(MapWeatherKaze *kaze, s32 frames);
void StartMapWeatherKaze(MapWeatherKaze *kaze, s32 frames);
MapWeatherKaze *ReleaseMapWeatherKaze(MapWeatherKaze *kaze);
MapWeatherKaze *InitMapWeatherKaze(MapWeatherKaze *kaze, Map *map);
void DrawMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);
void AnimateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);
void UpdateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);

#define KIRI_FAST_SCROLL_MAX 0x4000
struct MapWeatherPulseKiri {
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

void FadeOutMapWeatherPulseKiri(MapWeatherPulseKiri *view, s32 frames);
void FadeInMapWeatherPulseKiri(MapWeatherPulseKiri *view, s32 frames);

MapWeatherPulseKiri *ReleaseMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);
MapWeatherPulseKiri *InitMapWeatherPulseKiri(MapWeatherPulseKiri *kiri, Map *map);
void DrawMapWeatherKiri3(MapWeatherKiri3 *kiri);

class MapWeatherSet;

#define WIPE_FILE_TIMER_MAX 20
// Texture scroll per frame and the offset at which it wraps.
#define WIPE_SCROLL_PER_FRAME 0x13b
#define WIPE_SCROLL_WRAP 0x80000
struct HeapByteSwap {
    /* 00 */ u8 mSecondByte;
    /* 01 */ u8 mFirstByte;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HSN::HeapExpBase *mHeap;
    /* 08 */ u8 mOldFirstByte;
    /* 09 */ u8 mOldSecondByte;
};

#define KOMOREBI_BEAM_COUNT 6u
struct KomorebiBeam {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ s16 mWidth;
    /* 06 */ s16 mAlpha;
    /* 08 */ s32 mStartLevel;
    /* 0c */ s32 mFullLevel;
};

void DrawKiriQuad(Map *map, Unk020b63a0 *texture, u32 color, s32 level, s32 maxAlpha, s32 offsetX, s32 offsetY);
void AnimateMapWeatherKiri3(MapWeatherKiri3 *kiri);
void UpdateMapWeatherKiri3(MapWeatherKiri3 *kiri);
void FadeOutMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames);
void FadeInMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames);
MapWeatherKiri3 *ReleaseMapWeatherKiri3(MapWeatherKiri3 *kiri);
MapWeatherKiri3 *InitMapWeatherKiri3(MapWeatherKiri3 *kiri, Map *map);
MapWeatherKiri *InitMapWeatherKiriBlack(MapWeatherKiri *kiri, Map *map);
void DrawMapWeatherKiri(MapWeatherKiri *kiri);
void NopMapWeatherKiri(MapWeatherKiri *kiri);
void ScrollMapWeatherKiri(MapWeatherKiri *kiri);
MapWeatherKiri *ReleaseMapWeatherKiri(MapWeatherKiri *kiri);
MapWeatherKiriWhite *ReleaseMapWeatherKiriWhite(MapWeatherKiriWhite *kiri);
MapWeatherKiriWhite *InitMapWeatherKiriWhite(MapWeatherKiriWhite *kiri, Map *map, s32 color, s32 kiriAlpha,
                                             s32 zentaiAlpha);
MapWeatherKiri *InitMapWeatherKiri(MapWeatherKiri *kiri, Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha);
void DrawMapWeatherKomorebi(MapWeatherKomorebi *layer);
void AnimateMapWeatherKomorebi(MapWeatherKomorebi *komorebi);
void NopMapWeatherKomorebi(MapWeatherKomorebi *komorebi);
MapWeatherKomorebi *ReleaseMapWeatherKomorebi(MapWeatherKomorebi *komorebi);
MapWeatherKomorebi *InitMapWeatherKomorebi(MapWeatherKomorebi *komorebi, Map *map);
void LoadWipeTexture(MapWeatherSet *set, Unk020b63a0 *texture, const char *path, s32 format);
void UpdateWipeFileBuffers(MapWeatherSet *set);
void *FindOrAddWipeFileBuffer(MapWeatherSet *set, const char *name, u32 size);

struct CircleCenter {
    s32 x;
    s32 y;
};

// Frames of the circle wipe at which its phases change.
#define WCIRCLE_WHITE_FRAME 30
#define WCIRCLE_WHITE_FADE_FRAME 50
#define WCIRCLE_WHITE_END_FRAME 80
#define WCIRCLE_BLACK_PEAK_FRAME 90
#define WCIRCLE_BLACK_END_FRAME 700
struct MapWeatherWCircle {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mWCircleDat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 mFadeToBlack;
    /* 12 */ u16 mFrames;
    /* 14 */ CircleCenter mCenter;
    /* 1c */ BOOL mRunning;
};

struct MapWeatherNoise {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mNoiseDat;
    /* 10 */ RandomState mRandom;
    /* 18 */ u8 mLoaded;
    /* 19 */ u8 mVisible;
    /* 1a */ s16 mTexOffsetX;
    /* 1c */ s16 mTexOffsetY;
    /* 1e */ u16 mJitterTimer;
    /* 20 */ u16 mStopTimer;
    /* 22 */ u8 pad_22[0x2];
};

#define KIRI_ZENTAI_ZOOM_FRAME_COUNT 0x708
#define KIRI_ZENTAI_REST_CORNER 0x40000
#define KIRI_ZENTAI_ZOOM_CORNER 0x100000
#define KIRI_ZENTAI_CORNER_PER_FRAME 0x4000
struct MapWeatherKiriZentai {
    /* 00 */ Map *mMap;
    /* 04 */ Unk020b63a0 mKiriZentaiDat;
    /* 10 */ u8 mVisible;
    /* 11 */ u8 mLoaded;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mCornerTexOffset;
    /* 18 */ s32 mZoomTimer;
};

void SetMapWeatherKiri3(MapWeatherLayers *view, BOOL shown, s32 frames);
void StopMapWeatherNoise(MapWeatherNoise *noise);
void DrawMapWeatherNoise(MapWeatherNoise *layer);
void AnimateMapWeatherNoise(MapWeatherNoise *noise);
void UpdateMapWeatherNoise(MapWeatherNoise *noise);
MapWeatherNoise *ReleaseMapWeatherNoise(MapWeatherNoise *noise);
MapWeatherNoise *InitMapWeatherNoise(MapWeatherNoise *noise, Map *map);
void StartMapWeatherKiriZentaiZoom(MapWeatherKiriZentai *kiri);
void HideMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void ShowMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void DrawMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void AnimateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void UpdateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
MapWeatherKiriZentai *ReleaseMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
MapWeatherKiriZentai *InitMapWeatherKiriZentai(MapWeatherKiriZentai *kiri, Map *map);
s32 IsMapWeatherWCircleWhite(MapWeatherWCircle *circle);
void StartMapWeatherWCircle(MapWeatherWCircle *circle);
