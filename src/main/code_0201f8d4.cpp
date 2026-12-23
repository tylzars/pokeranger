#include "main/code_0201f8d4.h"
#include "main/code_02007558.h"
#include "main/code_02047210.h"
#include "main/code_020b62ac.h"
#include "main/code_0206fd84.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_020b6508.h"
#include "main/code_020621d8.h"
#include "registers.h"
#include "code_020c3de4.h"
#include "code_020bc990.h"
#include "main/code_020148d4.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_020a5c54.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_020a5584.h"
#include "main/code_020b5bec.h"
#include "code_020c1734.h"

ModeFade::ModeFade() {}

ModeFade::~ModeFade() {}

BOOL IsMainScreenFadedOut(void *fade) {
    if (gScreenFades[0].mState == SCREEN_FADE_OUT && gScreenFades[0].mLevel == 0x1000) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsSubScreenFadedOut(void *fade) {
    if (gScreenFades[1].mState == SCREEN_FADE_OUT && gScreenFades[1].mLevel == 0x1000) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsMainScreenFadedIn(void *fade) {
    if (gScreenFades[0].mState == SCREEN_FADE_IN && gScreenFades[0].mLevel == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsSubScreenFadedIn(void *fade) {
    if (gScreenFades[1].mState == SCREEN_FADE_IN && gScreenFades[1].mLevel == 0) {
        return TRUE;
    }
    return FALSE;
}

// A duration of -1 takes the default of the screen's current fade mode. State 1 fades the screen in, 2 fades it out.
void StartScreenFade(void *fade, s32 screen, s32 state, s32 frames, s32 delay) {
    if (frames == -1) {
        frames = gFadeModeFrameCounts[gScreenFades[screen].mMode];
    }
    gScreenFades[screen].mState = state;
    gScreenFades[screen].mStartLevel = gScreenFades[screen].mLevel;
    gScreenFades[screen].mFadeFrames = 0;
    gScreenFades[screen].mFadeFrameCount = frames;
    gScreenFades[screen].mDelayTimer += delay;
    if (frames == 0 && delay == 0) {
        UpdateScreenFades(fade);
    }
}

void SetScreenFadeMode(void *fade, s32 screen, s32 mode) {
    gScreenFades[screen].mMode = mode;
}

void SetMainScreenFadeDelay(void *fade, s16 delay) {
    gScreenFades[0].mDelayTimer = delay;
}

void SetSubScreenFadeDelay(void *fade, s16 delay) {
    gScreenFades[1].mDelayTimer = delay;
}

void FadeInMainScreenEx(void *fade, s32 frames, s32 delay) {
    switch (gScreenFades[0].mMode) {
        case 0:
        case SCREEN_FADE_MODE_BLACK:
        case SCREEN_FADE_MODE_WHITE:
            break;
        case SCREEN_FADE_MODE_IRIS:
            SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_BLACK);
            break;
        case SCREEN_FADE_MODE_WIPE:
            SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_WHITE);
            break;
    }
    StartScreenFade(fade, 0, SCREEN_FADE_IN, frames, delay);
    if (GetVramTextureOffset(&gFadeIrisTexture) != 0) {
        ReleaseTextureVram(&gFadeIrisTexture);
    }
    if (GetVramTextureOffset(&gFadeWipeTexture) != 0) {
        ReleaseTextureVram(&gFadeWipeTexture);
    }
}

void FadeInMainScreen(void *fade, s32 frames) {
    FadeInMainScreenEx(fade, frames, 0);
}

// Fades the sub screen in, keeping its current fade mode.
void FadeInSubScreen(void *fade, s32 frames) {
    switch (gScreenFades[1].mMode) {
        case 0:
        case SCREEN_FADE_MODE_IRIS:
        case SCREEN_FADE_MODE_WIPE:
            break;
        case SCREEN_FADE_MODE_BLACK:
            StartSubFadeToBlack(fade, frames);
            break;
        case SCREEN_FADE_MODE_WHITE:
            StartSubScreenFadeToWhite(fade, frames);
            break;
    }
    StartScreenFade(fade, 1, SCREEN_FADE_IN, frames, 0);
}

BOOL IsMainScreenFadeDone(void *fade) {
    if (gScreenFades[0].mFadeFrames == gScreenFades[0].mFadeFrameCount) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsSubScreenFadeDone(void *fade) {
    if (gScreenFades[1].mFadeFrames == gScreenFades[1].mFadeFrameCount) {
        return TRUE;
    }
    return FALSE;
}

s32 GetMainScreenFadeRemaining(void *fade) {
    if (IsMainScreenFadeDone(fade) != FALSE) {
        return 0;
    }
    return gScreenFades[0].mFadeFrameCount - gScreenFades[0].mFadeFrames;
}

void StartMainFadeToBlack(void *fade, s32 frames) {
    SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_BLACK);
    StartScreenFade(fade, 0, SCREEN_FADE_OUT, frames, 0);
}

void StartSubFadeToBlack(void *fade, s32 frames) {
    SetScreenFadeMode(fade, 1, SCREEN_FADE_MODE_BLACK);
    StartScreenFade(fade, 1, SCREEN_FADE_OUT, frames, 0);
}

void StartMainScreenFadeToWhite(void *mgr, s32 frames) {
    SetScreenFadeMode(mgr, 0, SCREEN_FADE_MODE_WHITE);
    StartScreenFade(mgr, 0, SCREEN_FADE_OUT, frames, 0);
}

void StartSubScreenFadeToWhite(void *mgr, s32 frames) {
    SetScreenFadeMode(mgr, 1, 2);
    StartScreenFade(mgr, 1, 2, frames, 0);
}

void StartMainScreenIrisFadeOut(void *fade, s32 playerIndex, s32 frames) {
    SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_IRIS);
    StartScreenFade(fade, 0, SCREEN_FADE_OUT, frames, 0);
    gIrisPlayerIndex = playerIndex;
}

void StartMainScreenIrisFadeIn(void *fade, s32 playerIndex, s32 frames) {
    SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_IRIS);
    StartScreenFade(fade, 0, SCREEN_FADE_IN, frames, 0);
    gIrisPlayerIndex = playerIndex;
}

