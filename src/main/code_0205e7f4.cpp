#include "main/code_0205e7f4.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02007bc4.h"
#include "main/code_02017b34.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5bec.h"
#include "main/code_020b62ac.h"
#include "main/code_02007558.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020346f0.h"
#include "main/code_02001afc.h"
#include "main/code_0205e7e0.h"

#pragma thumb on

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

// Arrows drawn at the edges of map zones; each shows while the current actor stands in its zone facing its way.
Unk0205e7f4 *func_0205ed54(Unk0205e7f4 *arrows, Map *map) {
    arrows->mMap = map;
    arrows->mHidden = 0;
    arrows->mScrollFrames = 0;
    arrows->mScrollOffset = 0;
    func_020b6494(&arrows->mTexture);
    arrows->mArrows = 0;
    arrows->mArrowCount = arrows->mMap->mUnk_0358;
    BuildMapArrows(arrows);
    return arrows;
}

Unk0205e7f4 *func_0205ed34(Unk0205e7f4 *arrows) {
    func_020b6468((Unk02007558 *) &arrows->mTexture);
    if (arrows->mArrows != 0) {
        func_020b20b0(arrows->mArrows);
    }
    func_020b6480((Unk02007558 *) &arrows->mTexture);
    return arrows;
}

void BuildMapArrows(Unk0205e7f4 *arrows) {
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
    Vec3 origin = map->mUnk_19ec;
    source = (MapArrowSource *) map->mUnk_0354;
    arrows->mArrows = (MapArrow *) func_020b20e8(count * 28);
    arrow = arrows->mArrows;
    i = 0;
    originZ = origin.z;
    zero = 0;
    disabled = 0;
    for (; i < arrows->mArrowCount; i++, source++, arrow++) {
        Unk020519ccM *record = arrows->mMap->func_020568dc(source->mMapCollEntryIndex);
        arrow->mMinX = origin.x + (record->mUnk_14 << 12);
        arrow->mMinZ = originZ + (record->mUnk_16 << 12);
        arrow->mMaxX = origin.x + ((record->mUnk_18 + 1) << 12);
        arrow->mMaxZ = originZ + ((record->mUnk_1a + 1) << 12);
        arrow->mEnabled = 1;
        arrow->mFacing = zero;
        arrow->mFadeLevel = zero;
        switch (record->mUnk_09) {
            case 0:
                arrow->mDirection = MAP_ARROW_NEG_Z;
                arrow->mMaxZ += 0x4000;
                arrow->mX = (arrow->mMinX + arrow->mMaxX) >> 1;
                arrow->mZ = arrow->mMinZ - 0x5000;
                break;
            case 4:
                arrow->mDirection = MAP_ARROW_POS_Z;
                arrow->mMinZ -= 0x4000;
                arrow->mX = (arrow->mMinX + arrow->mMaxX) >> 1;
                arrow->mZ = arrow->mMaxZ + 0x5000;
                break;
            case 6:
                arrow->mDirection = MAP_ARROW_NEG_X;
                arrow->mMaxX += 0x4000;
                arrow->mX = arrow->mMinX - 0x5000;
                arrow->mZ = (arrow->mMinZ + arrow->mMaxZ) >> 1;
                break;
            case 2:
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

void func_0205eab0(Unk0205e7f4 *arrows) {
    UnkStruct_02007bc4 *actor = func_02017b34(&data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4]);
    Vec3 actorPos = *actor->vfunc_130();
    s32 i = 0;
    s32 angleZero = 0;
    s32 turnedAway = 0;
    s32 noAngle = 0;
    s32 notFacing = 0;
    s32 actorZ;
    for (i = 0; i < arrows->mArrowCount; i++) {
        MapArrow *arrow = &arrows->mArrows[i];
        s32 heading;
        s32 delta;
        s32 angle;
        s32 facing;
        if (arrow->mEnabled == 0) {
            continue;
        }
        if (arrow->mMinX <= actorPos.x && arrow->mMaxX >= actorPos.x && arrow->mMinZ <= (actorZ = actorPos.z) &&
            arrow->mMaxZ >= actorZ) {
            heading = actor->vfunc_138();
            switch (arrow->mDirection) {
                case MAP_ARROW_NEG_Z:
                    angle = angleZero;
                    break;

                case MAP_ARROW_POS_Z:
                    angle = -0x3244;
                    break;

                case MAP_ARROW_NEG_X:
                    angle = -0x1922;
                    break;

                case MAP_ARROW_POS_X:
                    angle = 0x1922;
                    break;

                default:
                    facing = noAngle;
                    goto done;
            }

            delta = angle - heading;
            if (delta > 0x3244) {
                delta -= (delta + 0x3244) / 0x6488 * 0x6488;
            } else if (delta < -0x3244) {
                delta += (((delta < 0) ? (-delta) : (delta)) + 0x3244) / 0x6488 * 0x6488;
            }
            if (delta < 0) {
                delta = -delta;
            }
            if (delta < 0xc91) {
                facing = 1;
            } else {
                facing = turnedAway;
            }
        done:
            if (facing != 0) {
                arrow->mFacing = 1;
                continue;
            }
        }
        arrow->mFacing = notFacing;
    }
}

void func_0205e9fc(Unk0205e7f4 *arrows) {
    s32 i;

    arrows->mAnyShown = 0;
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
        if (arrow->mFacing != 0) {
            if (arrow->mFadeLevel < 10) {
                arrow->mFadeLevel++;
            }
        } else if (arrow->mFadeLevel != 0) {
            arrow->mFadeLevel--;
        }
        if (arrow->mFacing != 0 || arrow->mFadeLevel != 0) {
            arrows->mAnyShown = 1;
        }
    }
    if (arrows->mAnyShown != 0) {
        if (func_020b63b8(&arrows->mTexture) == 0) {
            func_020b5fcc((Unk020b60f8 *) &arrows->mTexture, 2, (s32) gMapArrowTexels, 0x100, 0, 0);
            func_020b5f7c((Unk020b60f8 *) &arrows->mTexture, (s32) gMapArrowPalette, 8);
        }
    } else {
        func_020b6468((Unk02007558 *) &arrows->mTexture);
    }
}

void func_0205e7f4(Unk0205e7f4 *arrows) {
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
    s32 rightBits;
    s32 alpha;
    s32 posZ;
    if (func_0205e7ec(arrows) != 0) {
        return;
    }
    if (arrows->mAnyShown == 0) {
        return;
    }
    texture = func_020b63b8(&arrows->mTexture);
    palette = func_020b63a0(&arrows->mTexture);
    if (texture == 0) {
        return;
    }
    reg_G3_COLOR = 0x7fff;
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff7fff;
    reg_G3_TEXIMAGE_PARAM = (texture >> 3) | 0x69200000;
    reg_G3_TEXPLTT_BASE = palette >> 3;
    for (i = 0; i < arrows->mArrowCount; i++) {
        MapArrow *arrow = &arrows->mArrows[i];
        if (arrow->mEnabled == 0) {
            continue;
        }
        if (arrow->mFacing == 0 && arrow->mFadeLevel == 0) {
            continue;
        }
        alpha = arrow->mFadeLevel * 0x3000 >> 12;
        if (alpha <= 0) {
            continue;
        }
        reg_G3_POLYGON_ATTR = 0x150000c0 | (alpha << 16);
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
        reg_G3_VTX_16 = 0x2000e000;
        reg_G3_VTX_16 = k;
        bottomBits = (u16) (bottomT << 8 >> 16) << 16;
        reg_G3_TEXCOORD = (u16) (leftS << 8 >> 16) | bottomBits;
        reg_G3_VTX_XY = 0xe000e000;
        rightBits = (u16) (rightS << 8 >> 16);
        reg_G3_TEXCOORD = rightBits | bottomBits;
        reg_G3_VTX_XY = 0xe0002000;
        reg_G3_TEXCOORD = rightBits | topBits;
        reg_G3_VTX_XY = 0x20002000;
        reg_G3_END_VTXS = k;
        reg_G3_MTX_POP = 1;
    }
}
