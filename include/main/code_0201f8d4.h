#pragma once

#include "types.h"

class ModeFade {
public:
    ModeFade();
    ~ModeFade();
};

void StartSubScreenFadeToWhite(void *mgr, s32 frames);

void StartSubFadeToBlack(void *fade, s32 frames);
void StartMainFadeToBlack(void *fade, s32 frames);

s32 GetMainScreenFadeRemaining(void *fade);

void FadeInSubScreen(void *fade, s32 frames);

struct Unk020b63a0C;
class ModeBase;

extern Unk020b63a0C gFadeIrisTexture;
extern Unk020b63a0C gFadeWipeTexture;

void FadeInMainScreenEx(void *fade, s32 frames, s32 delay);
void SetSubScreenFadeDelay(void *fade, s16 delay);
void SetMainScreenFadeDelay(void *fade, s16 delay);

void FadeInMainScreen(void *fade, s32 frames);

// How a screen fade is drawn: toward black, toward white, a circle around a character, a gradient sweep.
#define SCREEN_FADE_MODE_BLACK 1
#define SCREEN_FADE_MODE_WHITE 2
#define SCREEN_FADE_MODE_IRIS 3
#define SCREEN_FADE_MODE_WIPE 4
// State of a screen fade: in steps the level to 0, out to 0x1000.
#define SCREEN_FADE_IN 1
#define SCREEN_FADE_OUT 2
void SetScreenFadeMode(void *fade, s32 screen, s32 mode);

BOOL IsSubScreenFadedIn(void *fade);
BOOL IsMainScreenFadedIn(void *fade);
BOOL IsSubScreenFadedOut(void *fade);
BOOL IsMainScreenFadedOut(void *fade);
BOOL IsMainScreenFadedIn(void *fade);

#include "main/code_020346f0.h"

struct ScreenFade {
    /* 0x00 */ s32 mMode;
    /* 0x04 */ s32 mState;
    /* 0x08 */ s32 mStartLevel;
    /* 0x0c */ s32 mLevel;
    /* 0x10 */ s16 mFadeFrames;
    /* 0x12 */ s16 mFadeFrameCount;
    /* 0x14 */ s16 mDelayTimer;
};

void UpdateScreenFades(void *fade);

struct Unk020b63a0C;
struct StreamSound;
class UnkStruct_020f18c8;

struct FadeCenter {
    /* 00 */ s32 mCoords[2];
    ~FadeCenter() {}
};

extern const s32 gFadeModeFrameCounts[5];
extern Unk020b63a0C gFadeIrisTexture;

void DrawScreenFades(void *fade);
void DrawWipeFade(void *fade, s32 screen);
void DrawIrisFade(void *fade, s32 screen);
void DrawWhiteFade(void *fade, s32 screen);
void DrawBlackFade(void *fade, s32 screen);
void QueueScreenBrightness(void *fade, s32 screen, s32 brightness);
void SetMapVolumeLimit(void *fade, s32 limit);
void SetVolumeLimit(void *fade, s32 limit);
void UpdateScreenFadesAndVolume(void *fade);
void ApplyFadeVolume(void *fade);
void SetSubVisiblePlanes(void *fade, s32 planes);
s32 GetMainVisiblePlanes(UnkStruct_020f18c8 *fade);
void CombineMainVisiblePlanes(ModeBase *fade, s32 planes);
void SetMainVisiblePlanes(void *fade, s32 planes);
void StartMainScreenWipeFadeOut(void *fade, s32 unused);
void StartMainScreenIrisFadeIn(void *fade, s32 playerIndex, s32 frames);
void StartMainScreenIrisFadeOut(void *fade, s32 playerIndex, s32 frames);

extern Unk020b63a0C gFadeWipeTexture;

extern ScreenFade gScreenFades[2];
extern StreamSound *gStreamSound;
extern u8 gIrisPlayerIndex;
extern u8 gWazaVolumeFollowsFade;
extern u8 data_020f1908;
extern s32 gMainVisiblePlanes;
extern s32 gSubVisiblePlanes;

void StartScreenFade(void *fade, s32 screen, s32 state, s32 frames, s32 delay);

void StartMainScreenFadeToWhite(void *mgr, s32 frames);
