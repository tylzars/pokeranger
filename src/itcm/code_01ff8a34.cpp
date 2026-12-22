#include "itcm/code_01ff8a34.h"
#include "itcm/code_01ff8000.h"
#include "main/code_02007230.h"
#include "main/code_02007330.h"
#include "main/code_02007354.h"
#include "main/code_020b11c4.h"
#include "main/code_020b6508.h"
#include "main/code_020b62ac.h"
#include "main/code_020b5bec.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_02053a20.h"
#include "main/code_02057214.h"
#include "main/code_02058510.h"
#include "main/code_02056824.h"
#include "main/code_0205683c.h"
#include "main/code_0200f410.h"
#include "main/code_02091280.h"
#include "code_020c5c00.h"
#include "code_020c6fb0.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_02002e6c.h"
#include "main/code_02047210.h"
#include "main/code_02090a0c.h"
#include "main/code_02092d04.h"
#include "main/code_020073a0.h"
#include "main/code_020071b0.h"
#include "main/code_0206fd84.h"

#pragma thumb off

static inline Vec3 RoundDownPosition(Vec3 *source) {
    Vec3 rounded;
    rounded.x = source->x & -0x200;
    rounded.y = source->y & -0x200;
    rounded.z = source->z & -0x200;
    return rounded;
}

void func_01ff9620(Unk02003260A *character) {
    Vec3 position;
    Vec3 freePos;
    Vec3 freePosCopy;
    Vec3 basePos;
    Vec3 ownPos;
    Vec3 offset;

    if (func_02012ac0((UnkStruct_02007bc4 *) character) != 0) {
        return;
    }
    if ((character->mUnk_418 & 0xe000) != 0) {
        return;
    }
    position.z = 0;
    position.y = 0;
    position.x = 0;
    if (character->mUnk_5f0 == 7) {
        if (((UnkStruct_02007bc4 *) character)->func_02011824(&freePos) != 0) {
            freePosCopy = freePos;
            func_020b144c(&position, &freePosCopy);
        } else {
            basePos = *character->vfunc_130();
            func_020b144c(&position, &basePos);
        }
        position.y = 0;
    } else {
        ownPos = *character->vfunc_130();
        func_020b144c(&position, &ownPos);
        offset.x = character->mUnk_670;
        offset.y = character->mUnk_674;
        offset.z = character->mUnk_678;
        func_020b1434(&position, &offset);
        position.y = 0;
    }
    character->mUnk_4d8 = RoundDownPosition(&position);
    func_01ffef2c((Unk02090a0c *) &character->mUnk_4d4);
}

enum ProbeFlag { PROBE_FLAG_OFF, PROBE_FLAG_ON };

static inline s32 GetCharacterFlowCollisionBitsAt(Unk02058450E *probe, Vec3 *point) {
    s32 bits = func_02058540(probe, point, 0x80000033);
    if ((bits & 0x80000000) == 0) {
        bits = 0;
    }
    return bits;
}

enum MapHeightValue { MAP_HEIGHT_ZERO };