void StartMainScreenWipeFadeOut(void *fade, s32 unused) {
    SetScreenFadeMode(fade, 0, SCREEN_FADE_MODE_WIPE);
    StartScreenFade(fade, 0, SCREEN_FADE_OUT, 90, 0);
}

void SetMainVisiblePlanes(void *fade, s32 planes) {
    gMainVisiblePlanes = planes;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, gMainVisiblePlanes);
}

void CombineMainVisiblePlanes(ModeBase *fade, s32 planes) {
    gMainVisiblePlanes |= planes;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, gMainVisiblePlanes);
}

s32 GetMainVisiblePlanes(ModeMgr *fade) {
    return gMainVisiblePlanes;
}

void SetSubVisiblePlanes(void *fade, s32 planes) {
    gSubVisiblePlanes = planes;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_VISIBLE_PLANES, planes);
}

// Steps the fade of each screen once a frame, after its delay has run out.
void UpdateScreenFades(void *unused) {
    s32 i;
    s32 levelZero;
    s32 levelMin;
    s32 goal;
    s32 value;
    s32 start;
    ScreenFade *fade;

    levelZero = 0;
    levelMin = 0;
    for (i = 0; i < 2; i++) {
        fade = &gScreenFades[i];
        if (fade->mState == SCREEN_FADE_IN) {
            goal = levelZero;
        } else if (fade->mState == SCREEN_FADE_OUT) {
            goal = 0x1000;
        } else {
            continue;
        }
        if (fade->mDelayTimer > 0) {
            fade->mDelayTimer--;
        } else {
            fade->mFadeFrames++;
        }
        value = fade->mFadeFrameCount;
        if (fade->mFadeFrames < value) {
            start = fade->mStartLevel;
            value = start + fade->mFadeFrames * ((goal - start) / value);
            if (value < 0) {
                value = levelMin;
            } else if (value > 0x1000) {
                value = 0x1000;
            }
            fade->mLevel = value;
        } else {
            fade->mFadeFrames = value;
            fade->mLevel = goal;
        }
    }
}

