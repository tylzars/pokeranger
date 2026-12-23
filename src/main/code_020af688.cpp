#include "main/code_020af688.h"
#include "main/code_02002e90.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46fc.h"
#include "main/code_020d93b4.h"
#include "main/code_020d59ac.h"
#include "code_020d3510.h"
#include "main/code_0200568c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb08.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206b158.h"
#include "main/code_020077e0.h"
#include "main/code_02007818.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02045bc0.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_02006fb8.h"
#include "main/code_02047210.h"
#include "main/code_02096248.h"
#include "main/code_020a9470.h"
#include "main/code_020147d4.h"
#include "main/code_020b0820.h"
#include "main/code_02002398.h"
#include "main/code_02058828.h"
#include "main/code_0206e34c.h"
#include "main/code_0201dba4.h"

#pragma thumb on

static const ObjDescName gItemObjDescNames[2] = {{0, "standObjDesc"}, {1, "openObjDesc"}};

// Creates an item from its spawn entry; given a collector, it is just the pickup shown rising.
Item::Item(MapObjectSpawnParams *spawn, Map *map, Character *collector) : Character(map) {
    MapItemList *list;
    ItemTable *table;
    ItemParam *entry;
    ItemDesc *data;
    const char *path;
    CompressibleFile file;
    Vec3 scale;
    ObjDescEntry **billboardFiles;
    s32 i;
    s32 itemId;
    mList = NULL;
    mNext = NULL;
    mPrev = NULL;
    mItemId = spawn->mObjectId;
    mState = ITEM_STATE_IDLE;
    mMapId = spawn->mSpawnMapId;
    mSpawnId = spawn->mSpawnId;
    mStateFrames = 0;
    mFlashes = 1;
    mMadeForCollector = 0;
    mCollector.mCharacter = NULL;
    mRiseVelocity = 0;
    mRiseOffset = 0;
    if (map != NULL) {
        list = &(map)->mItemList;
        mNext = list->mHead;
        if (mNext != NULL) {
            mNext->mPrev = this;
        }
        mPrev = NULL;
        mList = list;
        list->mHead = this;
    }
    itemId = mItemId;
    table = gItemTable;
    if (itemId > 0 && itemId < table->mIdLimit) {
        entry = &table->mParams[itemId - 1];
    } else {
        entry = NULL;
    }
    mParam = entry;
    mDesc = mParam->mDesc;
    EnumInt dataIndex = (EnumInt) mItemId;
    data = gItemTable->mParams[dataIndex - 1].mDesc;
    if (data != NULL) {
        path = data->mDataFileName;
    } else {
        path = NULL;
    }
    InitFile(&file);
    if (OpenCompressibleFile(&file, path) == FALSE) {
        // A missing data file falls back to a test one.
        path = "item/test.dat";
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
    if (path != NULL &&
        LoadObjDescEntries((CachedDataFileRef *) &mDataFileRef, path, gItemObjDescNames, 2, GetObjDescs()) != FALSE) {
        billboardFiles = GetObjDescs();
        AllocBillboardDescTexture(this, billboardFiles, 2, 1);
    } else {
        for (i = 0; i < 2; i++) {
            mBillboardFiles[i] = NULL;
        }
    }
    SetBillboardColor(*this, 0x7fff);
    if (mDesc != NULL && mDesc->mPaletteRow != 0) {
        mPaletteRow = mDesc->mPaletteRow;
    }
    mTurnPerFrame = 0x3244;
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
    SetPosition(&spawn->mPosition);
    mPrevPos.x = spawn->mPosition.x;
    mPrevPos.y = spawn->mPosition.y;
    mPrevPos.z = spawn->mPosition.z;
    mFacingMode = 0;
    SetCharacterObjDesc(this, 0);
    mCharacterFlags |= CHARACTER_FLAG_IN_PLAY;
    if (GetItemCollisionRadius(this) > 0) {
        mBodyRadiusScale = 0x1000;
        mBodyRadius = GetItemCollisionRadius(this) << 9;
        mTargetMask = 1;
        mFlags |= COLLISION_FLAG_ENABLED;
    } else {
        mFlags &= ~COLLISION_FLAG_ENABLED;
    }
    TPTarget &base = *this;
    base.func_v2(this);
    TPTarget::mTouchPriority = 4;
    // The item's description gives its touch area: none, round or rectangular.
    if (mDesc != NULL) {
        switch (mDesc->mTouchShape) {
            case 0:
            default:
                SetTouchListed(*this, 0);
                TPTarget::mTouchFlags &= ~2;
                break;
            case 1:
                SetTouchListed(*this, 1);
                TPTarget::mTouchFlags |= 2;
                {
                    s32 x = (u32) mDesc->mTouchWidth >> 1;
                    TPTarget::mTouchShape = 0;
                    TPTarget::mTouchExtent = x;
                }
                break;
            case 2:
                SetTouchListed(*this, 1);
                TPTarget::mTouchFlags |= 2;
                {
                    s32 y = (u32) mDesc->mTouchHeight >> 1;
                    s32 x = (u32) mDesc->mTouchWidth >> 1;
                    TPTarget::mTouchShape = 1;
                    TPTarget::mTouchExtentX = x;
                    TPTarget::mTouchExtentY = y;
                }
                break;
        }
    } else {
        SetTouchListed(*this, 0);
        TPTarget::mTouchFlags &= ~2;
    }
    if (collector != NULL) {
        mMadeForCollector = 1;
        SetCharacterHandle(&mCollector, collector);
        mRiseVelocity = 0x200;
        mRiseOffset = 0;
        TPTarget::mTouchFlags &= ~2;
        mFlags &= ~COLLISION_FLAG_ENABLED;
        mFlashes = 0;
        mState = ITEM_STATE_FLY_TO_COLLECTOR;
    }
}

Item::~Item() {
    if (mList != NULL) {
        if (mPrev != NULL) {
            mPrev->mNext = mNext;
        }
        if (mNext != NULL) {
            mNext->mPrev = mPrev;
        }
        if (mList->mHead == this) {
            mList->mHead = mNext;
        }
        mList = NULL;
    }
}

s32 GetItemCollisionRadius(Item *item) {
    if (item->mDesc != NULL) {
        s32 radius = item->mDesc->mCollisionRadius;
        if (radius != 0) {
            return radius;
        }
    }
    return 0;
}

// Updates an item's touch collision and, once it is collected, its flight to the collector.
void Item::UpdateCurrentState() {
    Vec3 flyPos;
    Vec3 homePos;
    Vec3 flyFrom;
    Vec3 flyBase;
    Vec3 homeFrom;
    Vec3 homeBase;
    Vec3 *position;
    s32 divisor;
    s32 touchable;
    if (mMadeForCollector == 0 && MapAccess::mAccessMap != 0) {
        if (MapAccess::mAccessMap->mDarkTintActive != 0) {
            mFlags &= ~COLLISION_FLAG_ENABLED;
        } else {
            touchable = GetItemCollisionRadius(this) > 0 ? 1 : 0;
            if (touchable != 0) {
                mFlags |= COLLISION_FLAG_ENABLED;
            } else {
                mFlags &= ~COLLISION_FLAG_ENABLED;
            }
        }
    }
    UpdateCharacterTintAndEffects(this);
    Character::UpdateVelocity();
    switch (mState) {
        // It rises over the collector first, closing half the remaining way each frame.
        case ITEM_STATE_RISE_TO_COLLECTOR: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != FALSE) {
                mRiseOffset += mRiseVelocity;
                mRiseVelocity -= 17;
                position = GetCharacterHandlePosition(&mCollector);
                flyPos.x = position->x;
                flyPos.y = position->y;
                flyPos.z = position->z;
                flyPos.y += 0x4000;
                position = GetPosition();
                flyFrom.x = position->x;
                flyFrom.y = position->y;
                flyFrom.z = position->z;
                SubtractFromVec(&flyPos, flyFrom);
                DivideVec(&flyPos, 0x2000);
                position = GetPosition();
                flyBase.x = position->x;
                flyBase.y = position->y;
                flyBase.z = position->z;
                AddToVec(&flyPos, flyBase);
                SetPosition(&flyPos);
            } else {
                mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
                mState = 3;
            }
            mStateFrames++;
            break;
        }
        case ITEM_STATE_FLY_TO_COLLECTOR: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != FALSE) {
                // Dividing by the frames left makes it arrive on the last one.
                divisor = (60 - mStateFrames) << 12;
                position = GetCharacterHandlePosition(&mCollector);
                homePos.x = position->x;
                homePos.y = position->y;
                homePos.z = position->z;
                homePos.y += 0x5000;
                position = GetPosition();
                homeFrom.x = position->x;
                homeFrom.y = position->y;
                homeFrom.z = position->z;
                SubtractFromVec(&homePos, homeFrom);
                DivideVec(&homePos, divisor);
                position = GetPosition();
                homeBase.x = position->x;
                homeBase.y = position->y;
                homeBase.z = position->z;
                AddToVec(&homePos, homeBase);
                SetPosition(&homePos);
            } else {
                mState = 4;
            }
            mStateFrames++;
            break;
        }
        case ITEM_STATE_IDLE:
        case 3:
        case 4:
            break;
    }
}

