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

#pragma thumb on

static const ObjDescName gItemObjDescNames[2] = {{0, "standObjDesc"}, {1, "openObjDesc"}};

static inline s32 func_020b0838_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

enum Unk020b0364A { Unk020b0364A_0 };
Item::Item(MapObjectSpawnParams *spawn, Map *map, Unk02003260A *collector) : Character(map) {
    MapItemList *list;
    ItemTable *table;
    ItemParam *entry;
    Unk020f4fc8D *data;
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
    mState = 0;
    mMapId = spawn->mSpawnMapId;
    mSpawnId = spawn->mSpawnId;
    mStateFrames = 0;
    mFlashes = 1;
    mMadeForCollector = 0;
    mCollector.mCharacter = 0;
    mRiseVelocity = 0;
    mRiseOffset = 0;
    if (map != NULL) {
        list = &(map)->mItemList;
        mNext = list->mUnk_0000;
        if (mNext != NULL) {
            mNext->mUnk_488 = (Unk02003260A *) this;
        }
        mPrev = NULL;
        mList = list;
        list->mUnk_0000 = (Unk02003260A *) this;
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
    Unk020b0364A dataIndex = (Unk020b0364A) mItemId;
    data = gItemTable->mParams[(s32) dataIndex - 1].mDesc;
    if (data != NULL) {
        path = data->mDataFileName;
    } else {
        path = NULL;
    }
    InitFile(&file);
    if (OpenCompressibleFile(&file, path) == 0) {
        path = "item/test.dat";
    }
    if (func_020b0838_inline(&file) != 0) {
        FS_CloseFile(&file);
    }
    if (path != NULL) {
        if (LoadObjDescEntries((CachedDataFileRef *) &mUnk_45c, path, gItemObjDescNames, 2, GetObjDescs()) != 0) {
            billboardFiles = GetObjDescs();
            AllocBillboardDescTexture(this, billboardFiles, 2, 1);
        } else {
            goto l1;
        }
    } else {
    l1:
        for (i = 0; i < 2; i++) {
            mBillboardFiles[i] = NULL;
        }
    }
    SetBillboardColor(((u8 *) this + 8), 0x7fff);
    if (mDesc != NULL && mDesc->mUnk_04 != 0) {
        mPaletteRow = mDesc->mUnk_04;
    }
    mTurnPerFrame = 0x3244;
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
    SetPosition(&spawn->mPosition);
    mUnk_390.x = spawn->mPosition.x;
    mUnk_390.y = spawn->mPosition.y;
    mUnk_390.z = spawn->mPosition.z;
    mFacingMode = 0;
    SetCharacterObjDesc(this, 0);
    mCharacterFlags |= 0x10;
    if (GetItemCollisionRadius(this) > 0) {
        mBodyRadiusScale = 0x1000;
        mBodyRadius = GetItemCollisionRadius(this) << 9;
        mTargetMask = 1;
        mFlags |= COLLISION_FLAG_ENABLED;
    } else {
        mFlags &= ~COLLISION_FLAG_ENABLED;
    }
    ((TPTarget *) ((u8 *) this + 0x344))->func_v2((s32) this);
    TPTarget::mTouchPriority = 4;
    if (mDesc != NULL) {
        switch (mDesc->mTouchShape) {
            case 0:
            default:
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 0);
                TPTarget::mTouchFlags &= ~2;
                break;
            case 1:
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 1);
                TPTarget::mTouchFlags |= 2;
                {
                    s32 x = (u32) mDesc->mTouchWidth >> 1;
                    TPTarget::mTouchShape = 0;
                    *(s32 *) &this->TPTarget::mTouchExtentX = x;
                }
                break;
            case 2:
                SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 1);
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
        SetTouchListed((TPTarget *) ((u8 *) this + 0x344), 0);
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
        mState = 2;
    }
}

