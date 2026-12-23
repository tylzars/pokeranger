#include "main/code_02021460.h"
#include "main/code_02021cc0.h"
#include "main/code_02023760.h"
#include "main/code_02020ea8.h"
#include "main/code_02040018.h"
#include "registers.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"

#pragma thumb off

void HSN::CameraStd::func_v1() {
    reg_G3_MTX_POP = 1;
}

void CaptureLine::DrawLoops() {
    if (mUnk_0004.func_v0() == 0) {
        return;
    }
    DrawLineLoops(this);
    mUnk_0004.func_v1();
}

void NopCaptureLine() {}

void SetupLineDraw(CaptureLine *line) {
    Unk020b63a0 *texture;
    s32 type;
    s32 enabled = line->mUnk_e3c0 != 0;
    if (enabled != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 0x10;
    } else {
        reg_G3X_DISP3DCNT = reg_G3X_DISP3DCNT & 0xcfef;
    }
    reg_G3_LIGHT_VECTOR = 0x7fc00;
    reg_G3_COLOR = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    type = line->mUnk_e1f8;
    if (line->mUnk_004c[type] == 0) {
        type = 0;
    }
    texture = &line->mUnk_0094[type];
    reg_G3_TEXIMAGE_PARAM = 0x4c920000 | (GetVramTextureOffset(texture) >> 3);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(texture) >> 4;
}

// Passes straight on to the strip draw; the demo pen path tests the points first.
void DrawLineStripWrapper(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls) {
    DrawLineStrip(line, points, segmentCount, depth, scrolls);
}

void DrawLineStripIfPoints(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls) {
    if (points != 0) {
        DrawLineStrip(line, points, segmentCount, depth, scrolls);
    }
}