void Item::UpdateAnim() {
    if (mBillboardFiles[mAnimation] != 0) {
        Character::UpdateAnim();
    }
}

// Draws an item in view, mixing the item list's flash colour into its tint where it flashes.
void Item::DrawCharacter() {
    Vec3 *position;
    u32 flags;
    s32 blend;
    u16 color;
    s32 listBlend;
    s32 mixWeight;
    s32 red;
    s32 green;
    s32 blue;
    s32 redDelta;
    s32 greenDelta;
    s32 blueDelta;
    s32 mixedRed;
    s32 mixedGreen;
    s32 mixedBlue;
    u16 listColor;
    MapItemList *list;
    flags = mCharacterFlags;
    if ((flags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
        return;
    }
    if ((flags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    if (mDesc == NULL) {
        return;
    }
    mPaletteBlend.mWhiteWeights = mColorOffset;
    mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    SetBillboardColor(*this, mVertexColor);
    if (mParam != NULL && mParam->mUseTint == 1) {
        color = mTintColor;
        blend = mTintAlpha;
        if (mFlashes != 0 && (MapAccess::mAccessMap != 0 ? MapAccess::mAccessMap->mDarkTintActive : 0) == 0) {
            list = mList;
            listBlend = list->mFlashBlend;
            // Weigh the two tints by their strengths.
            mixWeight = (listBlend << 14) / (listBlend + blend);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            listColor = list->mFlashColor;
            redDelta = listColor;
            redDelta &= 0x1f;
            redDelta -= red;
            redDelta *= mixWeight;
            redDelta >>= 14;
            mixedRed = red + redDelta;
            greenDelta = listColor;
            greenDelta &= 0x3e0;
            greenDelta >>= 5;
            greenDelta -= green;
            greenDelta *= mixWeight;
            greenDelta >>= 14;
            mixedGreen = green + greenDelta;
            blueDelta = (listColor & 0x7c00) >> 10;
            blueDelta -= blue;
            blueDelta *= mixWeight;
            blueDelta >>= 14;
            mixedBlue = blue + blueDelta;
            if (mixedRed > 31) {
                mixedRed = 31;
            } else if (mixedRed < 0) {
                mixedRed = 0;
            }
            if (mixedGreen > 31) {
                mixedGreen = 31;
            } else if (mixedGreen < 0) {
                mixedGreen = 0;
            }
            if (mixedBlue > 31) {
                mixedBlue = 31;
            } else if (mixedBlue < 0) {
                mixedBlue = 0;
            }
            color = (mixedBlue << 10) | (mixedRed | (mixedGreen << 5));
            if (blend > listBlend) {
                blend = (u8) blend;
            } else {
                blend = (u8) listBlend;
            }
        }
        mPaletteBlend.mTintColor = color;
        mPaletteBlend.mTintWeight = blend;
        mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    }
    position = GetPosition();
    Vec3 drawPos = *position;
    drawPos.y += mRiseOffset;
    SetBillboardPosition(*this, drawPos);
    SetZSortPolygonAttr(*this, 0, 0, 3, 1, mAlpha, 0);
    // A lying item sorts by its depth mode.
    if (mState != ITEM_STATE_IDLE) {
        DrawOrAddZSort(*this, drawPos.z, 3);
    } else if (mDesc->mDepthMode == 1) {
        DrawOrAddZSort(*this, drawPos.z, 3);
    } else if (mDesc->mDepthMode == 0) {
        DrawOrAddZSort(*this, drawPos.z - 0x1f4000, 3);
    }
}

void Item::func_v2(CollCommon *other) {
    if (other->mKindBits == 1) {
        PickUpItem(this, (Player *) other->mOwner);
    }
}

BOOL Item::TryTouch(s32 playerIndex, s32 mode) {
    Character::TryTouch(playerIndex, mode);
    return TRUE;
}

BOOL Item::TryStartTalkOrScript(s32 playerIndex) {
    if (Character::TryStartTalkOrScript(playerIndex) != FALSE) {
        return TRUE;
    }
    if (mParam->mTalkMessageId != 0 && IsCharacterOnScreen(this) != FALSE && gMissionState != NULL) {
        gModeMgr->StartTalk(playerIndex, mParam->mTalkMessageId, this);
        return TRUE;
    }
    return FALSE;
}

void Item::UpdateTouchArea() {
    if (MapAccess::mAccessMap != 0) {
        ScreenPoint screenPosition = GetMapScreenPosition(&this->MapAccess::mAccessMap, GetPosition());
        TPTarget::mScreenX = screenPosition.mX;
        TPTarget::mScreenY = screenPosition.mY;
        TPTarget::mTouchDepth = GetPosition()->z;
    }
}

void GiveItemToPlayer(Item *item, Player *player) {
    s32 playerIndex;
    s32 healAmount;
    PlayerRecord *record;
    PlayerRecord *healedRecord;
    playerIndex = player->GetCharacterPartyIndex();
    record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]];
    SetItemObtained(record, item->GetCharacterId());
    if (item->mParam->mRestoresHp == 1) {
        healAmount = item->mParam->mHealAmount;
        GetPlayerCharacter(&gGameData->mParties[playerIndex])->GetPosition();
        HSN::FgmHandle handle;
        handle.HSN::FgmHandle::Play(0x38);
        healedRecord = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]];
        SetHp(healedRecord, healedRecord->mHp + healAmount);
        SetMenuHpGaugeHp(gMenuMgr, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]].mHp);
    }
}

