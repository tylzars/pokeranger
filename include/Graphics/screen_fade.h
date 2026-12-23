#pragma once

#include "types.h"

class ModeFade {
public:
    ModeFade();
    ~ModeFade();
    BOOL IsMainScreenFadedOut();
    BOOL IsSubScreenFadedOut();
    BOOL IsMainScreenFadedIn();
    BOOL IsSubScreenFadedIn();
    void StartScreenFade(s32 screen, s32 state, s32 frames, s32 delay);
    void SetScreenFadeMode(s32 screen, s32 mode);
    void SetMainScreenFadeDelay(s16 delay);
    void SetSubScreenFadeDelay(s16 delay);
    void FadeInMainScreenEx(s32 frames, s32 delay);
    void FadeInMainScreen(s32 frames);
    void FadeInSubScreen(s32 frames);
    BOOL IsMainScreenFadeDone();
    BOOL IsSubScreenFadeDone();
    s32 GetMainScreenFadeRemaining();
    void StartMainFadeToBlack(s32 frames);
    void StartSubFadeToBlack(s32 frames);
    void StartMainScreenFadeToWhite(s32 frames);
    void StartSubScreenFadeToWhite(s32 frames);
    void StartMainScreenIrisFadeOut(s32 playerIndex, s32 frames);
    void StartMainScreenIrisFadeIn(s32 playerIndex, s32 frames);
    void StartMainScreenWipeFadeOut(s32 unused);
    void SetMainVisiblePlanes(s32 planes);
    void CombineMainVisiblePlanes(s32 planes);
    s32 GetMainVisiblePlanes();
    void SetSubVisiblePlanes(s32 planes);
    void UpdateScreenFades();
    void ApplyFadeVolume();
    void UpdateScreenFadesAndVolume();
    void SetVolumeLimit(s32 limit);
    void SetMapVolumeLimit(s32 limit);
    void QueueScreenBrightness(s32 screen, s32 brightness);
    void DrawBlackFade(s32 screen);
    void DrawWhiteFade(s32 screen);
    void DrawIrisFade(s32 screen);
    void DrawWipeFade(s32 screen);
    void DrawScreenFades();
};

class ModeBase;

struct TextureVram;
extern TextureVram gFadeIrisTexture;
extern TextureVram gFadeWipeTexture;

// How a screen fade is drawn: toward black, toward white, a circle around a character, a gradient sweep.
#define SCREEN_FADE_MODE_NONE 0
#define SCREEN_FADE_MODE_BLACK 1
#define SCREEN_FADE_MODE_WHITE 2
#define SCREEN_FADE_MODE_IRIS 3
#define SCREEN_FADE_MODE_WIPE 4
// State of a screen fade: in steps the level to 0, out to 0x1000.
#define SCREEN_FADE_IN 1
#define SCREEN_FADE_OUT 2

#include "Pokemon/states_fly_away_and_circle.h"

struct ScreenFade {
    /* 0x00 */ s32 mMode;
    /* 0x04 */ s32 mState;
    /* 0x08 */ s32 mStartLevel;
    /* 0x0c */ s32 mLevel;
    /* 0x10 */ s16 mFadeFrames;
    /* 0x12 */ s16 mFadeFrameCount;
    /* 0x14 */ s16 mDelayTimer;
};

struct StreamSound;
class ModeMgr;

struct FadeCenter {
    /* 00 */ s32 mCoords[2];
    ~FadeCenter() {}
};

extern const s32 gFadeModeFrameCounts[5];

extern ScreenFade gScreenFades[2];
extern StreamSound *gStreamSound;
extern u8 gIrisPlayerIndex;
extern u8 gWazaVolumeFollowsFade;
extern u8 gStreamSoundVolumeFollowsFade;
extern s32 gMainVisiblePlanes;
extern s32 gSubVisiblePlanes;
