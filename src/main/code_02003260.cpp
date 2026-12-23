#include "main/code_02005c60.h"
#include "main/code_02005dd4.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_0200f410.h"
#include "main/code_020148d4.h"
#include "main/code_02006e80.h"
#include "main/code_02002398.h"
#include "main/code_020058f0.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020075cc.h"
#include "main/code_0201c21c.h"
#include "main/code_020021e8.h"
#include "main/code_0200568c.h"
#include "main/code_02047210.h"
#include "main/code_02007818.h"
#include "main/code_020346f0.h"

u16 gConditionTintPhase;
CharacterMgr *gCharacterMgr;

const OutlineColorPulse gOutlinePulseColors[5] = {
    {0x7fff, 0x001f, 60}, {0x7fff, 0x7fe0, 60}, {0x7fff, 0x027f, 30}, {0x7fff, 0x03e0, 60}, {0x280a, 0x7fff, 30},
};

BOOL IsCharacterShownOnMap(Character *character) {
    if (gMissionState != NULL) {
        if (GetVariable(gMissionState, 0x1000d6) == 1) {
            return FALSE;
        }
    }
    if ((character->mCharacterFlags & CHARACTER_FLAG_NOT_SHOWN_ON_MAP) == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 Character::GetMapIconKind() {
    u32 flags;
    if (IsCharacterShownOnMap(this) != FALSE) {
        if ((mCharacterFlags & 0x400000) != 0) {
            return 7;
        }
        if (HasMapIcon() != FALSE) {
            flags = mCharacterFlags;
            if ((flags & 0x4000000) != 0) {
                return 2;
            }
            if ((flags & 0x8000000) != 0) {
                return 4;
            }
            if ((flags & 0x10000000) != 0) {
                return 3;
            }
            if ((flags & 0x20000000) != 0) {
                return 5;
            }
            if (GetCharacterKind() == 1) {
                return 1;
            }
            if (GetCharacterKind() == 2) {
                return 2;
            }
            if (GetCharacterKind() == 4) {
                return 4;
            }
            if (GetCharacterKind() == 3) {
                return 3;
            }
            if (GetCharacterKind() == 5) {
                return 5;
            }
        }
    }
    return 0;
}

void SetCharacterAnimPaused(Character *character, s32 paused) {
    if (paused != 0) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_ANIM_ADVANCES;
    } else {
        character->mCharacterFlags |= CHARACTER_FLAG_ANIM_ADVANCES;
    }
}

s32 SetCharacterAnim(Character *character, u32 facing, s32 force) {
    if ((character->mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) != 0 || force != 0) {
        SetAnim(&character->mAnim, character->mData, facing);
        character->mFacing = facing;
        character->mAnimWritten = 1;
    }
    return 1;
}

s32 Control::GetScriptControlId() {
    return 0;
}

s32 GetCharacterControlScriptId(Character *character) {
    if (character->mScriptControl != NULL) {
        return character->mScriptControl->GetScriptControlId();
    }
    return 0;
}

Character *DeleteCharacterClear(Character *character) {
    *(const void **) character = gCharacterClearVtable;
    *(const void **) &(Billboard &) *character = gCharacterClearBillboardVtable;
    *(const void **) &(CollCommon &) *character = gCharacterClearCollCommonVtable;
    *(const void **) &(TPTarget &) *character = gCharacterClearTPTargetVtable;
    DestructCharacter(character);
    return character;
}

ClearedCharacterHandle::ClearedCharacterHandle() {
    mCharacter = 0;
}

// Destroys a ControlClear in place and marks its slot unused.
void DeleteControlClear(Unk02003260B *control) {
    *(const void **) control = gControlClearVtable;
    *(const void **) control = gControlVtable;
    control->mInUse = 0;
}

CharacterMgr::CharacterMgr(u32 characterCount)
    : mCharacterCount(characterCount), mUsedHead(0), mFreeHead(0), mUnk_24(0), mUnk_28(-1) {
    u32 i;
    u32 j;
    Player *character;
    Player *characters;
    Unk02003260B *control;
    Unk02003260B *controls;
    s32 k;
    Map *map;

    __cxa_vec_ctor(mOutlinePaletteVram, 5, 12, (void (*)(void *)) ConstructTextureVram,
                   (void (*)(void *)) DestructTextureVram);
    gCharacterMgr = this;
    mCharacters = (Player *) AllocBlock(mCharacterCount * 0x920);
    characters = mCharacters;
    map = NULL;
    for (i = 0; i < mCharacterCount; i++) {
        character = characters + i;
        new (character) CharacterClear(map);
        delete character;
    }
    mCharacterHandles = new ClearedCharacterHandle[mCharacterCount];
    mIdCacheHandles = new ClearedCharacterHandle[8];
    mIdCacheIndex = 0;
    mControls = (Unk02003260B *) AllocBlock(mCharacterCount * 0x74);
    controls = mControls;
    for (j = 0; j < mCharacterCount; j++) {
        control = controls + j;
        new (control) ControlClear;
        if (control != NULL) {
            control->vfunc_04();
        }
    }
    for (k = 0; k < 5; k++) {
        SetColorFadeValue(&mOutlineFades[k], gOutlinePulseColors[k].mFirstColor, 31);
    }
}

CharacterMgr::~CharacterMgr() {
    gCharacterMgr = NULL;
    FreeBlock(mCharacters);
    FreeBlock(mIdCacheHandles);
    FreeBlock(mCharacterHandles);
    FreeBlock(mControls);
    __cxa_vec_cleanup(mOutlinePaletteVram, 5, 12, (void (*)(void *)) DestructTextureVram);
}

void AddActiveCharacter(CharacterMgr *mgr, Character *character) {
    character->mMgrPrev = NULL;
    if (mgr->mUsedHead == NULL) {
        character->mMgrNext = NULL;
    } else {
        character->mMgrNext = mgr->mUsedHead;
        mgr->mUsedHead->mMgrPrev = character;
    }
    mgr->mUsedHead = character;
}

void AddFreeCharacter(CharacterMgr *mgr, Character *character) {
    character->mMgrPrev = NULL;
    if (mgr->mFreeHead == NULL) {
        character->mMgrNext = NULL;
    } else {
        character->mMgrNext = mgr->mFreeHead;
        mgr->mFreeHead->mMgrPrev = character;
    }
    mgr->mFreeHead = character;
}

void UnlinkCharacter(CharacterMgr *mgr, Character *character) {
    if (mgr->mUsedHead == character) {
        mgr->mUsedHead = character->mMgrNext;
    }
    if (mgr->mFreeHead == character) {
        mgr->mFreeHead = character->mMgrNext;
    }
    if (character->mMgrPrev != NULL) {
        character->mMgrPrev->mMgrNext = character->mMgrNext;
    }
    if (character->mMgrNext != NULL) {
        character->mMgrNext->mMgrPrev = character->mMgrPrev;
    }
}

static inline BOOL IsCharacterNearView(Character *character, MapCamera *view) {
    Vec3 offset;
    Vec3 center;
    Vec3 *position;

    position = character->GetPosition();
    offset = *position;
    if (view->mEnabled == 0) {
        return FALSE;
    }
    offset.y = 0;
    const Vec3 &focus = GetCameraLookAt(view);
    center = focus;
    SubtractFromVec(&offset, center);
    if ((offset.x < 0 ? -offset.x : offset.x) < 0x1f400 && (offset.z < 0 ? -offset.z : offset.z) < 0x1f400) {
        return TRUE;
    }
    return FALSE;
}

void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount) {
    Character *updated;
    Character *checked;
    s32 i;
    BOOL near;

    gConditionTintPhase++;
    if (gConditionTintPhase > 0x9b) {
        gConditionTintPhase = 0;
    }
    UpdateOutlinePalettes(mgr);
    updated = mgr->mUsedHead;
    while (updated != NULL) {
        Character *next = updated->mMgrNext;
        if ((updated->mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
            delete updated;
        }
        updated = next;
    }
    checked = mgr->mUsedHead;
    while (checked != NULL) {
        Character *next = checked->mMgrNext;
        near = FALSE;
        for (i = 0; i < viewCount; i++) {
            if (views[i].mEnabled != 0) {
                if (IsCharacterNearView(checked, &views[i]) != FALSE) {
                    near = TRUE;
                    break;
                }
            }
        }
        if (near != FALSE) {
            checked->mCharacterFlags |= CHARACTER_FLAG_NEAR_VIEW;
        } else {
            checked->mCharacterFlags &= ~CHARACTER_FLAG_NEAR_VIEW;
        }
        checked = next;
    }
}

Character *TakeFreeCharacter(CharacterMgr *mgr) {
    Character *character;

    character = mgr->mFreeHead;
    if (character != NULL) {
        UnlinkCharacter(mgr, character);
        return character;
    }
    return NULL;
}

u8 Control::IsInUse() {
    return mInUse;
}

Unk02003260B *FindFreeControl(CharacterMgr *mgr) {
    Unk02003260B *controls;
    u32 i;
    Unk02003260B *control;

    controls = mgr->mControls;
    for (i = 0; i < mgr->mCharacterCount; i++) {
        control = controls + i;
        if (control->vfunc_18() == 0) {
            return control;
        }
    }
    return NULL;
}

s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Character *character) {
    CharacterHandle *handle;
    u32 i;
    s32 freeIndex;
    Character *none;
    s32 zero;

    handle = mgr->mCharacterHandles;
    i = 0;
    freeIndex = -1;
    none = NULL;
    zero = 0;
    for (; i < mgr->mCharacterCount; i++, handle++) {
        if (IsCharacterHandleValid(handle) != FALSE) {
            Character *other;
            other = handle->GetCharacter();
            if (other == character) {
                return i;
            }
        } else if (freeIndex == ~zero) {
            freeIndex = i;
        }
    }
    if (freeIndex != -1) {
        SetCharacterHandle(mgr->mCharacterHandles + freeIndex, character);
        return freeIndex;
    }
    return -1;
}