Item::~Item() {
    if (mList != NULL) {
        if (mPrev != NULL) {
            mPrev->mNextCharacter = mNext;
        }
        if (mNext != NULL) {
            mNext->mUnk_488 = mPrev;
        }
        if (mList->mUnk_0000 == (Unk02003260A *) this) {
            mList->mUnk_0000 = mNext;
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

void Item::func_020023b8() {
    Vec3 flyPos;
    Vec3 homePos;
    Vec3 flyFrom;
    Vec3 flyBase;
    Vec3 homeFrom;
    Vec3 homeBase;
    Vec3 *position;
    s32 divisor;
    s32 touchable;
    if (mMadeForCollector == 0 && MapAccess::mUnk_00 != 0) {
        if (MapAccess::mUnk_00->mDarkTintActive != 0) {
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
    UpdateCharacterTintAndEffects((UnkStruct_02007bc4 *) this);
    UpdateCharacterVelocity((UnkStruct_02007bc4 *) this);
    switch (mState) {
        case 1: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != 0) {
                mRiseOffset += mRiseVelocity;
                mRiseVelocity -= 17;
                position = GetCharacterHandlePosition(&mCollector);
                flyPos.x = position->x;
                flyPos.y = position->y;
                flyPos.z = position->z;
                flyPos.y += 0x4000;
                position = vfunc_08();
                flyFrom.x = position->x;
                flyFrom.y = position->y;
                flyFrom.z = position->z;
                SubtractFromVec(&flyPos, &flyFrom);
                DivideVec(&flyPos, 0x2000);
                position = vfunc_08();
                flyBase.x = position->x;
                flyBase.y = position->y;
                flyBase.z = position->z;
                AddToVec(&flyPos, &flyBase);
                SetPosition(&flyPos);
            } else {
                mCharacterFlags |= 4;
                mState = 3;
            }
            mStateFrames++;
            break;
        }
        case 2: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != 0) {
                divisor = (60 - mStateFrames) << 12;
                position = GetCharacterHandlePosition(&mCollector);
                homePos.x = position->x;
                homePos.y = position->y;
                homePos.z = position->z;
                homePos.y += 0x5000;
                position = vfunc_08();
                homeFrom.x = position->x;
                homeFrom.y = position->y;
                homeFrom.z = position->z;
                SubtractFromVec(&homePos, &homeFrom);
                DivideVec(&homePos, divisor);
                position = vfunc_08();
                homeBase.x = position->x;
                homeBase.y = position->y;
                homeBase.z = position->z;
                AddToVec(&homePos, &homeBase);
                SetPosition(&homePos);
            } else {
                mState = 4;
            }
            mStateFrames++;
            break;
        }
        case 0:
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
    if ((flags & 3) == 0) {
        return;
    }
    if ((flags & 0xe000) != 0) {
        return;
    }
    if (mDesc == NULL) {
        return;
    }
    mPaletteBlend.mWhiteWeights = mUnk_40c;
    mDrawFlags |= 0x100;
    SetBillboardColor(((u8 *) this + 8), mVertexColor);
    if (mParam != NULL && mParam->mUseTint == 1) {
        color = mTintColor;
        blend = mTintAlpha;
        if (mFlashes != 0 && (MapAccess::mUnk_00 != 0 ? MapAccess::mUnk_00->mDarkTintActive : 0) == 0) {
            list = mList;
            listBlend = list->mUnk_0006;
            mixWeight = (listBlend << 14) / (listBlend + blend);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            listColor = list->mUnk_0004;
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
        mDrawFlags |= 0x100;
    }
    position = vfunc_08();
    Vec3 drawPos = *position;
    drawPos.y += mRiseOffset;
    SetBillboardPosition(((u8 *) this + 8), &drawPos);
    SetZSortPolygonAttr((ZSort *) ((u8 *) this + 8), 0, 0, 3, 1, mAlpha, 0);
    if (mState != 0) {
        DrawOrAddZSort(((u8 *) this + 8), drawPos.z, 3);
    } else if (mDesc->mDepthMode == 1) {
        DrawOrAddZSort(((u8 *) this + 8), drawPos.z, 3);
    } else if (mDesc->mDepthMode == 0) {
        DrawOrAddZSort(((u8 *) this + 8), drawPos.z - 0x1f4000, 3);
    }
}

void Item::func_v2(CollCommon *b) {
    if (b->mKindBits == 1) {
        PickUpItem(this, (UnkStruct_02007bc4 *) b->mOwner);
    }
}

s32 Item::TryTouch(s32 a, s32 b) {
    Character::TryTouch(a, b);
    return 1;
}

s32 Item::TryStartTalkOrScript(s32 a) {
    if (Character::TryStartTalkOrScript(a) != 0) {
        return 1;
    }
    if (mParam->mTalkMessageId != 0 && IsCharacterOnScreen(this) != 0 && gMissionState != 0) {
        gModeMgr->vfunc_30(a, mParam->mTalkMessageId, this);
        return 1;
    }
    return 0;
}

void Item::UpdateTouchArea() {
    if (MapAccess::mUnk_00 != 0) {
        Unk02040018F t = GetMapScreenPosition(&this->MapAccess::mUnk_00, vfunc_08());
        TPTarget::mScreenX = t.mX;
        TPTarget::mScreenY = t.mY;
        TPTarget::mTouchDepth = vfunc_08()->z;
    }
}

void GiveItemToPlayer(Item *item, UnkStruct_02007bc4 *player) {
    s32 playerIndex;
    s32 healAmount;
    PlayerRecord *record;
    PlayerRecord *healedRecord;
    playerIndex = player->GetCharacterPartyIndex();
    record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]];
    SetItemObtained(record, item->GetCharacterId());
    if (item->mParam->mRestoresHp == 1) {
        healAmount = item->mParam->mHealAmount;
        GetPlayerCharacter(&gGameData->mParties[playerIndex])->vfunc_130();
        HSN::FgmHandle handle;
        handle.HSN::FgmHandle::Play(0x38);
        healedRecord = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]];
        SetHp(healedRecord, healedRecord->mHp + healAmount);
        func_02070884(data_020f4724, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]].mHp);
    }
}

