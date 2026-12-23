#include "itcm/code_01ff8a34.h"
#include "itcm/code_01ff8000.h"
#include "main/code_020071b0.h"
#include "main/code_020295fc.h"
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
#include "main/code_0206fd84.h"
#include "main/code_0201dba4.h"

#pragma thumb off

static inline Vec3 RoundDownPosition(Vec3 *source) {
    Vec3 rounded;
    rounded.x = source->x & -0x200;
    rounded.y = source->y & -0x200;
    rounded.z = source->z & -0x200;
    return rounded;
}

void DrawCharacterShadow(Player *character) {
    Vec3 position;
    Vec3 freePos;
    Vec3 freePosCopy;
    Vec3 basePos;
    Vec3 ownPos;
    Vec3 offset;

    if (ShouldSkipUpdate(character) != FALSE) {
        return;
    }
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    position.z = 0;
    position.y = 0;
    position.x = 0;
    if (character->mState == PLAYER_STATE_LADDER) {
        if (character->FindFreeSpotBelow(&freePos) != FALSE) {
            freePosCopy = freePos;
            CopyVec(&position, &freePosCopy);
        } else {
            basePos = *character->GetPosition();
            CopyVec(&position, &basePos);
        }
        position.y = 0;
    } else {
        ownPos = *character->GetPosition();
        CopyVec(&position, &ownPos);
        offset.x = character->mDrawOffsetX;
        offset.y = character->mDrawOffsetY;
        offset.z = character->mDrawOffsetZ;
        AddToVec(&position, offset);
        position.y = 0;
    }
    character->mShadow.mPosition = RoundDownPosition(&position);
    DrawShadowQuad(&character->mShadow);
}

enum ProbeFlag { PROBE_FLAG_OFF, PROBE_FLAG_ON };

