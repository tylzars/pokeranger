#include "Map/map_arrows.h"
#include "Map/spawn_slot.h"

static const u8 gMapArrowTexels[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x90, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa4, 0x1a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa9, 0x6a,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xaa, 0xaa, 0x01, 0x00, 0x00, 0x00, 0x00, 0x90, 0xaa, 0xaa, 0x06, 0x00, 0x00,
    0x00, 0x00, 0xa4, 0xaa, 0xaa, 0x1a, 0x00, 0x00, 0x00, 0x00, 0xa9, 0xaa, 0xaa, 0x6a, 0x00, 0x00, 0x00, 0x40, 0xaa,
    0xaa, 0xaa, 0xaa, 0x01, 0x00, 0x00, 0x90, 0xaa, 0xaa, 0xaa, 0xaa, 0x06, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02,
    0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa,
    0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00,
    0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00,
};

static const u8 gMapArrowPalette[8] = {
    0x00, 0x00, 0x5a, 0x6b, 0xff, 0x7f, 0x00, 0x00,
};

// Arrows drawn at the edges of map zones; each shows while the current actor stands in its zone heading its way.
MapArrows::MapArrows(Map *map) : mMap(map), mHidden(FALSE), mScrollFrames(0), mScrollOffset(0) {
    mArrows = NULL;
    mArrowCount = mMap->mArrowCount;
    BuildMapArrows(this);
}

MapArrows::~MapArrows() {
    ReleaseTextureVram(&mTexture);
    if (mArrows != NULL) {
        FreeBlock(mArrows);
    }
}

// Sets up each arrow of the map from its collision record: the area it covers and where it shows.
void BuildMapArrows(MapArrows *arrows) {
    s32 i;
    s32 count = arrows->mArrowCount;
    MapArrowSource *source;
    MapArrow *arrow;
    s32 originZ;
    s32 zero;
    s32 disabled;

    if (count == 0) {
        return;
    }
    Map *map = arrows->mMap;
    Vec3 origin = map->mOrigin;
    source = (MapArrowSource *) map->mArrowSources;
    arrows->mArrows = (MapArrow *) AllocBlock(count * sizeof(MapArrow));
    arrow = arrows->mArrows;
    i = 0;
    originZ = origin.z;
    zero = 0;
    disabled = 0;
    for (; i < arrows->mArrowCount; i++, source++, arrow++) {
        MapCollEntry *record = arrows->mMap->GetMapCollEntry(source->mMapCollEntryIndex);
        arrow->mMinX = origin.x + (record->mMinX << 12);
        arrow->mMinZ = originZ + (record->mMinZ << 12);
        arrow->mMaxX = origin.x + ((record->mMaxX + 1) << 12);
        arrow->mMaxZ = originZ + ((record->mMaxZ + 1) << 12);
        arrow->mEnabled = TRUE;
        arrow->mIsPlayerHeadingAlong = zero;
        arrow->mFadeLevel = zero;
        switch (record->mDirection) {
            case MAP_DIRECTION_NEG_Z:
                arrow->mDirection = MAP_ARROW_NEG_Z;
                arrow->mMaxZ += 0x4000;
                arrow->mX = (arrow->mMinX + arrow->mMaxX) >> 1;
                arrow->mZ = arrow->mMinZ - 0x5000;
                break;
            case MAP_DIRECTION_POS_Z:
                arrow->mDirection = MAP_ARROW_POS_Z;
                arrow->mMinZ -= 0x4000;
                arrow->mX = (arrow->mMinX + arrow->mMaxX) >> 1;
                arrow->mZ = arrow->mMaxZ + 0x5000;
                break;
            case MAP_DIRECTION_NEG_X:
                arrow->mDirection = MAP_ARROW_NEG_X;
                arrow->mMaxX += 0x4000;
                arrow->mX = arrow->mMinX - 0x5000;
                arrow->mZ = (arrow->mMinZ + arrow->mMaxZ) >> 1;
                break;
            case MAP_DIRECTION_POS_X:
                arrow->mDirection = MAP_ARROW_POS_X;
                arrow->mMinX -= 0x4000;
                arrow->mX = arrow->mMaxX + 0x5000;
                arrow->mZ = (arrow->mMinZ + arrow->mMaxZ) >> 1;
                break;
            default:
                arrow->mEnabled = disabled;
                break;
        }
    }
}