void PickUpItem(Item *item, Player *player) {
    s32 pickupKind;
    s32 playerIndex;
    ModeMgr *mode;
    item->mFlags &= ~COLLISION_FLAG_ENABLED;
    pickupKind = item->mParam->mPickUpKind;
    if (pickupKind == 0) {
        GiveItemToPlayer(item, player);
        item->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
        item->mState = 3;
        item->mStateFrames = 0;
    } else if (pickupKind == 1) {
        GiveItemToPlayer(item, player);
        SetCharacterHandle(&item->mCollector, player);
        item->mRiseVelocity = 0x200;
        item->mRiseOffset = 0;
        item->mState = ITEM_STATE_RISE_TO_COLLECTOR;
        item->mStateFrames = 0;
    } else if (pickupKind == 2) {
        GiveItemToPlayer(item, player);
        item->mState = 4;
        item->mStateFrames = 0;
        mode = gModeMgr;
        playerIndex = player->GetCharacterPartyIndex();
        mode->RequestItem(playerIndex, item->GetCharacterId());
        item->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
    }
}

MapItemList::MapItemList() {
    mHead = NULL;
    mFlashColor = 0x7fff;
    mFlashBlend = 0;
    mFlashTimer = 0;
}

MapItemList::~MapItemList() {
    while (mHead != NULL) {
        delete mHead;
    }
}

