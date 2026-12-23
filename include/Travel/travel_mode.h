#pragma once

#include "types.h"
#include "File/data_file_cache_class.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Sound/fgm_handle_class.h"
#define TRAVEL_FADE_IN_FRAME 90
// the spark appears, with its sound
#define TRAVEL_SPARK_FRAME 150
// the spark leaves; the logo and the shine fade in 120 frames later
#define TRAVEL_LOGO_FRAME 0x10e
// the player crosses the screen
#define TRAVEL_PLAYER_FRAME 0x3a2
// the spark comes back
#define TRAVEL_SPARK_RETURN_FRAME 0x492
#define TRAVEL_FADE_OUT_FRAME 0x582
#define TRAVEL_END_FRAME 0x5be
#define TRAVEL_FADE_FRAMES 60

void ModeTravelVBlank();

// Next free texture and palette VRAM offsets of the billboards
struct TravelTitleVramOffsets {
    TravelTitleVramOffsets();
    ~TravelTitleVramOffsets();

    /* 00 */ s32 mNextTexOffset;
    /* 04 */ s32 mNextPlttOffset;
};

enum TravelTitleTexFormat {
    TRAVEL_TITLE_TEX_FORMAT_0,
    TRAVEL_TITLE_TEX_FORMAT_1,
    TRAVEL_TITLE_TEX_FORMAT_2,
    TRAVEL_TITLE_TEX_FORMAT_3,
    TRAVEL_TITLE_TEX_FORMAT_4,
    TRAVEL_TITLE_TEX_FORMAT_5,
    TRAVEL_TITLE_TEX_FORMAT_6,
    TRAVEL_TITLE_TEX_FORMAT_7
};

// A textured quad whose texels, and palette if it has one, are in VRAM
class TravelTitleBillboard {
public:
    void SetTexture(u32 field29, u32 lowWrapBits, u32 highWrapBits);
    void Draw(s32 x, s32 y, s32 z);

    /* 00 */ TravelTitleTexFormat mFormat;
    /* 04 */ u32 mWidth;
    /* 08 */ u32 mHeight;
    /* 0c */ u32 mTexOffset;
    /* 10 */ u32 mPlttOffset;
};

// Billboard loaded from texel and palette files
class TravelTitleLoadedBillboard : public TravelTitleBillboard {
public:
    TravelTitleLoadedBillboard(TravelTitleTexFormat format, const char *texPath, s32 width, s32 height,
                               const char *plttPath, s32 plttSize);
};

// Billboard made from texels and a palette already in memory
class TravelTitleUploadedBillboard : public TravelTitleBillboard {
public:
    TravelTitleUploadedBillboard(TravelTitleTexFormat format, const u8 *texels, s32 width, s32 height,
                                 const u16 *palette, s32 paletteSize);
};

class ModeTravelInit : public Mode {
public:
    ModeTravelInit();
};

// Mode that shows the title picture, a spark, the logo and the player crossing the screen, then goes on to the next
// mode
class ModeTravel : public ModeTravelInit {
public:
    ModeTravel();
    virtual ~ModeTravel();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 034 */ TravelTitleVramOffsets mVramOffsets;
    /* 03c */ TravelTitleLoadedBillboard mRangerLogo;
    /* 050 */ TravelTitleLoadedBillboard mRangerLogoBack;
    /* 064 */ TravelTitleLoadedBillboard mTitleMainBack;
    /* 078 */ TravelTitleLoadedBillboard mTitleMainStar;
    /* 08c */ TravelTitleUploadedBillboard mShine;
    /* 0a0 */ TravelTitleLoadedBillboard mPokemonA;
    /* 0b4 */ DataFileCache mDataFileCache;
    /* 0bc */ ObjBase mPlayerObj;
    /* 10c */ ObjBase mSparkObj;
    /* 15c */ u32 mElapsedFrames;
    /* 160 */ HSN::FgmHandle mFgmHandle;
    /* 170 */ u8 mStreamSoundOwner;
};