void DrawLineStrip(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls) {
    s32 texturePosition = 0xf800;
    s32 polygonId;
    s32 previousLeftX;
    s32 previousLeftY;
    s32 previousRightX;
    s32 previousRightY;
    s32 point;
    Unk02022808D *edge;
    if (scrolls != 0) {
        if (line->mUnk_e1f8 != 3 && line->mUnk_e1f8 != 6) {
            texturePosition = ((line->mUnk_e2b4 >> 12 & 15) << 12) - 0x800;
        }
        line->mUnk_e2b4 = line->mUnk_e2b4 - 0x1000;
    }
    previousLeftX = ((points->mUnk_04.mUnk_00 - 0x80000) << 9) >> 16;
    previousLeftY = (s16) (points->mUnk_04.mUnk_04 - 0x60000 >> 7);
    previousRightX = (s16) (points->mUnk_04.mUnk_08 - 0x80000 >> 7);
    previousRightY = ((points->mUnk_04.mUnk_0c - 0x60000) << 9) >> 16;
    polygonId = 4;
    for (point = 1; point <= segmentCount; point++) {
        s32 leftX;
        s32 leftY;
        s32 rightX;
        s32 rightY;
        s32 temp;
        s32 startCoord;
        reg_G3_POLYGON_ATTR = 0x1f00c0 | (polygonId << 24);
        if (texturePosition > 0x20000) {
            texturePosition -= 0x20000;
        }
        edge = (Unk02022808D *) (&points[point].mUnk_04);
        leftX = edge->mUnk_00 - 0x80000 >> 7;
        leftX = (s16) leftX;
        leftY = points[point].mUnk_04.mUnk_04 - 0x60000 << 9 >> 16;
        rightX = (s16) (points[point].mUnk_04.mUnk_08 - 0x80000 >> 7);
        rightY = points[point].mUnk_04.mUnk_0c - 0x60000 << 9 >> 16;
        temp = texturePosition;
        texturePosition += points[point].mUnk_14;
        startCoord = (u16) ((temp << 8) >> 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0xfff8 | (startCoord << 16);
        reg_G3_VTX_16 = (u16) previousLeftX | ((u16) previousLeftY << 16);
        reg_G3_VTX_16 = (u16) depth;
        temp = (u16) ((texturePosition << 8) >> 16);
        reg_G3_TEXCOORD = 0xfff8 | (temp << 16);
        reg_G3_VTX_XY = (u16) leftX | ((u16) leftY << 16);
        reg_G3_TEXCOORD = (temp << 16) | 0xf8;
        reg_G3_VTX_XY = (u16) rightX | ((u16) rightY << 16);
        reg_G3_TEXCOORD = (startCoord << 16) | 0xf8;
        reg_G3_VTX_XY = (u16) previousRightX | ((u16) previousRightY << 16);
        previousLeftX = leftX;
        previousLeftY = leftY;
        previousRightX = rightX;
        previousRightY = rightY;
        reg_G3_END_VTXS = 0;
        if (line->mUnk_e3c4 != 0) {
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
    if (line->mUnk_1000 >= 1) {
        if (gInputMgr->mUseDemoPen == 0) {
            DrawLineStripWrapper(line, line->mUnk_0400, line->mUnk_1000, 0, 1);
        } else {
            DrawLineStripIfPoints(line, line->mUnk_0400, line->mUnk_1000, 0, 1);
        }
    }
}

void DrawLineLoops(CaptureLine *line) {
    s32 i;
    s32 pointCount;
    s32 demoNoScroll = 0;
    s32 touchNoScroll = 0;
    SetupLineDraw(line);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(&line->mUnk_0094[18]) >> 4;
    for (i = 0; i < line->mUnk_4c7c; i++) {
        u8 *entry = (u8 *) line + i * 20;
        pointCount = *(s32 *) (entry + 0x4c14);
        if (pointCount >= 1) {
            s32 brightness = *(s32 *) (entry + 0x4c20) >> 16;
            reg_G3_COLOR = (u16) (brightness | (brightness << 5) | (brightness << 10));
            if (gInputMgr->mUseDemoPen == 0) {
                DrawLineStripWrapper(line, line->mUnk_1014[i], pointCount, *(s16 *) (entry + 0x4c24), touchNoScroll);
            } else {
                DrawLineStripIfPoints(line, line->mUnk_1014[i], pointCount, *(s16 *) (entry + 0x4c24), demoNoScroll);
            }
        }
    }
}

static inline Vec3 GetLoopViewOrigin() {
    Vec3 zero;
    if (data_020f44bc->mUnk_6f2c != 0) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

s32 AddLoopAroundCharacters(CaptureLine *line, Unk02022808B *points, s32 pointCount) {
    Vec3 viewOrigin;
    UnkStruct_020346f0 *inside[10];
    UnkStruct_020346f0 *character;
    s32 insideCount;
    s32 loopFgm;
    s32 i;
    s32 k;
    Unk02022808B *point;
    viewOrigin = GetLoopViewOrigin();
    insideCount = 0;
    for (character = ((const MapMgr *) data_020f44bc)->mUnk_6f2c->vfunc_10()->mFirst; character != 0;
         character = character->mUnk_490) {
        if ((character->mUnk_418 & 16) != 0 && (character->mUnk_2bf & 1) != 0 && character->mUnk_636 == 0 &&
            character->mUnk_639 == 0 && character->IsCapturableNow() != 0) {
            Vec3 *worldPos = character->vfunc_80();
            s32 x = worldPos->x - viewOrigin.x - 0x1000 >> 9;
            s32 z = worldPos->z - worldPos->y - viewOrigin.z - 0x600 >> 9;
            s32 crossings = 0;
            s32 isInside;
            s32 segment;
            for (segment = 0; segment < pointCount - 1; segment++) {
                point = (Unk02022808B *) (&points[segment]);
                if (func_01ffa668(x, z, -100, z, (s16) point->mUnk_00, (s16) point->mUnk_02,
                                  (s16) points[segment + 1].mUnk_00, (s16) points[segment + 1].mUnk_02)) {
                    crossings++;
                }
            }

            if ((crossings & 1) == 0) {
                isInside = 0;
            } else {
                crossings = 0;
                for (segment = 0; segment < pointCount - 1; segment++) {
                    point = (Unk02022808B *) (&points[segment]);
                    if (func_01ffa668(x, z, x, -100, (s16) point->mUnk_00, (s16) point->mUnk_02,
                                      (s16) points[segment + 1].mUnk_00, (s16) points[segment + 1].mUnk_02)) {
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
        UnkStruct_020346f0 *looped = inside[i];
        AddCharacterLoop(line, 1, looped, &loopFgm, insideCount);
        if (line->mUnk_e1f8 == 1) {
            AddRepeatLoops(line, looped, insideCount);
        }
    }

    if (insideCount <= 0) {
        return 0;
    }
    line->mUnk_0178[1].func_v2(loopFgm);
    return 1;
}