inline Unk020b63a0C::Unk020b63a0C() {
    ConstructTextureVram(this);
}

s32 gSubVisiblePlanes;
s32 gMainVisiblePlanes;
u8 gIrisPlayerIndex;
static s16 gMapVolumeLimit = 0x7f;
const s32 gFadeModeFrameCounts[5] = {1, 60, 60, 30, 30};
u8 gStreamSoundVolumeFollowsFade;
u8 gWazaVolumeFollowsFade;
static s16 gVolumeLimit = 0x7f;
static const u32 gFadeWipeTexels[16] = {
    0xf8f8f8f8, 0xf8f8f8f8, 0xf9f9f9f8, 0xf9f9f9f9, 0xfafaf9f8, 0xfafafafa, 0xfbfaf9f8, 0xfbfbfbfb,
    0xfbfaf9f8, 0xfcfcfcfc, 0xfbfaf9f8, 0xfdfdfdfc, 0xfbfaf9f8, 0xfefefdfc, 0xfbfaf9f8, 0xfffefdfc,
};
static const u16 gFadeWipePalette[8] = {0, 0x1ce7, 0x2d6b, 0x3def, 0x4e73, 0x5ef7, 0x6f7b, 0x7fff};
static const u16 gFadeIrisPalette[2] = {0, 0};
static s32 gScreenBrightness[2];
ScreenFade gScreenFades[2];
static const u32 gFadeIrisTexels[256] = {
    0,          0,          0,          0,          0,          0,          0,          0xf8000000, 0,
    0,          0,          0,          0,          0,          0,          0xf8000000, 0,          0,
    0,          0,          0,          0,          0,          0xf8180000, 0,          0,          0,
    0,          0,          0,          0,          0xf8300000, 0,          0,          0,          0,
    0,          0,          0,          0xf8500000, 0,          0,          0,          0,          0,
    0,          0,          0xf8780000, 0,          0,          0,          0,          0,          0,
    0,          0xf8a00000, 0,          0,          0,          0,          0,          0,          0,
    0xf8c80000, 0,          0,          0,          0,          0,          0,          0,          0xf8e81800,
    0,          0,          0,          0,          0,          0,          0,          0xf8f86800, 0,
    0,          0,          0,          0,          0,          0,          0xf8f8a800, 0,          0,
    0,          0,          0,          0,          0,          0xf8f8e018, 0,          0,          0,
    0,          0,          0,          0,          0xf8f8f878, 0,          0,          0,          0,
    0,          0,          0,          0xf8f8f8c8, 0,          0,          0,          0,          0,
    0,          0x68000000, 0xf8f8f8f8, 0,          0,          0,          0,          0,          0,
    0xc8000000, 0xf8f8f8f8, 0,          0,          0,          0,          0,          0,          0xf8800000,
    0xf8f8f8f8, 0,          0,          0,          0,          0,          0,          0xf8e03800, 0xf8f8f8f8,
    0,          0,          0,          0,          0,          0,          0xf8f8b000, 0xf8f8f8f8, 0,
    0,          0,          0,          0,          0,          0xf8f8f890, 0xf8f8f8f8, 0,          0,
    0,          0,          0,          0x70000000, 0xf8f8f8f0, 0xf8f8f8f8, 0,          0,          0,
    0,          0,          0xe0600000, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,
    0,          0xf8e06000, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0,
    0xf8f8e070, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0x90000000, 0xf8f8f8f0,
    0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0xf8b83800, 0xf8f8f8f8, 0xf8f8f8f8,
    0xf8f8f8f8, 0,          0,          0,          0,          0xf8f8e080, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
    0,          0,          0,          0xc8680000, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0,
    0,          0x18000000, 0xf8f8c878, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,
    0xe0a86018, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0x30100000, 0xc8a07850, 0xf8f8f8e8,
    0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
    0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
};
Unk020b63a0C gFadeIrisTexture;
Unk020b63a0C gFadeWipeTexture;