Character *FindCharacter(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    s32 i;
    Character *character;

    if (characterId == -1) {
        return NULL;
    }
    if (characterId >= 0x4000) {
        handle = mgr->mIdCacheHandles;
        for (i = 0; i < 8; i++) {
            if (IsCharacterHandleValid(handle) != FALSE && characterId == GetCharacterHandleSpawnCharacterId(handle)) {
                return handle->GetCharacter();
            }
        }
        for (character = mgr->mUsedHead; character != NULL; character = character->mMgrNext) {
            if (characterId == character->mSpawnCharacterId) {
                break;
            }
        }
        if (character != NULL) {
            SetCharacterHandle(mgr->mIdCacheHandles + mgr->mIdCacheIndex, character);
            mgr->mIdCacheIndex++;
            if (mgr->mIdCacheIndex >= 8) {
                mgr->mIdCacheIndex = 0;
            }
        }
        return character;
    }
    if (IsCharacterHandleValid(&mgr->mCharacterHandles[characterId]) != FALSE) {
        handle = &mgr->mCharacterHandles[characterId];
        return handle->GetCharacter();
    }
    return NULL;
}

s32 SpawnKind2Character(CharacterMgr *mgr, u32 characterId, Vec3 *position) {
    Map *map;
    PlayerMemberRecord params;
    u16 zeroes[6];
    u16 spawnId;
    Character *character;

    map = FindMapAtPosition(position);
    if (map != NULL) {
        spawnId = 0;
        if (characterId >= 0x4000) {
            spawnId = characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            params.mPlayerKind = 2;
            params.mRideKind = 0;
            __clear(zeroes, 12);
            params.mStatusValues.mValues[0] = zeroes[0];
            params.mStatusValues.mValues[1] = zeroes[1];
            params.mStatusValues.mValues[2] = zeroes[2];
            params.mStatusValues.mValues[3] = zeroes[3];
            params.mStatusValues.mValues[4] = zeroes[4];
            params.mStatusValues.mValues[5] = zeroes[5];
            params.mPlayerIndex = -1;
            params.mIds.mPlayerIdOrDataIndex = characterId;
            params.mIds.mCharacterIndex = -1;
            params.mIds.mSpawnId = -1;
            params.mPosition.mVec = *position;
            params.mHeading = 0;
            character = new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
            if (spawnId != 0) {
                character->mSpawnCharacterId = spawnId;
            }
            return FindOrAddCharacterHandle(mgr, character);
        }
    }
    return -1;
}

// Returns the handle index of a match, from the handles or else the characters, adding one if needed; or -1.
s32 FindKind2Character(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Character *character;
    u32 j;
    Player *characters;

    // High ids name one spawned character; low ids are a character id, which several can share.
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 2 &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 2 &&
                spawnId == character->mSpawnCharacterId) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 2 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 2 &&
                characterId == character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

// Returns the handle index of a match, from the handles or else the characters, adding one if needed; or -1.
s32 FindYakumono(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Character *character;
    u32 j;
    Player *characters;

    // High ids name one spawned character; low ids are a character id, which several can share.
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 5 &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 5 &&
                spawnId == character->mSpawnCharacterId) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 5 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 5 &&
                characterId == character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

// Returns the handle index of the first matching Yakumono closer to the point than the radius, or -1.
s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius) {
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        // The radius is given in eighths of a map unit.
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Player *characters;
        u32 j;
        Character *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 5 &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 5 &&
                spawnId == character->mSpawnCharacterId) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->GetPosition();
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    } else {
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Player *characters;
        u32 j;
        Character *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == 5 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == 5 &&
                characterId == character->GetCharacterId()) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->GetPosition();
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    }
    return -1;
}