void UpdateAllItems(MapItemList *list) {
    Item *item;
    for (item = list->mHead; item != NULL; item = item->mNext) {
        item->UpdateCurrentState();
    }
    for (item = list->mHead; item != NULL; item = item->mNext) {
        item->UpdateCollisionPosition();
    }
}

void AnimateAllItems(MapItemList *list) {
    Item *item;
    UpdateItemFlash(list);
    for (item = list->mHead; item != NULL; item = item->mNext) {
        item->UpdateAnim();
    }
}

void DrawAllItems(MapItemList *list) {
    Item *item;
    for (item = list->mHead; item != NULL; item = item->mNext) {
        item->DrawCharacter();
    }
}

// Turns the item flash on for 3 frames after every 301 frames off.
void UpdateItemFlash(MapItemList *list) {
    if (list->mFlashTimer > 0) {
        list->mFlashTimer--;
        return;
    }
    if (list->mFlashBlend != 0) {
        list->mFlashBlend = 0;
        list->mFlashTimer = 0x12c;
        return;
    }
    list->mFlashBlend = 31;
    list->mFlashTimer = 2;
}

ObjDescEntry **Item::GetObjDescs() {
    return mBillboardFiles;
}

void Item::UpdateMoveInput() {}

s32 Item::GetNameNo() {
    return mParam->mNameNo;
}