void ApplyFadeVolume(void *fade) {
    s32 volume;
    volume = ((0x1000 - gScreenFades[0].mLevel) * 0x7f) >> 12;
    if (volume > gVolumeLimit) {
        volume = gVolumeLimit;
    }
    if (volume > gMapVolumeLimit) {
        volume = gMapVolumeLimit;
    }
    if (volume > 0x7f) {
        volume = 0x7f;
    } else if (volume < 0) {
        volume = 0;
    }
    if (gWazaVolumeFollowsFade != 0) {
        if (volume != gWazaSound->mVolume) {
            SetWazaVolume(gWazaSound, volume);
        }
    }
    if (gStreamSoundVolumeFollowsFade != 0) {
        if (volume != gStreamSound->mVolume) {
            SetStreamVolume(gStreamSound, volume);
        }
    }
}

void UpdateScreenFadesAndVolume(void *fade) {
    UpdateScreenFades(fade);
    ApplyFadeVolume(fade);
}

void SetVolumeLimit(void *fade, s32 limit) {
    if (limit > 0x7f) {
        limit = 0x7f;
    } else if (limit < 0) {
        limit = 0;
    }
    gVolumeLimit = limit;
}

void SetMapVolumeLimit(void *fade, s32 limit) {
    if (limit > 0x7f) {
        limit = 0x7f;
    } else if (limit < 0) {
        limit = 0;
    }
    gMapVolumeLimit = limit;
}

void QueueScreenBrightness(void *fade, s32 screen, s32 brightness) {
    if (brightness != gScreenBrightness[screen]) {
        if (screen == 0) {
            QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_BRIGHTNESS, brightness);
        } else {
            QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_BRIGHTNESS, brightness);
        }
        gScreenBrightness[screen] = brightness;
    }
}

void DrawBlackFade(void *fade, s32 screen) {
    QueueScreenBrightness(fade, screen, -(gScreenFades[screen].mLevel << 4) >> 12);
}

void DrawWhiteFade(void *fade, s32 screen) {
    QueueScreenBrightness(fade, screen, (gScreenFades[screen].mLevel << 4) >> 12);
}