static inline BOOL IsHeadingAlongArrow(MapArrow *arrow, s32 heading, s32 angleZero, s32 turnedAway, s32 noAngle) {
    s32 delta;
    s32 angle;
    switch (arrow->mDirection) {
        case MAP_ARROW_NEG_Z:
            angle = angleZero;
            break;

        case MAP_ARROW_POS_Z:
            angle = -RADIANS_HALF_TURN;
            break;

        case MAP_ARROW_NEG_X:
            angle = -RADIANS_QUARTER_TURN;
            break;

        case MAP_ARROW_POS_X:
            angle = RADIANS_QUARTER_TURN;
            break;

        default:
            return noAngle;
    }

    delta = angle - heading;
    if (delta > RADIANS_HALF_TURN) {
        delta -= (delta + RADIANS_HALF_TURN) / RADIANS_FULL_TURN * RADIANS_FULL_TURN;
    } else if (delta < -RADIANS_HALF_TURN) {
        delta += (((delta < 0) ? (-delta) : (delta)) + RADIANS_HALF_TURN) / RADIANS_FULL_TURN * RADIANS_FULL_TURN;
    }
    if (delta < 0) {
        delta = -delta;
    }
    if (delta < RADIANS_EIGHTH_TURN) {
        return TRUE;
    }
    return turnedAway;
}

// Marks each enabled arrow whose box holds the local player heading its way.
void UpdateMapArrowPlayerHeading(MapArrows *arrows) {
    Player *actor = GetPlayerCharacter(&gGameData->mParties[gGameData->mLocalPlayerIndex]);
    Vec3 actorPos = *actor->GetPosition();
    s32 i = 0;
    s32 angleZero = 0;
    s32 turnedAway = 0;
    s32 noAngle = 0;
    s32 notHeadingAlong = 0;
    s32 actorZ;
    for (i = 0; i < arrows->mArrowCount; i++) {
        MapArrow *arrow = &arrows->mArrows[i];
        s32 heading;
        s32 isHeadingAlong;
        if (arrow->mEnabled == 0) {
            continue;
        }
        if (arrow->mMinX <= actorPos.x && arrow->mMaxX >= actorPos.x && arrow->mMinZ <= (actorZ = actorPos.z) &&
            arrow->mMaxZ >= actorZ) {
            heading = actor->GetHeading();
            isHeadingAlong = IsHeadingAlongArrow(arrow, heading, angleZero, turnedAway, noAngle);
            if (isHeadingAlong != 0) {
                arrow->mIsPlayerHeadingAlong = TRUE;
                continue;
            }
        }
        arrow->mIsPlayerHeadingAlong = notHeadingAlong;
    }
}

void AnimateMapArrows(MapArrows *arrows) {
    s32 i;

    arrows->mAnyShown = FALSE;
    arrows->mScrollFrames++;
    if (arrows->mScrollFrames == 30) {
        arrows->mScrollFrames = 0;
    }
    arrows->mScrollOffset = arrows->mScrollFrames * 68;
    for (i = 0; i < arrows->mArrowCount; i++) {
        MapArrow *arrow = &arrows->mArrows[i];
        if (arrow->mEnabled == 0) {
            continue;
        }
        if (arrow->mIsPlayerHeadingAlong != 0) {
            if (arrow->mFadeLevel < 10) {
                arrow->mFadeLevel++;
            }
        } else if (arrow->mFadeLevel != 0) {
            arrow->mFadeLevel--;
        }
        if (arrow->mIsPlayerHeadingAlong != 0 || arrow->mFadeLevel != 0) {
            arrows->mAnyShown = TRUE;
        }
    }
    if (arrows->mAnyShown != 0) {
        if (GetVramTextureOffset(&arrows->mTexture) == 0) {
            UploadVramTexture(&arrows->mTexture, 2, gMapArrowTexels, 0x100, 0, 0);
            UploadVramPalette(&arrows->mTexture, gMapArrowPalette, 8);
        }
    } else {
        ReleaseTextureVram(&arrows->mTexture);
    }
}