s32 Item::GetNoInKind() {
    return mItemId;
}

s32 Item::GetCharacterId() {
    return mItemId;
}

EffectOrbit::EffectOrbit() {
    mOrbitFrames = 0;
    mCount = 0;
}

EffectOrbit::~EffectOrbit() {
    StopEffectOrbit(this);
}

// Moves a character's orbiting effects: spiral in, circle, swell, fall in, ten frames apart.
void UpdateEffectOrbit(EffectOrbit *orbit) {
    s32 frame = orbit->mOrbitFrames;
    s32 remaining;
    s32 scale;
    s32 alpha;
    s32 rotation;
    EffectControl *effectObj;
    s32 i;
    s32 characterX;
    s32 characterZ;
    s32 framesLeft;
    EffectHandle *effect;
    u32 orbitEnd;
    s32 tableIndex;
    s32 growAngle;
    u16 angle;
    Vec3 position;
    Vec3 *source;
    u32 spiralEnd;
    s32 blend;
    for (i = 0; i < orbit->mCount; i++) {
        effect = &orbit->mSlots[i].mEffect;
        if (IsEffectAlive(effect) != FALSE && frame >= 0) {
            effectObj = FindFirstEffectBySerial(&GetCharacterHandleMap(&orbit->mCharacter)->mEffectMgr, effect);
            if (effectObj == NULL) {
                continue;
            }
            source = GetCharacterHandleMap(&orbit->mCharacter)->GetLookAt();
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            source = GetCharacterHandlePosition(&orbit->mCharacter);
            characterX = source->x;
            characterZ = source->z;
            position.z -= 0x1000;
            angle = i * orbit->mAngleSpacing;
            if (orbit->mCount == 2) {
                angle += 0xc000;
            }
            scale = 0x1000;
            alpha = 30;
            rotation = (u16) effectObj->mAngle;
            // Spiral inward while fading in.
            if (frame < 30) {
                remaining = 30 - frame;
                angle += ((u32) (remaining * remaining) << 20) >> 16;
                tableIndex = (angle >> 4) << 1;
                position.x += MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex], remaining * remaining * 0x40 + 0x8000);
                position.z -=
                    MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex + 1], remaining * remaining * 0x40 + 0x8000);
                alpha = (u16) ((frame * 30) / 30);
                rotation = ((u32) remaining << 27) >> 16;
                orbit->mSpiralEndFrame = orbit->mOrbitFrames + 1;
                if (frame == 29) {
                    orbit->mFgm.Play(0x12);
                }
            } else {
                spiralEnd = orbit->mSpiralEndFrame;
                if (frame < spiralEnd + 50) {
                    // Hold the circle.
                    tableIndex = (angle >> 4) << 1;
                    position.x += (s32) ((((s64) gSinCosTable[tableIndex] << 15) + 0x800) >> 12);
                    position.z -= (s32) ((((s64) gSinCosTable[tableIndex + 1] << 15) + 0x800) >> 12);
                    rotation = 0;
                } else {
                    orbitEnd = spiralEnd;
                    orbitEnd += 60;
                    if (frame < orbitEnd) {
                        tableIndex = (angle >> 4) << 1;
                        position.x += (s32) ((((s64) gSinCosTable[tableIndex] << 15) + 0x800) >> 12);
                        position.z -= (s32) ((((s64) gSinCosTable[tableIndex + 1] << 15) + 0x800) >> 12);
                        // Swell once and shrink back.
                        growAngle = (u16) ((((s32) orbitEnd - frame) << 15) / 10);
                        growAngle = growAngle >> 4;
                        scale = 0x1000;
                        scale += gSinCosTable[growAngle * 2];
                        rotation = (u16) (rotation - 0x800);
                    } else if (frame < spiralEnd + 100) {
                        // Close in on the character and shrink.
                        framesLeft = (spiralEnd + 100) - frame;
                        tableIndex = (angle >> 4) << 1;
                        position.x += (s32) ((((s64) gSinCosTable[tableIndex] << 15) + 0x800) >> 12);
                        position.z -= (s32) ((((s64) gSinCosTable[tableIndex + 1] << 15) + 0x800) >> 12);
                        blend = 40 - framesLeft;
                        position.x = (position.x * framesLeft + characterX * blend) / 40;
                        position.z = (position.z * framesLeft + (characterZ - 0x1000) * blend) / 40;
                        scale = (framesLeft << 12) / 40;
                        rotation = (u16) (rotation - 0x800);
                    }
                }
            }
            SetEffectPos(effect, &position);
            SetEffectUniformScale(effect, scale);
            SetEffectAlphaMax(&orbit->mSlots[i].mEffect, alpha);
            effectObj->mAngle = rotation;
            if (frame == orbit->mSpiralEndFrame + 100) {
                StopEffect(effect);
            }
        }
        angle = angle + orbit->mAngleSpacing;
        frame -= 10;
    }
    orbit->mOrbitFrames = orbit->mOrbitFrames + 1;
}