Vec3 func_01ff91f0(Unk02003260A *character) {
    Vec3 position;
    Vec3 velocity;
    Vec3 push;
    Vec3 kept;
    Vec3 pushDir;
    s32 speed;
    s32 pushLength;
    ProbeFlag flowLocked;
    ProbeFlag onFlow;
    UnkStruct_02053f40 *camera;
    s32 pointX;
    s32 pointY;
    s32 pointZ;
    s32 mapParamFlag;
    Unk02003260N *mapParam;

    position = *character->vfunc_130();
    speed = character->mUnk_66c;
    velocity = character->mUnk_650;
    if (VEC_Mag(&velocity) > 0) {
        func_020b12fc(&velocity, speed);
    }
    if (character->mUnk_750 == 4) {
        mapParam = ((Unk02003260C *) character->mUnk_2f8)->mUnk_1a68;
        mapParamFlag = mapParam != NULL ? mapParam->mUnk_16 != 0 : FALSE;
        if (mapParamFlag != 0) {
            camera = data_020f18c8->vfunc_94(character->mUnk_558);
            if (character->mUnk_7fc == 0) {
                Unk02053e88A firstViewPos = func_02053dd0((u8 *) camera, (Unk02003260C *) character->mUnk_2f8);
                character->mUnk_7f0 = firstViewPos.x;
                character->mUnk_7f4 = firstViewPos.y;
                character->mUnk_7f8 = firstViewPos.z;
            }
            Unk02053e88A viewPos = func_02053dd0((u8 *) camera, (Unk02003260C *) character->mUnk_2f8);
            velocity.z = 0;
            velocity.y = 0;
            velocity.x = 0;
            pointX = viewPos.x;
            pointY = viewPos.y;
            pointZ = viewPos.z;
            Vec3 cameraTarget;
            Unk02053e88A cameraTargetResult = func_02053e88(camera);
            cameraTarget = cameraTargetResult;
            func_020b144c(&position, &cameraTarget);
            character->mUnk_7f0 = pointX;
            character->mUnk_7f4 = pointY;
            character->mUnk_7f8 = pointZ;
            character->mUnk_7fc = 1;
        }
    }
    if ((character->mUnk_464 == 0 || (character->mUnk_418 & 0x40000) != 0) && character->mUnk_48c == 1) {
        Unk02053e88A flowPush =
            GetFlowPushAt((Unk02058450E *) &character->mUnk_2fc, character->vfunc_130(), character->mUnk_600);
        push = flowPush;
        pushLength = VEC_Mag(&push);
        flowLocked = PROBE_FLAG_OFF;
        onFlow = PROBE_FLAG_OFF;
        if (pushLength > 0) {
            if (GetCharacterFlowCollisionBitsAt((Unk02058450E *) &character->mUnk_2fc, &position) & 0x80000000) {
                onFlow = PROBE_FLAG_ON;
            }
        }
        if (onFlow != 0) {
            if (IsFlowLockedAt((Unk02058450E *) &character->mUnk_2fc, &position) != 0) {
                flowLocked = PROBE_FLAG_ON;
            }
        }
        if (flowLocked != 0) {
            velocity.z = 0;
            velocity.y = 0;
            velocity.x = 0;
        }
        if (pushLength > 0) {
            if (speed > pushLength) {
                func_020b1434(&velocity, &push);
            } else {
                kept = velocity;
                if (VEC_Mag(&kept) > 0) {
                    pushDir = push;
                    func_020b132c(&pushDir);
                    speed = VEC_DotProduct(&kept, &pushDir);
                    if (speed < 0) {
                        speed = -speed;
                    }
                    func_020b12fc(&kept, speed);
                    Vec3 rest;
                    Vec3 velocityCopy;
                    velocityCopy = velocity;
                    rest = *func_020b141c(&velocityCopy, &kept);
                    func_020b144c(&kept, &rest);
                }
                Vec3 total;
                Vec3 keptCopy;
                keptCopy = kept;
                total = *func_020b1434(&keptCopy, &push);
                func_020b144c(&velocity, &total);
            }
        }
    }
    func_020b1434(&position, &velocity);
    position.y = position.y + character->mUnk_65c;
    if (position.y < 0) {
        position.y = 0;
    }
    if (character->mUnk_2f8 != NULL) {
        const Vec3 &mapOrigin = func_0205683c(&character->mUnk_2f8);
        pointX = mapOrigin.x;
        MapHeightValue originY = (MapHeightValue) mapOrigin.y;
        pointZ = mapOrigin.z;
        Vec3 corner;
        Vec3 mapSize;
        mapSize = func_02056824(&character->mUnk_2f8);
        corner.x = pointX;
        corner.y = originY;
        corner.z = pointZ;
        Vec3 *farCorner = func_020b1434(&corner, &mapSize);
        s32 maxX = farCorner->x;
        s32 maxZ = farCorner->z;
        if (position.x < pointX) {
            position.x = pointX;
        } else if (position.x > maxX - 1) {
            position.x = maxX - 1;
        }
        if (position.z < pointZ) {
            position.z = pointZ;
        } else if (position.z > maxZ - 1) {
            position.z = maxZ - 1;
        }
    }
    return position;
}