// Draws the iris fade around the player: its texture is scaled by the fade level.
void DrawIrisFade(void *fade, s32 screen) {
    FadeCenter center;
    FadeCenter chosenCenter;
    FadeCenter screenPosCopy;
    FadeCenter screenPos;
    s32 level;
    s32 x;
    s32 y;
    u32 texExtent;
    u32 texCorner;
    u32 rightX;
    u32 leftX;
    u32 centerY;
    u32 leftCenter;
    u32 centerX;
    u32 middle;
    u32 texture;
    u32 palette;
    u32 topY;
    u32 topCenter;
    u32 bottomY;
    Vec3 *playerPos;
    Player *player;
    Map *map;
    if (screen == 0) {
        level = gScreenFades[screen].mLevel;
        if (level > 0 && level < 0x1000) {
            if (GetVramTextureOffset(&gFadeIrisTexture) == 0) {
                UploadVramTexture(&gFadeIrisTexture, 6, gFadeIrisTexels, 0x400, 0, 0);
                UploadVramPalette(&gFadeIrisTexture, gFadeIrisPalette, 4);
            }
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = 0x7fff;
            reg_G3_DIF_AMB = 0x7fffffff;
            reg_G3_SPE_EMI = 0x7fff7fff;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            texture = GetVramTextureOffset(&gFadeIrisTexture);
            palette = GetVramPaletteOffset(&gFadeIrisTexture);
            reg_G3_POLYGON_ATTR = 0x161f0080;
            reg_G3_TEXIMAGE_PARAM = (texture >> 3) | 0x59200000;
            reg_G3_TEXPLTT_BASE = palette >> 4;
            // Centre on the player's screen position, or mid screen without one.
            chosenCenter.mCoords[0] = 0x80;
            chosenCenter.mCoords[1] = 0x60;
            player = GetPlayerCharacter(&gGameData->mParties[gIrisPlayerIndex]);
            if (player != NULL) {
                map = player->mAccessMap;
                if (map != NULL) {
                    playerPos = player->GetPosition();
                    x = ((playerPos->z - map->mLookAtInMap.z - map->mOrigin.z) >> 9) -
                        ((playerPos->y - map->mLookAtInMap.y - map->mOrigin.y) >> 9);
                    y = ((playerPos->x - map->mLookAtInMap.x - map->mOrigin.x) >> 9) + 0x80;
                    x += 0x60;
                    screenPos.mCoords[0] = y;
                    screenPos.mCoords[1] = x;
                    screenPosCopy = screenPos;
                    chosenCenter = screenPosCopy;
                    chosenCenter.mCoords[1] -= 10;
                }
            }
            center = chosenCenter;
            x = ((center.mCoords[0] - 0x80) << 21) >> 16;
            y = ((-(center.mCoords[1] - 0x60)) << 21) >> 16;
            reg_G3_BEGIN_VTXS = 1;
            texExtent = (u16) ((level * 0x300) << 8 >> 16);
            texCorner = texExtent | (texExtent << 16);
            reg_G3_TEXCOORD = texCorner;
            rightX = (u16) (s16) (x + 0x2d00);
            leftX = (u16) (s16) (x - 0x2d00);
            reg_G3_VTX_16 = leftX | (rightX << 16);
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texExtent;
            centerY = (u16) y << 16;
            leftCenter = leftX | centerY;
            reg_G3_VTX_XY = leftCenter;
            reg_G3_TEXCOORD = 0;
            centerX = (u16) x;
            middle = centerX | centerY;
            reg_G3_VTX_XY = middle;
            reg_G3_TEXCOORD = texExtent << 16;
            topY = (u16) (s16) (y + 0x2d00) << 16;
            topCenter = centerX | topY;
            reg_G3_VTX_XY = topCenter;
            reg_G3_TEXCOORD = texExtent;
            reg_G3_VTX_16 = leftCenter;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texCorner;
            bottomY = (u16) (s16) (y - 0x2d00) << 16;
            reg_G3_VTX_XY = leftX | bottomY;
            reg_G3_TEXCOORD = texExtent << 16;
            reg_G3_VTX_XY = centerX | bottomY;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = middle;
            reg_G3_TEXCOORD = texExtent << 16;
            reg_G3_VTX_16 = topCenter;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = middle;
            reg_G3_TEXCOORD = texExtent;
            reg_G3_VTX_XY = rightX | centerY;
            reg_G3_TEXCOORD = texCorner;
            reg_G3_VTX_XY = rightX | topY;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_16 = middle;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texExtent << 16;
            reg_G3_VTX_XY = centerX | bottomY;
            reg_G3_TEXCOORD = texCorner;
            reg_G3_VTX_XY = rightX | bottomY;
            reg_G3_TEXCOORD = texExtent;
            reg_G3_VTX_XY = rightX | centerY;
            reg_G3_END_VTXS = 0;
        } else {
            if (GetVramTextureOffset(&gFadeIrisTexture) != 0) {
                ReleaseTextureVram(&gFadeIrisTexture);
            }
        }
        // At high fade levels the whole screen is darkened to black as well.
        if (level < 0xe00) {
            QueueScreenBrightness(fade, screen, 0);
        } else if (level < 0xf00) {
            QueueScreenBrightness(fade, screen, -(DivideFixed(level - 0xe00, 0x100) << 4) >> 12);
        } else {
            QueueScreenBrightness(fade, screen, -16);
        }
    }
}