static inline s32 GetCharacterFlowCollisionBitsAt(MapColl &probe, Vec3 *point) {
    s32 bits = GetProbeCollisionBitsAt(probe, point, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
    if ((bits & MAP_ATTR_FLOW) == 0) {
        bits = 0;
    }
    return bits;
}

enum MapHeightValue { MAP_HEIGHT_ZERO };

// Where a character will be next frame, with its velocity, flow push and the map's edges applied.
Vec3 ComputeCharacterNextPos(Player *character) {
    Vec3 position;
    Vec3 velocity;
    Vec3 push;
    Vec3 kept;
    Vec3 pushDir;
    s32 speed;
    s32 pushLength;
    ProbeFlag flowLocked;
    ProbeFlag onFlow;
    MapCamera *camera;
    s32 pointX;
    s32 pointY;
    s32 pointZ;
    s32 mapParamFlag;
    MapParams *mapParam;

    position = *character->GetPosition();
    speed = character->mMoveSpeed;
    velocity = character->mVelocity;
    if (VEC_Mag(&velocity) > 0) {
        ResizeVec(&velocity, speed);
    }
    // On some maps one ride follows the camera and not its own velocity.
    if (character->mRideKind == 4) {
        mapParam = (character->mAccessMap)->mParams;
        mapParamFlag = mapParam != NULL ? mapParam->mUseRide4 != 0 : FALSE;
        if (mapParamFlag != 0) {
            camera = gModeMgr->GetCamera(character->mPartyIndex);
            if (character->mCameraLookAtSet == 0) {
                Vec3Result firstViewPos = GetCameraLookAtInMap(camera, character->mAccessMap);
                character->mCameraLookAtX = firstViewPos.x;
                character->mCameraLookAtY = firstViewPos.y;
                character->mCameraLookAtZ = firstViewPos.z;
            }
            Vec3Result viewPos = GetCameraLookAtInMap(camera, character->mAccessMap);
            velocity.z = 0;
            velocity.y = 0;
            velocity.x = 0;
            pointX = viewPos.x;
            pointY = viewPos.y;
            pointZ = viewPos.z;
            Vec3 cameraTarget;
            Vec3Result cameraTargetResult = GetCameraLookAt(camera);
            cameraTarget = cameraTargetResult;
            CopyVec(&position, &cameraTarget);
            character->mCameraLookAtX = pointX;
            character->mCameraLookAtY = pointY;
            character->mCameraLookAtZ = pointZ;
            character->mCameraLookAtSet = 1;
        }
    }
    if ((character->mControl == NULL || (character->mCharacterFlags & 0x40000) != 0) && character->mKind == 1) {
        Vec3Result flowPush = GetFlowPushAt(*character, character->GetPosition(), character->mTerrainEnabled);
        push = flowPush;
        pushLength = VEC_Mag(&push);
        flowLocked = PROBE_FLAG_OFF;
        onFlow = PROBE_FLAG_OFF;
        if (pushLength > 0) {
            if (GetCharacterFlowCollisionBitsAt(*character, &position) & MAP_ATTR_FLOW) {
                onFlow = PROBE_FLAG_ON;
            }
        }
        // A locked flow takes away the character's own movement.
        if (onFlow != 0) {
            if (IsFlowLockedAt(*character, &position) != FALSE) {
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
                AddToVec(&velocity, push);
            } else {
                // When the push is not the weaker, the movement loses as much speed as it has along the push.
                kept = velocity;
                if (VEC_Mag(&kept) > 0) {
                    pushDir = push;
                    NormalizeVec(&pushDir);
                    speed = VEC_DotProduct(&kept, &pushDir);
                    if (speed < 0) {
                        speed = -speed;
                    }
                    ResizeVec(&kept, speed);
                    Vec3 rest;
                    Vec3 velocityCopy;
                    velocityCopy = velocity;
                    rest = *SubtractFromVec(&velocityCopy, kept);
                    CopyVec(&kept, &rest);
                }
                Vec3 total;
                Vec3 keptCopy;
                keptCopy = kept;
                total = *AddToVec(&keptCopy, push);
                CopyVec(&velocity, &total);
            }
        }
    }
    AddToVec(&position, velocity);
    position.y = position.y + character->mVerticalVelocity;
    if (position.y < 0) {
        position.y = 0;
    }
    if (character->mAccessMap != NULL) {
        const Vec3 &mapOrigin = GetMapOrigin(&character->mAccessMap);
        pointX = mapOrigin.x;
        MapHeightValue originY = (MapHeightValue) mapOrigin.y;
        pointZ = mapOrigin.z;
        Vec3 corner;
        Vec3 mapSize;
        mapSize = GetMapSize(&character->mAccessMap);
        corner.x = pointX;
        corner.y = originY;
        corner.z = pointZ;
        Vec3 *farCorner = AddToVec(&corner, mapSize);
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

// Steps a fade one frame, blending color and alpha from start to end; FALSE when none is running.
BOOL AdvanceColorFade(ColorFade *fade) {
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

    remaining = fade->mFadeTimer;
    if (remaining > 0) {
        total = fade->mFadeFrameCount;
        // The blend factor has 14 fraction bits and comes from the hardware divider.
        StartDivide(0x4000, total);
        startColor = fade->mStartColor;
        startAlpha = fade->mStartAlpha;
        alphaDelta = fade->mEndAlpha - startAlpha;
        startRed = startColor & 0x1f;
        startGreen = (startColor & 0x3e0) >> 5;
        startBlue = (startColor & 0x7c00) >> 10;
        endColor = fade->mEndColor;
        ratio = (total - remaining) * GetDivideQuotient();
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
        fade->mColor = red | (green << 5) | (blue << 10);
        fade->mAlpha = alpha;
        fade->mFadeTimer = fade->mFadeTimer - 1;
        if (fade->mFadeTimer == 0) {
            fade->mColor = fade->mEndColor;
            fade->mAlpha = fade->mEndAlpha;
        }
        return TRUE;
    }
    return FALSE;
}

// Builds a whitened or tinted copy of a sprite's palette and uploads it; FALSE when neither is on.
BOOL BlendBillboardPalette(PaletteBlendBuffer *palette, ObjDescEntry *data) {
    BOOL hasWhite;
    BOOL hasTint;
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
    hasWhite = palette->mWhiteWeights != 0;
    hasTint = palette->mTintWeight != 0;
    if (hasWhite == 0 && hasTint == 0) {
        ReleaseTextureVram(palette);
        return FALSE;
    }
    if (hasWhite != 0) {
        // Whitening weights are per channel; the tint mixes toward one colour.
        whiteRed = FX_DivS32((palette->mWhiteWeights & 0x1f) << 14, 31);
        whiteGreen = FX_DivS32((palette->mWhiteWeights & 0x3e0) >> 5 << 14, 31);
        whiteBlue = FX_DivS32((palette->mWhiteWeights & 0x7c00) >> 10 << 14, 31);
    }
    if (hasTint != 0) {
        value = palette->mTintColor;
        tintGreen = (value & 0x3e0) >> 5;
        tintRed = value & 0x1f;
        tintBlue = (value & 0x7c00) >> 10;
        tintWeight = FX_DivS32(palette->mTintWeight << 14, 31);
    }
    size = data->mPalette->mSize;
    value = size >> 1;
    dest = palette->mColors;
    source = data->mPalette->mColors;
    // Separate loops for whitening alone, tint alone and both.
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
    DC_FlushRange(palette->mColors, data->mPalette->mSize);
    if (GetVramPaletteOffset(palette) == 0) {
        AllocTextureVram(palette, 0, data->mPalette->mSize);
    }
    UploadVramPalette(palette, palette->mColors, data->mPalette->mSize);
    return TRUE;
}

// Draws the sorted objects in order and empties the list.
void ZSortCamera::ReleaseView() {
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

    StartDivide(gZSortMinX + gZSortMaxX, 3);
    ClearPolygonAttr(&mCurrentPolygonAttr);
    leftBound = GetDivideQuotient();
    rightBound = leftBound * 2;
    rightId = 23;
    leftId = 23;
    middleId = 63;
    entry = gZSortHead;
    while (entry != NULL) {
        polygonId = entry->mPolygonId;
        if (polygonId == -1) {
            posX = entry->GetPosition()->x;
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
        WritePolygonAttr(&mCurrentPolygonAttr, &entry->mAttr, polygonId);
        entry->Draw();
        next = entry->mNext;
        entry->mNext = NULL;
        entry->mPrev = NULL;
        entry = next;
    }
    gZSortHead = NULL;
    reg_G3_MTX_POP = 1;
}

void AdvanceBillboardAnim(Billboard *billboard) {
    s32 cell;

    if (billboard->mData == NULL) {
        return;
    }
    billboard->mDrawFlags = billboard->mDrawFlags | BILLBOARD_FLAG_PALETTE_DIRTY;
    if (billboard->mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS) {
        AdvanceAnim(&billboard->mAnim, billboard->mData, &billboard->mOffsetVelocityX, &billboard->mOffsetAccelerationX,
                    FALSE);
        cell = billboard->mAnim.mCellIndex;
        if ((billboard->mDrawFlags & BILLBOARD_FLAG_CHARS_DIRTY) != 0 || billboard->mLoadedCell != cell) {
            QueueBillboardCellLoad(billboard, cell);
            billboard->mLoadedCell = cell;
        }
    } else {
        AdvanceAnim(&billboard->mAnim, billboard->mData, &billboard->mOffsetVelocityX, &billboard->mOffsetAccelerationX,
                    FALSE);
    }
    billboard->mDrawFlags = billboard->mDrawFlags & ~BILLBOARD_FLAG_CHARS_DIRTY;
    billboard->mDrawFlags = billboard->mDrawFlags | BILLBOARD_FLAG_ANIM_ADVANCED;
}

void QueueBillboardCellLoad(Billboard *billboard, u32 cell) {
    s32 loadedSize;
    ObjStreamPart *parts;
    u32 partCount;
    s32 texAddress;
    u32 i;
    u32 size;
    u32 irqMask;
    TexturePiece *texture;

    parts = (ObjStreamPart *) billboard->mCells[cell].mData;
    loadedSize = 0;
    texAddress = GetVramTextureOffset(&billboard->mTexture);
    partCount = billboard->mCells[cell].mSize;
    irqMask = reg_OS_IE;
    OS_SetIrqMask(irqMask & ~1);
    QueueCall(gCallQueue, QUEUED_CALL_START_TEXTURE_UPLOAD);
    for (i = 0; i < partCount; i++) {
        texture = &billboard->mTexturePieces[parts[i].mTileIndex];
        size = texture->mSize;
        QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_TEXTURE,
                           (s32) billboard->mTexturePieces[parts[i].mTileIndex].mData, texAddress + loadedSize, size);
        loadedSize += size;
    }
    QueueCall(gCallQueue, QUEUED_CALL_FINISH_TEXTURE_UPLOAD);
    OS_SetIrqMask(irqMask);
}