void PickUpItem(Item *item, UnkStruct_02007bc4 *player) {
    s32 pickupKind;
    s32 playerIndex;
    UnkStruct_020f18c8 *mode;
    item->mFlags &= ~COLLISION_FLAG_ENABLED;
    pickupKind = item->mParam->mPickUpKind;
    if (pickupKind == 0) {
        GiveItemToPlayer(item, player);
        item->mCharacterFlags |= 4;
        item->mState = 3;
        item->mStateFrames = 0;
    } else if (pickupKind == 1) {
        GiveItemToPlayer(item, player);
        SetCharacterHandle(&item->mCollector, player);
        item->mRiseVelocity = 0x200;
        item->mRiseOffset = 0;
        item->mState = 1;
        item->mStateFrames = 0;
    } else if (pickupKind == 2) {
        GiveItemToPlayer(item, player);
        item->mState = 4;
        item->mStateFrames = 0;
        mode = gModeMgr;
        playerIndex = player->GetCharacterPartyIndex();
        mode->vfunc_61(playerIndex, item->GetCharacterId());
        item->mCharacterFlags |= 4;
    }
}

MapItemList::MapItemList() {
    mUnk_0000 = NULL;
    mUnk_0004 = 0x7fff;
    mUnk_0006 = 0;
    mUnk_0008 = 0;
}

MapItemList::~MapItemList() {
    while (mUnk_0000 != NULL) {
        if (mUnk_0000 != NULL) {
            mUnk_0000->vfunc_04();
        }
    }
}

void UpdateAllItems(MapItemList *list) {
    Unk02003260A *item;
    for (item = list->mUnk_0000; item != NULL; item = item->mNextCharacter) {
        item->vfunc_ac();
    }
    for (item = list->mUnk_0000; item != NULL; item = item->mNextCharacter) {
        item->vfunc_108();
    }
}

void func_020afacc(MapItemList *list) {
    Unk02003260A *item;
    UpdateItemFlash(list);
    for (item = list->mUnk_0000; item != NULL; item = item->mNextCharacter) {
        item->vfunc_114();
    }
}

void DrawAllItems(MapItemList *list) {
    Unk02003260A *item;
    for (item = list->mUnk_0000; item != NULL; item = item->mNextCharacter) {
        item->vfunc_118();
    }
}

// Turns the item flash on for 3 frames after every 301 frames off.
void UpdateItemFlash(MapItemList *list) {
    if (list->mUnk_0008 > 0) {
        list->mUnk_0008--;
        return;
    }
    if (list->mUnk_0006 != 0) {
        list->mUnk_0006 = 0;
        list->mUnk_0008 = 0x12c;
        return;
    }
    list->mUnk_0006 = 31;
    list->mUnk_0008 = 2;
}