s32 func_01ff90a0(Unk020075cc *fade) {
    s32 startRed;
    s32 red;
    s32 startGreen;
    s32 startBlue;
    s32 ratio;
    s32 alphaDelta;
    s32 startColor;
    s32 blue;
    s32 alpha;
    s32 remaining;
    s32 startAlpha;
    s32 total;
    s32 endColor;
    s32 green;

    remaining = fade->mUnk_0c;
    if (remaining > 0) {
        total = fade->mFadeFrameCount;
        func_020b11e8(0x4000, total);
        startColor = fade->mStartColor;
        startAlpha = fade->mStartAlpha;
        alphaDelta = fade->mEndAlpha - startAlpha;
        startRed = startColor & 0x1f;
        startGreen = (startColor & 0x3e0) >> 5;
        startBlue = (startColor & 0x7c00) >> 10;
        endColor = fade->mUnk_04;
        ratio = (total - remaining) * func_020b11c4();
        s32 redDelta = (endColor & 0x1f) - startRed;
        s32 greenDelta = ((endColor & 0x3e0) >> 5) - startGreen;
        s32 blueDelta = ((endColor & 0x7c00) >> 10) - startBlue;
        red = startRed + ((redDelta * ratio) >> 14);
        green = startGreen + ((greenDelta * ratio) >> 14);
        blue = startBlue + ((blueDelta * ratio) >> 14);
        alpha = startAlpha + ((alphaDelta * ratio) >> 14);
        if (red > 31) {
            red = 31;
        } else if (red < 0) {
            red = 0;
        }
        if (green > 31) {
            green = 31;
        } else if (green < 0) {
            green = 0;
        }
        if (blue > 31) {
            blue = 31;
        } else if (blue < 0) {
            blue = 0;
        }
        if (alpha > 31) {
            alpha = 31;
        } else if (alpha < 0) {
            alpha = 0;
        }
        fade->mUnk_00 = red | (green << 5) | (blue << 10);
        fade->mUnk_06 = alpha;
        fade->mUnk_0c = fade->mUnk_0c - 1;
        if (fade->mUnk_0c == 0) {
            fade->mUnk_00 = fade->mUnk_04;
            fade->mUnk_06 = fade->mEndAlpha;
        }
        return TRUE;
    }
    return FALSE;
}

BOOL BlendBillboardPalette(PaletteBlendBuffer *palette, Unk02007048B *data) {
    s32 hasWhite;
    s32 hasTint;
    s32 whiteRed;
    s32 tintRed;
    s32 whiteGreen;
    s32 whiteBlue;
    s32 tintGreen;
    s32 tintBlue;
    s32 tintWeight;
    u16 *dest;
    s32 value;
    s32 i;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;
    u16 *source;
    u32 size;
    hasWhite = palette->mUnk_0e != 0;
    hasTint = palette->mUnk_0c != 0;
    if (hasWhite == 0 && hasTint == 0) {
        func_020b6468(palette);
        return FALSE;
    }
    if (hasWhite != 0) {
        whiteRed = FX_DivS32((palette->mUnk_0e & 0x1f) << 14, 31);
        whiteGreen = FX_DivS32((palette->mUnk_0e & 0x3e0) >> 5 << 14, 31);
        whiteBlue = FX_DivS32((palette->mUnk_0e & 0x7c00) >> 10 << 14, 31);
    }
    if (hasTint != 0) {
        value = palette->mUnk_10;
        tintGreen = (value & 0x3e0) >> 5;
        tintRed = value & 0x1f;
        tintBlue = (value & 0x7c00) >> 10;
        tintWeight = FX_DivS32(palette->mUnk_0c << 14, 31);
    }
    size = data->mUnk_0c->mUnk_04;
    value = size >> 1;
    dest = palette->mColors;
    source = (u16 *) data->mUnk_0c->mUnk_00;
    if (hasTint == 0) {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((31 - red) * whiteRed >> 14);
            green = green + ((31 - green) * whiteGreen >> 14);
            blue = blue + ((31 - blue) * whiteBlue >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }

    } else if (hasWhite == 0) {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((tintRed - red) * tintWeight >> 14);
            green = green + ((tintGreen - green) * tintWeight >> 14);
            blue = blue + ((tintBlue - blue) * tintWeight >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }

    } else {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((31 - red) * whiteRed >> 14);
            green = green + ((31 - green) * whiteGreen >> 14);
            blue = blue + ((31 - blue) * whiteBlue >> 14);
            red = red + ((tintRed - red) * tintWeight >> 14);
            green = green + ((tintGreen - green) * tintWeight >> 14);
            blue = blue + ((tintBlue - blue) * tintWeight >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }
    }
    DC_FlushRange(palette->mColors, data->mUnk_0c->mUnk_04);
    if (func_020b63a0((Unk020b63a0 *) palette) == 0) {
        func_020b62ac((Unk020b62ac *) palette, 0, data->mUnk_0c->mUnk_04);
    }
    func_020b5f7c(palette, palette->mColors, data->mUnk_0c->mUnk_04);
    return TRUE;
}