void StartEffectOrbit(EffectOrbit *orbit, Character *character, u32 count) {
    u32 i;
    s32 spawnArg;
    EffectHandle effect;
    EffectEmitter *spawned;
    EffectOrbitSlot *slot;
    s32 viewCull;
    s32 alphaMax;
    s32 viewCullAgain;
    if (count > 20) {
        count = 20;
    }
    StopEffectOrbit(orbit);
    orbit->mCount = count;
    orbit->mAngleSpacing = 0x10000 / count;
    SetCharacterHandle(&orbit->mCharacter, character);
    i = 0;
    orbit->mOrbitFrames = i;
    orbit->mSpiralEndFrame = i;
    spawnArg = 0;
    viewCull = 0;
    alphaMax = 0;
    viewCullAgain = 0;
    for (; i < count; i++) {
        spawned = SpawnEffect(&GetCharacterHandleMap(&orbit->mCharacter)->mEffectMgr, 0x132, NULL, NULL, NULL, NULL,
                              0xffff, spawnArg, spawnArg, 6);
        SetEffectHandle(&effect, spawned);
        slot = &orbit->mSlots[i];
        slot->mEffect = effect;
        SetEffectViewCull(&slot->mEffect, viewCull);
        SetEffectAlphaMax(&slot->mEffect, alphaMax);
        SetEffectViewCull(&slot->mEffect, viewCullAgain);
    }
}

BOOL IsEffectOrbitFinished(EffectOrbit *orbit) {
    s16 count = orbit->mCount;
    if (count == 0) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= orbit->mSpiralEndFrame + 100 + (count - 1) * 10) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsEffectOrbitPast60Frames(EffectOrbit *orbit) {
    if (IsEffectOrbitFinished(orbit)) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= 60) {
        return TRUE;
    }
    return FALSE;
}

void StopEffectOrbit(EffectOrbit *orbit) {
    u32 i;
    EffectOrbitSlot *slot;
    for (i = 0; i < 20; i++) {
        slot = &orbit->mSlots[i];
        if (IsEffectAlive(&slot->mEffect)) {
            StopEffect(&slot->mEffect);
        }
    }
}