// Draws the wipe fade: darken to black, sweep a texture across the screen, then end on white.
void DrawWipeFade(void *fade, s32 screen) {
    s32 frames;
    s32 progress;
    s32 texEnd;
    s32 texStart;
    u32 palette;
    u32 texture;
    u32 texLow;
    u32 texHigh;
    u32 texLowLow;
    u32 texLowHigh;
    u32 texHighLow;
    u32 texHighHigh;
    if (screen == 0) {
        frames = gScreenFades[screen].mFadeFrames;
        if (frames < 60) {
            QueueScreenBrightness(fade, screen, (frames * -0x440) >> 12);
        } else if (frames < 75) {
            progress = ((frames - 60) << 12) / 15;
            if (GetVramTextureOffset(&gFadeWipeTexture) == 0) {
                UploadVramTexture(&gFadeWipeTexture, 6, gFadeWipeTexels, 0x40, 0, 0);
                UploadVramPalette(&gFadeWipeTexture, gFadeWipePalette, 0x10);
            }
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = 0x7fff;
            reg_G3_DIF_AMB = 0x7fffffff;
            reg_G3_SPE_EMI = 0x7fff7fff;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            texture = GetVramTextureOffset(&gFadeWipeTexture);
            palette = GetVramPaletteOffset(&gFadeWipeTexture);
            reg_G3_POLYGON_ATTR = 0x161f0080;
            reg_G3_TEXIMAGE_PARAM = (texture >> 3) | 0x58000000;
            reg_G3_TEXPLTT_BASE = palette >> 4;
            texEnd = (progress << 5) + 0x8000;
            reg_G3_BEGIN_VTXS = 1;
            texStart = texEnd - 0x18000;
            texLow = (u16) (texStart << 8 >> 16);
            texLowLow = texLow | (texLow << 16);
            reg_G3_TEXCOORD = texLowLow;
            reg_G3_VTX_16 = 0x0c00f000;
            reg_G3_VTX_16 = 0;
            texHigh = (u16) (texEnd << 8 >> 16);
            texLowHigh = texLow | (texHigh << 16);
            reg_G3_TEXCOORD = texLowHigh;
            reg_G3_VTX_XY = 0xf000;
            texHighHigh = texHigh | (texHigh << 16);
            reg_G3_TEXCOORD = texHighHigh;
            reg_G3_VTX_XY = 0;
            texHighLow = texHigh | (texLow << 16);
            reg_G3_TEXCOORD = texHighLow;
            reg_G3_VTX_XY = 0x0c000000;
            reg_G3_TEXCOORD = texLowHigh;
            reg_G3_VTX_16 = 0xf000;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texLowLow;
            reg_G3_VTX_XY = 0xf400f000;
            reg_G3_TEXCOORD = texHighLow;
            reg_G3_VTX_XY = 0xf4000000;
            reg_G3_TEXCOORD = texHighHigh;
            reg_G3_VTX_XY = 0;
            reg_G3_TEXCOORD = texHighLow;
            reg_G3_VTX_16 = 0x0c000000;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texHighHigh;
            reg_G3_VTX_XY = 0;
            reg_G3_TEXCOORD = texLowHigh;
            reg_G3_VTX_XY = 0x1000;
            reg_G3_TEXCOORD = texLowLow;
            reg_G3_VTX_XY = 0x0c001000;
            reg_G3_TEXCOORD = texHighHigh;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = texHighLow;
            reg_G3_VTX_XY = 0xf4000000;
            reg_G3_TEXCOORD = texLowLow;
            reg_G3_VTX_XY = 0xf4001000;
            reg_G3_TEXCOORD = texLowHigh;
            reg_G3_VTX_XY = 0x1000;
            reg_G3_END_VTXS = 0;
            QueueScreenBrightness(fade, screen, 0);
        } else {
            QueueScreenBrightness(fade, screen, 16);
            if (GetVramTextureOffset(&gFadeWipeTexture) != 0) {
                ReleaseTextureVram(&gFadeWipeTexture);
            }
        }
    }
}

void DrawScreenFades(void *fade) {
    s32 i;
    for (i = 0; i < 2; i++) {
        switch (gScreenFades[i].mMode) {
            case SCREEN_FADE_MODE_BLACK:
                DrawBlackFade(fade, i);
                break;
            case SCREEN_FADE_MODE_WHITE:
                DrawWhiteFade(fade, i);
                break;
            case SCREEN_FADE_MODE_IRIS:
                DrawIrisFade(fade, i);
                break;
            case SCREEN_FADE_MODE_WIPE:
                DrawWipeFade(fade, i);
                break;
        }
    }
}