void DrawZSortList(Unk01ff8bbc *camera) {
    ZSort *next;
    s32 posX;
    s32 leftBound;
    s32 rightBound;
    s32 polygonId;
    s32 rightId;
    s32 leftId;
    s32 middleId;
    ZSort *entry;
    s32 k;

    func_020b11e8(data_020f1890 + data_020f188c, 3);
    func_02007330(&camera->mUnk_44);
    leftBound = func_020b11c4();
    rightBound = leftBound * 2;
    rightId = 23;
    leftId = 23;
    middleId = 63;
    entry = data_020f1894;
    while (entry != NULL) {
        polygonId = entry->mUnk_2c;
        if (polygonId == -1) {
            posX = entry->vfunc_08()->x;
            if (posX > rightBound) {
                polygonId = rightId;
                rightId++;
                if (rightId == 64) {
                    rightId = 63;
                }
            } else if (posX < leftBound) {
                polygonId = leftId;
                leftId++;
                if (leftId == 64) {
                    leftId = 63;
                }
            } else {
                polygonId = middleId;
                middleId--;
                if (middleId < 23) {
                    middleId = 23;
                }
            }
        }
        func_02007230((Unk02007230 *) &camera->mUnk_44, (Unk02007230 *) &entry->mUnk_0c, polygonId);
        entry->vfunc_0c();
        next = entry->mUnk_04;
        entry->mUnk_04 = NULL;
        entry->mUnk_08 = NULL;
        entry = next;
    }
    data_020f1894 = NULL;
    reg_G3_MTX_POP = 1;
}

void func_01ff8b04(Billboard *billboard) {
    s32 cell;

    if (billboard->mUnk_30 == NULL) {
        return;
    }
    billboard->mUnk_84 = billboard->mUnk_84 | 0x100;
    if (billboard->mUnk_84 & 0x10) {
        AdvanceAnim(&billboard->mUnk_2a0, billboard->mUnk_30, &billboard->mUnk_58, &billboard->mUnk_64, FALSE);
        cell = billboard->mUnk_2a0.mUnk_00;
        if ((billboard->mUnk_84 & 0x40) != 0 || billboard->mUnk_86 != cell) {
            QueueBillboardCellLoad(billboard, cell);
            billboard->mUnk_86 = cell;
        }
    } else {
        AdvanceAnim(&billboard->mUnk_2a0, billboard->mUnk_30, &billboard->mUnk_58, &billboard->mUnk_64, FALSE);
    }
    billboard->mUnk_84 = billboard->mUnk_84 & ~0x40;
    billboard->mUnk_84 = billboard->mUnk_84 | 0x80;
}

void QueueBillboardCellLoad(Billboard *billboard, u32 cell) {
    s32 loadedSize;
    Unk01ff8a34B *parts;
    u32 partCount;
    s32 texAddress;
    u32 i;
    u32 size;
    u32 irqMask;
    Unk020b60f8B *texture;

    parts = (Unk01ff8a34B *) billboard->mUnk_38[cell].mUnk_00;
    loadedSize = 0;
    texAddress = func_020b63b8((Unk020b63a0 *) &billboard->mUnk_3c);
    partCount = billboard->mUnk_38[cell].mUnk_04;
    irqMask = reg_OS_IE;
    OS_SetIrqMask(irqMask & ~1);
    func_020b6750(data_020f5008, 0x84);
    for (i = 0; i < partCount; i++) {
        texture = &billboard->mUnk_34[parts[i].mUnk_00];
        size = texture->mUnk_04;
        func_020b6674(data_020f5008, 0x85, (s32) billboard->mUnk_34[parts[i].mUnk_00].mUnk_00, texAddress + loadedSize,
                      size);
        loadedSize += size;
    }
    func_020b6750(data_020f5008, 0x86);
    OS_SetIrqMask(irqMask);
}