// Draws the map's direction arrows as see-through quads that slide the way each one points.
void DrawMapArrows(MapArrows *arrows) {
    s32 i = 0;
    s32 k = 0;
    s32 zeroPlusX = 0;
    s32 zeroMinusX = 0;
    s32 zeroPlusZ = 0;
    s32 zeroMinusZ = 0;
    u32 texture;
    u32 palette;
    s32 leftS;
    s32 topT;
    s32 rightS;
    s32 bottomT;
    s32 shiftX;
    s32 shiftZ;
    s32 topBits;
    s32 bottomBits;
    u16 rightBits;
    s32 alpha;
    s32 posZ;
    if (IsMapArrowsHidden(arrows) != FALSE) {
        return;
    }
    if (arrows->mAnyShown == 0) {
        return;
    }
    texture = GetVramTextureOffset(&arrows->mTexture);
    palette = GetVramPaletteOffset(&arrows->mTexture);
    if (texture == 0) {
        return;
    }
    reg_G3_COLOR = COLOR15_WHITE;
    reg_G3_DIF_AMB = PACK_HALFWORDS(0x8000 | COLOR15_WHITE, COLOR15_WHITE);
    reg_G3_SPE_EMI = PACK_HALFWORDS(COLOR15_WHITE, COLOR15_WHITE);
    reg_G3_TEXIMAGE_PARAM =
        (texture >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_COLOR0_TRANSPARENT | TEXTURE_SHAPE(2, 2, 2));
    reg_G3_TEXPLTT_BASE = palette >> 3;
    for (i = 0; i < arrows->mArrowCount; i++) {
        MapArrow *arrow = &arrows->mArrows[i];
        if (arrow->mEnabled == 0) {
            continue;
        }
        if (arrow->mIsPlayerHeadingAlong == 0 && arrow->mFadeLevel == 0) {
            continue;
        }
        alpha = arrow->mFadeLevel * 0x3000 >> 12;
        if (alpha <= 0) {
            continue;
        }
        reg_G3_POLYGON_ATTR = (POLYGON_ID(21) | POLYGON_FACES(3)) | POLYGON_ALPHA(alpha);
        // The direction decides how the picture is turned and which way it slides.
        if (arrow->mDirection == MAP_ARROW_NEG_Z) {
            leftS = zeroMinusZ;
            topT = zeroMinusZ;
            rightS = 0x20000;
            bottomT = 0x20000;
            shiftX = zeroMinusZ;
            shiftZ = -arrows->mScrollOffset;
        } else if (arrow->mDirection == MAP_ARROW_POS_Z) {
            leftS = 0x20000;
            topT = 0x20000;
            rightS = zeroPlusZ;
            bottomT = zeroPlusZ;
            shiftX = zeroPlusZ;
            shiftZ = arrows->mScrollOffset;
        } else if (arrow->mDirection == MAP_ARROW_NEG_X) {
            leftS = 0x20000;
            topT = zeroMinusX;
            rightS = zeroMinusX;
            bottomT = 0x20000;
            shiftX = -arrows->mScrollOffset;
            shiftZ = zeroMinusX;
        } else if (arrow->mDirection == MAP_ARROW_POS_X) {
            leftS = zeroPlusX;
            topT = 0x20000;
            rightS = 0x20000;
            bottomT = zeroPlusX;
            shiftX = arrows->mScrollOffset;
            shiftZ = zeroPlusX;
        }
        reg_G3_MTX_PUSH = k;
        reg_G3_MTX_MODE = 2;
        posZ = arrow->mZ + shiftZ;
        reg_G3_MTX_TRANS = arrow->mX + shiftX;
        reg_G3_MTX_TRANS = k;
        reg_G3_MTX_TRANS = posZ;
        reg_G3_BEGIN_VTXS = 1;
        topBits = (u16) (topT << 8 >> 16) << 16;
        reg_G3_TEXCOORD = (u16) (leftS << 8 >> 16) | topBits;
        reg_G3_VTX_16 = PACK_HALFWORDS(-0x2000, 0x2000);
        reg_G3_VTX_16 = k;
        bottomBits = (u16) (bottomT << 8 >> 16) << 16;
        reg_G3_TEXCOORD = (u16) (leftS << 8 >> 16) | bottomBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(-0x2000, -0x2000);
        rightBits = rightS << 8 >> 16;
        reg_G3_TEXCOORD = rightBits | bottomBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, -0x2000);
        reg_G3_TEXCOORD = rightBits | topBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, 0x2000);
        reg_G3_END_VTXS = k;
        reg_G3_MTX_POP = 1;
    }
}

void SetMapArrowsHidden(MapArrows *mapArrows, u8 hidden) {
    mapArrows->mHidden = hidden;
}

BOOL IsMapArrowsHidden(MapArrows *mapArrows) {
    return mapArrows->mHidden;
}
