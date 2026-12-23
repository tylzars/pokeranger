#include "main/code_02021460.h"
#include "main/code_02021cc0.h"
#include "main/code_02020ea8.h"
#include "main/code_02040018.h"
#include "registers.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

void HSN::CameraStd::ReleaseView() {
    reg_G3_MTX_POP = 1;
}

void CaptureLine::DrawLoops() {
    if (mCamera.SetupView() == FALSE) {
        return;
    }
    DrawLineLoops(this);
    mCamera.ReleaseView();
}

void NopCaptureLine() {}

void SetupLineDraw(CaptureLine *line) {
    TextureVram *texture;
    s32 type;
    s32 enabled = line->mUseAntiAlias != 0;
    if (enabled != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 0x10;
    } else {
        reg_G3X_DISP3DCNT = reg_G3X_DISP3DCNT & 0xcfef;
    }
    reg_G3_LIGHT_VECTOR = 0x7fc00;
    reg_G3_COLOR = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    type = line->mType;
    if (line->mTypeDescs[type] == 0) {
        type = 0;
    }
    texture = &line->mTextures[type];
    reg_G3_TEXIMAGE_PARAM = 0x4c920000 | (GetVramTextureOffset(texture) >> 3);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(texture) >> 4;
}

// Passes straight on to the strip draw; the demo pen path tests the points first.
void DrawLineStripWrapper(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    DrawLineStrip(line, points, segmentCount, depth, scrolls);
}

void DrawLineStripIfPoints(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    if (points != NULL) {
        DrawLineStrip(line, points, segmentCount, depth, scrolls);
    }
}

