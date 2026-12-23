#pragma once

#include "types.h"
#include "Graphics/screen_point.h"
#include "Math/random.h"
#include "Graphics/texture_vram.h"
#include "Math/vec3_clear.h"

// Fade state of the kaze and sandstorm layers.
#define MAP_WEATHER_FADE_OFF 0
#define MAP_WEATHER_FADE_IN 1
#define MAP_WEATHER_FADE_ON 2
#define MAP_WEATHER_FADE_OUT 3

struct ScrollPathSet;
class MapWeatherSet;
class Map;

// One beam: its frame count, texture shift and current alpha (12 fraction bits).
struct KomorebiBeamState {
    /* 00 */ s32 mJitterFrames;
    /* 04 */ s32 mTexOffsetX;
    /* 08 */ s32 mAlpha;
};

struct MapWeatherKomorebi {
    MapWeatherKomorebi(Map *map);
    ~MapWeatherKomorebi();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mKomorebiDat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ s32 mLevel;
    /* 18 */ s32 mOffsetX;
    /* 1c */ s32 mOffsetY;
    /* 20 */ KomorebiBeamState *mBeamStates;
    /* 24 */ RandomState mRandom;
};

struct MapWeatherKiri3 {
    MapWeatherKiri3(Map *map);
    ~MapWeatherKiri3();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mKiri3Dat;
    /* 10 */ u8 mLoaded;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ s32 mFadeLevel;
    /* 18 */ u16 mFadeFrames;
    /* 1a */ u16 mFadeFrameCount;
    /* 1c */ s32 mFadeStartLevel;
    /* 20 */ s32 mFadeTargetLevel;
    /* 24 */ s32 mTexOffsetX;
    /* 28 */ s32 mTexOffsetY;
};

struct MapWeatherKiri {
    MapWeatherKiri(Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha);
    ~MapWeatherKiri();

    /* 00 */ Map *mMap;
    /* 04 */ TextureVram mKiri3Dat;
    /* 10 */ TextureVram mKiriZentaiDat;
    /* 1c */ u8 mLoaded;
    /* 1d */ u8 mVisible;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ s32 mKiri3Alpha;
    /* 24 */ s32 mKiriZentaiAlpha;
    /* 28 */ s32 mLevel;
    /* 2c */ s32 mTexOffsetX;
    /* 30 */ s32 mTexOffsetY;
    /* 34 */ u16 mColor;
    /* 36 */ u8 pad_36[0x2];
};

struct MapWeatherKiriBlack : public MapWeatherKiri {
    MapWeatherKiriBlack(Map *map);
};

struct WindStreak {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ s32 mTravel;
    /* 08 */ s32 mTravelPerFrame;
};

#define KAZE_STREAK_COUNT 10
struct MapWeatherKaze {
    MapWeatherKaze(Map *map);
    ~MapWeatherKaze();

    /* 00 */ Map *mMap;
    /* 04 */ u8 mLoaded;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mState;
    /* 0c */ s32 mAngle;
    /* 10 */ s32 mSin;
    /* 14 */ s32 mCos;
    /* 18 */ s32 mBackScroll;
    /* 1c */ u16 mFadeFrames;
    /* 1e */ u16 mFadeFrameCount;
    /* 20 */ u16 mStrength;
    /* 22 */ u8 pad_22[0x2];
    /* 24 */ RandomState mRandom;
    /* 2c */ WindStreak mStreaks[KAZE_STREAK_COUNT];
    /* a4 */ TextureVram mKaze4Dat;
    /* b0 */ TextureVram mKazeBgDat;
};

struct MapWeatherSandstorm {
    MapWeatherSandstorm(Map *map);
    ~MapWeatherSandstorm();

    /* 00 */ Map *mMap;
    /* 04 */ u8 mLoaded;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mState;
    /* 0c */ s32 mScrollScale;
    /* 10 */ s32 mAngle;
    /* 14 */ s32 mSin;
    /* 18 */ s32 mCos;
    /* 1c */ s32 mScroll;
    /* 20 */ u16 mFadeFrames;
    /* 22 */ u16 mFadeFrameCount;
    /* 24 */ u16 mStrength;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ RandomState mRandom;
    /* 30 */ TextureVram mSandstormDat;
};

struct MapWeatherWCircle;
struct MapWeatherNoise;
struct MapWeatherKiriZentai;

ScrollPathSet *GetScrollPathSet();
void DrawMapWeather(MapWeatherSet *set);
void AnimateMapWeather(MapWeatherSet *set);
void UpdateMapWeather(MapWeatherSet *set);
void StartMapWeatherWCircleAt(MapWeatherSet *set, ScreenPoint *point);

class Map;
class MapWeatherSet;

void StartGraySmoke(MapWeatherSet *view, Vec3 *position);
void StartMagentaSmoke(MapWeatherSet *view, Vec3 *position);
void StartDarkGraySmoke(MapWeatherSet *view, Vec3 *position);
void StartWhiteSmoke(MapWeatherSet *view, Vec3 *position);

class MapWeatherSet;

void SetMapWeatherKaze(MapWeatherSet *set, BOOL shown, s32 frames);

#include "Weather/map_weather_layers.h"

class MapWeatherLayers;

void SetMapWeatherPulseKiri(MapWeatherLayers *view, BOOL shown, s32 frames);