ObjDescEntry **Item::GetObjDescs() {
    return mBillboardFiles;
}

void Item::UpdateMoveInput() {}

s32 Item::GetSpeciesNo() {
    return mParam->mNameNo;
}

s32 Item::GetNoInKind() {
    return mItemId;
}

s32 Item::GetCharacterId() {
    return mItemId;
}

Unk020af558A::Unk020af558A() {
    mOrbitFrames = 0;
    mCount = 0;
}

Unk020af558A::~Unk020af558A() {
    StopEffectOrbit(this);
}

void UpdateEffectOrbit(Unk020af558A *orbit) {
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
    Unk020655e0C *effect;
    u32 orbitEnd;
    s32 tableIndex;
    s32 growAngle;
    u16 angle;
    Vec3 position;
    Vec3 *source;
    u32 spiralEnd;
    s32 blend;
    for (i = 0; i < orbit->mCount; i++) {
        effect = &orbit->mSlots[i].mUnk_00_b;
        if (IsEffectAlive(effect) != 0 && frame >= 0) {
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
            if (frame < 30) {
                remaining = 30 - frame;
                angle += ((u32) (remaining * remaining) << 20) >> 16;
                tableIndex = (angle >> 4) << 1;
                position.x +=
                    MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex], ((s64) (remaining * remaining * 0x40 + 0x8000)));
                position.z -= MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex + 1],
                                                      ((s64) (remaining * remaining * 0x40 + 0x8000)));
                alpha = (u16) ((frame * 30) / 30);
                rotation = ((u32) remaining << 27) >> 16;
                orbit->mSpiralEndFrame = orbit->mOrbitFrames + 1;
                if (frame == 29) {
                    orbit->mFgm.Play(0x12);
                }
            } else {
                spiralEnd = orbit->mSpiralEndFrame;
                if ((u32) frame < spiralEnd + 50) {
                    tableIndex = (angle >> 4) << 1;
                    position.x += (s32) ((((s64) gSinCosTable[tableIndex] << 15) + 0x800) >> 12);
                    position.z -= (s32) ((((s64) gSinCosTable[tableIndex + 1] << 15) + 0x800) >> 12);
                    rotation = 0;
                } else {
                    orbitEnd = spiralEnd;
                    orbitEnd += 60;
                    if ((u32) frame < orbitEnd) {
                        tableIndex = (angle >> 4) << 1;
                        position.x += (s32) ((((s64) gSinCosTable[tableIndex] << 15) + 0x800) >> 12);
                        position.z -= (s32) ((((s64) gSinCosTable[tableIndex + 1] << 15) + 0x800) >> 12);
                        growAngle = (u16) ((((s32) orbitEnd - frame) << 15) / 10);
                        growAngle = growAngle >> 4;
                        scale = 0x1000;
                        scale += gSinCosTable[growAngle * 2];
                        rotation = (u16) (rotation - 0x800);
                    } else if ((u32) frame < spiralEnd + 100) {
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
            SetEffectAlphaMax(&orbit->mSlots[i].mUnk_00_b, alpha);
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

void StartEffectOrbit(Unk020af558A *orbit, Unk02003260A *character, u32 count) {
    u32 i;
    s32 spawnArg;
    Unk0206a318C effect;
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
        SetEffectViewCull(&slot->mUnk_00_b, viewCull);
        SetEffectAlphaMax(&slot->mUnk_00_b, alphaMax);
        SetEffectViewCull(&slot->mUnk_00_b, viewCullAgain);
    }
}

BOOL IsEffectOrbitFinished(Unk020af558A *orbit) {
    s16 count = orbit->mCount;
    if (count == 0) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= orbit->mSpiralEndFrame + 100 + (count - 1) * 10) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsEffectOrbitPast60Frames(Unk020af558A *orbit) {
    if (IsEffectOrbitFinished(orbit)) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= 60) {
        return TRUE;
    }
    return FALSE;
}

void StopEffectOrbit(Unk020af558A *orbit) {
    u32 i;
    EffectOrbitSlot *slot;
    for (i = 0; i < 20; i++) {
        slot = &orbit->mSlots[i];
        if (IsEffectAlive(&slot->mUnk_00_b)) {
            StopEffect(&slot->mEffect);
        }
    }
}