// Draws a line as a chain of textured quads between the left and right edge points.
void DrawLineStrip(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    s32 texturePosition = 0xf800;
    s32 polygonId;
    s32 previousLeftX;
    s32 previousLeftY;
    s32 previousRightX;
    s32 previousRightY;
    s32 point;
    Unk02022808D *edge;
    // A scrolling line shifts its texture every frame, though two line types keep it still.
    if (scrolls != 0) {
        if (line->mType != 3 && line->mType != 6) {
            texturePosition = ((line->mTextureScroll >> 12 & 15) << 12) - 0x800;
        }
        line->mTextureScroll = line->mTextureScroll - 0x1000;
    }
    previousLeftX = ((points->mEdge.mUnk_00[0] - 0x80000) << 9) >> 16;
    previousLeftY = (s16) (points->mEdge.mUnk_00[1] - 0x60000 >> 7);
    previousRightX = (s16) (points->mEdge.mUnk_00[2] - 0x80000 >> 7);
    previousRightY = ((points->mEdge.mUnk_00[3] - 0x60000) << 9) >> 16;
    polygonId = 4;
    for (point = 1; point <= segmentCount; point++) {
        s32 leftX;
        s32 leftY;
        s32 rightX;
        s32 rightY;
        s32 textureCoord;
        s32 startCoord;
        reg_G3_POLYGON_ATTR = 0x1f00c0 | (polygonId << 24);
        if (texturePosition > 0x20000) {
            texturePosition -= 0x20000;
        }
        edge = &points[point].mEdge;
        leftX = edge->mUnk_00[0] - 0x80000 >> 7;
        leftX = (s16) leftX;
        leftY = points[point].mEdge.mUnk_00[1] - 0x60000 << 9 >> 16;
        rightX = (s16) (points[point].mEdge.mUnk_00[2] - 0x80000 >> 7);
        rightY = points[point].mEdge.mUnk_00[3] - 0x60000 << 9 >> 16;
        textureCoord = texturePosition;
        texturePosition += points[point].mLength;
        startCoord = (u16) ((textureCoord << 8) >> 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0xfff8 | (startCoord << 16);
        reg_G3_VTX_16 = PACK_HALFWORDS(previousLeftX, previousLeftY);
        reg_G3_VTX_16 = (u16) depth;
        textureCoord = (u16) ((texturePosition << 8) >> 16);
        reg_G3_TEXCOORD = 0xfff8 | (textureCoord << 16);
        reg_G3_VTX_XY = PACK_HALFWORDS(leftX, leftY);
        reg_G3_TEXCOORD = (textureCoord << 16) | 0xf8;
        reg_G3_VTX_XY = PACK_HALFWORDS(rightX, rightY);
        reg_G3_TEXCOORD = (startCoord << 16) | 0xf8;
        reg_G3_VTX_XY = PACK_HALFWORDS(previousRightX, previousRightY);
        previousLeftX = leftX;
        previousLeftY = leftY;
        previousRightX = rightX;
        previousRightY = rightY;
        reg_G3_END_VTXS = 0;
        if (line->mUsePolygonIds != 0) {
            polygonId++;
            if (polygonId > 15) {
                polygonId = 4;
            }
        }
    }
}

void DrawFlashAndLine(CaptureLine *line) {
    DrawScreenFlash(line);
    SetupLineDraw(line);
    if (line->mHeadIndex >= 1) {
        if (gInputMgr->mUseDemoPen == 0) {
            DrawLineStripWrapper(line, line->mPoints, line->mHeadIndex, 0, 1);
        } else {
            DrawLineStripIfPoints(line, line->mPoints, line->mHeadIndex, 0, 1);
        }
    }
}

void DrawLineLoops(CaptureLine *line) {
    s32 i;
    s32 pointCount;
    s32 demoNoScroll = 0;
    s32 touchNoScroll = 0;
    SetupLineDraw(line);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(&line->mTextures[18]) >> 4;
    for (i = 0; i < line->mLoopCount; i++) {
        pointCount = line->mLoops[i].mPointCount;
        if (pointCount >= 1) {
            s32 brightness = line->mLoops[i].mBrightness >> 16;
            reg_G3_COLOR = (u16) (brightness | (brightness << 5) | (brightness << 10));
            if (gInputMgr->mUseDemoPen == 0) {
                DrawLineStripWrapper(line, line->mLoopPoints[i], pointCount, line->mLoops[i].mDepth, touchNoScroll);
            } else {
                DrawLineStripIfPoints(line, line->mLoopPoints[i], pointCount, line->mLoops[i].mDepth, demoNoScroll);
            }
        }
    }
}

static inline Vec3 GetLoopViewOrigin() {
    Vec3 zero;
    if (gMapMgr->mCurrentMap != NULL) {
        return gMapMgr->mCurrentMap->mOrigin;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

// Counts a loop for every capturable Pokemon the drawn loop surrounds; TRUE when there is one.
BOOL AddLoopAroundCharacters(CaptureLine *line, LinePoint *points, s32 pointCount) {
    Vec3 viewOrigin;
    Pokemon *inside[10];
    Pokemon *character;
    s32 insideCount;
    s32 loopFgm;
    s32 i;
    s32 k;
    LinePoint *point;
    viewOrigin = GetLoopViewOrigin();
    insideCount = 0;
    for (character = ((const MapMgr *) gMapMgr)->mCurrentMap->GetPokemonList()->mFirst; character != NULL;
         character = character->mNext) {
        if ((character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            (character->mFlags & COLLISION_FLAG_ENABLED) != 0 && character->mCaptureStarted == 0 &&
            character->mCaptureOrder == 0 && character->IsCapturableNow() != FALSE) {
            Vec3 *worldPos = character->GetShapePosition();
            s32 x = worldPos->x - viewOrigin.x - 0x1000 >> 9;
            s32 z = worldPos->z - worldPos->y - viewOrigin.z - 0x600 >> 9;
            s32 crossings = 0;
            s32 isInside;
            s32 segment;
            // Inside means that rays to the left and upward both cross the loop an odd number of times.
            for (segment = 0; segment < pointCount - 1; segment++) {
                point = &points[segment];
                if (DoesSegmentCross(x, z, -100, z, point->mSignedX, point->mSignedY, points[segment + 1].mSignedX,
                                     points[segment + 1].mSignedY)) {
                    crossings++;
                }
            }

            if ((crossings & 1) == 0) {
                isInside = 0;
            } else {
                crossings = 0;
                for (segment = 0; segment < pointCount - 1; segment++) {
                    point = &points[segment];
                    if (DoesSegmentCross(x, z, x, -100, point->mSignedX, point->mSignedY, points[segment + 1].mSignedX,
                                         points[segment + 1].mSignedY)) {
                        crossings++;
                    }
                }

                if ((crossings & 1) != 0) {
                    isInside = 1;
                } else {
                    isInside = 0;
                }
            }
            if (isInside != 0) {
                inside[insideCount] = character;
                insideCount++;
            }
        }
    }

    loopFgm = -1;
    for (i = 0; i < insideCount; i++) {
        Pokemon *looped = inside[i];
        AddCharacterLoop(line, 1, looped, &loopFgm, insideCount);
        if (line->mType == 1) {
            AddRepeatLoops(line, looped, insideCount);
        }
    }

    if (insideCount <= 0) {
        return FALSE;
    }
    line->mFgmHandles[1].Play(loopFgm);
    return TRUE;
}
