#pragma once

#include "types.h"
#include "Math/random.h"
#include "Weather/map_weather_set.h"
#include "Graphics/texture_vram.h"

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

    /* 04 */ TextureVram mKiri3Dat;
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
void DrawMapWeatherSandstorm(MapWeatherSandstorm *sandstorm);
void AnimateMapWeatherSandstorm(MapWeatherSandstorm *sandstorm);
void UpdateMapWeatherSandstorm(MapWeatherSandstorm *layer);
void DrawMapWeatherKaze(MapWeatherKaze *kaze);
void AnimateMapWeatherKaze(MapWeatherKaze *kaze);
void UpdateMapWeatherKaze(MapWeatherKaze *kaze);
void StopMapWeatherKaze(MapWeatherKaze *kaze, s32 frames);
void StartMapWeatherKaze(MapWeatherKaze *kaze, s32 frames);
void DrawMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);
void AnimateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);
void UpdateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri);

#define KIRI_FAST_SCROLL_MAX 0x4000
struct MapWeatherPulseKiri {
    MapWeatherPulseKiri(Map *map);
    ~MapWeatherPulseKiri();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mKiri3Dat;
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

void DrawMapWeatherKiri3(MapWeatherKiri3 *kiri);

class MapWeatherSet;

#define WIPE_FILE_TIMER_MAX 20
// Texture scroll per frame and the offset at which it wraps.
#define WIPE_SCROLL_PER_FRAME 0x13b
#define WIPE_SCROLL_WRAP 0x80000
struct WipeFileHeapSettings {
    /* 00 */ u8 mAllocFromLow;
    /* 01 */ u8 mAlignment;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HSN::HeapExpBase *mHeap;
    /* 08 */ u8 mSavedAlignment;
    /* 09 */ u8 mSavedAllocFromLow;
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

void DrawKiriQuad(Map *map, TextureVram *texture, u32 color, s32 level, s32 maxAlpha, s32 offsetX, s32 offsetY);
void AnimateMapWeatherKiri3(MapWeatherKiri3 *kiri);
void UpdateMapWeatherKiri3(MapWeatherKiri3 *kiri);
void FadeOutMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames);
void FadeInMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames);
void DrawMapWeatherKiri(MapWeatherKiri *kiri);
void NopMapWeatherKiri(MapWeatherKiri *kiri);
void ScrollMapWeatherKiri(MapWeatherKiri *kiri);
void DrawMapWeatherKomorebi(MapWeatherKomorebi *layer);
void AnimateMapWeatherKomorebi(MapWeatherKomorebi *komorebi);
void NopMapWeatherKomorebi(MapWeatherKomorebi *komorebi);
void LoadWipeTexture(MapWeatherSet *set, TextureVram *texture, const char *path, s32 format);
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
    MapWeatherWCircle(Map *map);
    ~MapWeatherWCircle();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mWCircleDat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 mFadeToBlack;
    /* 12 */ u16 mFrames;
    /* 14 */ CircleCenter mCenter;
    /* 1c */ BOOL mRunning;
};

struct MapWeatherNoise {
    MapWeatherNoise(Map *map);
    ~MapWeatherNoise();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mNoiseDat;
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
    MapWeatherKiriZentai(Map *map);
    ~MapWeatherKiriZentai();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mKiriZentaiDat;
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
void StartMapWeatherKiriZentaiZoom(MapWeatherKiriZentai *kiri);
void HideMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void ShowMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void DrawMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void AnimateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
void UpdateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri);
BOOL IsMapWeatherWCircleWhite(MapWeatherWCircle *circle);
void StartMapWeatherWCircle(MapWeatherWCircle *circle);

void SetMapWeatherKiriBlackLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriBlackVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKiriWhiteLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriWhiteVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKomorebiOffset(MapWeatherLayers *view, s32 offsetX, s32 offsetY);
void SetMapWeatherKomorebiLevel(MapWeatherLayers *view, s32 level);

struct WipeFileBuffer {
    /* 00 */ const char *mName;
    /* 04 */ void *mData;
    /* 08 */ s32 mTimer;
};

class MapWeatherLayers {
public:
    inline MapWeatherLayers(Map *map);
    inline ~MapWeatherLayers();

    /* 0000 */ s32 mFileCount;
    /* 0004 */ WipeFileBuffer mFiles[5];
    /* 0040 */ u8 mUpdateDisabled;
    /* 0041 */ u8 mLayersHidden;
    /* 0042 */ u8 mKiri3On;
    /* 0043 */ u8 mKiriWhiteOn;
    /* 0044 */ u8 mKiriBlackOn;
    /* 0045 */ u8 mPulseKiriOn;
    /* 0046 */ u8 mKazeOn;
    /* 0047 */ u8 mUnk_0047;
    /* 0048 */ u8 mKiriZentaiOn;
    /* 0049 */ u8 pad_0049[0x3];
    /* 004c */ Map *mMap;
    /* 0050 */ MapWeatherKomorebi mKomorebi;
    /* 007c */ MapWeatherKiri3 mKiri3;
    /* 00a8 */ MapWeatherKiri mKiriWhite;
    /* 00e0 */ MapWeatherKiriBlack mKiriBlack;
    /* 0118 */ MapWeatherPulseKiri mPulseKiri;
    /* 014c */ MapWeatherKaze mKaze;
    /* 0208 */ MapWeatherSandstorm mSandstorm;
};

class MapWeatherSet : public MapWeatherLayers {
public:
    MapWeatherSet(Map *map);
    ~MapWeatherSet();

    /* 0244 */ MapWeatherSmokeWhite mWhiteSmoke;
    /* 02a4 */ MapWeatherSmokeWhite mDarkGraySmoke;
    /* 0304 */ MapWeatherSmokeWhite mMagentaSmoke;
    /* 0364 */ MapWeatherSmokeWhite mGraySmoke;
    /* 03c4 */ MapWeatherWCircle mWCircle;
    /* 03e4 */ MapWeatherNoise mNoise;
    /* 0408 */ MapWeatherKiriZentai mKiriZentai;
};
