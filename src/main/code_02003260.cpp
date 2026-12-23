#include "main/code_02005c60.h"
#include "main/code_02005dd4.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_0200f410.h"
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

u16 data_020f1880;
CharacterMgr *gCharacterMgr;

const OutlineColorPulse data_020dc6ac[5] = {
    {0x7fff, 0x001f, 60}, {0x7fff, 0x7fe0, 60}, {0x7fff, 0x027f, 30}, {0x7fff, 0x03e0, 60}, {0x280a, 0x7fff, 30},
};

s32 IsCharacterShownOnMap(Unk02003260A *character) {
    if (gMissionState != NULL) {
        if (GetVariable(gMissionState, 0x1000d6) == 1) {
            return 0;
        }
    }
    if ((character->mCharacterFlags & 0x200000) == 0) {
        return 1;
    }
    return 0;
}

s32 Character::GetMapIconKind() {
    u32 f;
    if (IsCharacterShownOnMap((Unk02003260A *) this) != 0) {
        if ((mCharacterFlags & 0x400000) != 0) {
            return 7;
        }
        if (HasMapIcon() != 0) {
            f = mCharacterFlags;
            if ((f & 0x4000000) != 0) {
                return 2;
            }
            if ((f & 0x8000000) != 0) {
                return 4;
            }
            if ((f & 0x10000000) != 0) {
                return 3;
            }
            if ((f & 0x20000000) != 0) {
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

void func_02003d4c(Unk02003260A *character, s32 paused) {
    if (paused != 0) {
        character->mCharacterFlags &= ~0x400;
    } else {
        character->mCharacterFlags |= 0x400;
    }
}

s32 func_02003d04(Unk02003260A *character, u32 b, s32 force) {
    if ((character->mCharacterFlags & 0x800) != 0 || force != 0) {
        SetAnim(character->mAnim, character->mData, b);
        character->mUnk_3f4 = b;
        character->mUnk_3f0 = 1;
    }
    return 1;
}

s32 Control::GetScriptControlId() {
    return 0;
}

s32 GetCharacterControlScriptId(Unk02003260A *character) {
    if (character->mUnk_468 != NULL) {
        return character->mUnk_468->GetScriptControlId();
    }
    return 0;
}

Unk02003260A *DeleteCharacterClear(Unk02003260A *character) {
    *(const void **) character = data_020e45c4;
    character->mUnk_08 = (u32) data_020e4768;
    character->mCollCommon = (u32) data_020e4780;
    character->mUnk_344 = (u32) data_020e47a8;
    func_0200568c(character);
    return character;
}

void ConstructCharacterHandle(u32 *handle) {
    *handle = 0;
}

void DeleteControlClear(Unk02003260B *control) {
    *(const void **) control = data_020e4554;
    *(const void **) control = data_020e48a8;
    control->mInUse = 0;
}

CharacterMgr::CharacterMgr(u32 b) {
    u32 i;
    u32 j;
    Unk02003260A *p;
    Unk02003260A *q;
    Unk02003260B *r;
    Unk02003260B *s;
    s32 k;
    Map *e;

    mCharacterCount = b;
    mUsedHead = NULL;
    mFreeHead = NULL;
    mUnk_24 = 0;
    mUnk_28 = -1;
    __cxa_vec_ctor((u8 *) mOutlineFades, 5, 20, (void (*)(void *)) ConstructColorFade, NopCharacterColorFadeDestructor);
    __cxa_vec_ctor((u8 *) mOutlinePaletteVram, 5, 12, (void (*)(void *)) ConstructTextureVram,
                   (void (*)(void *)) DestructTextureVram);
    gCharacterMgr = this;
    mCharacters = (Unk02003260A *) AllocBlock(mCharacterCount * 0x920);
    q = mCharacters;
    e = NULL;
    for (i = 0; i < mCharacterCount; i++) {
        p = q + i;
        new (p) UnkStruct_02003ca8(e);
        if (p != NULL) {
            p->vfunc_04();
        }
    }
    mCharacterHandles =
        (CharacterHandle *) __cxa_vec_new(mCharacterCount, 8, 0, (void (*)(void *)) ConstructCharacterHandle, NULL);
    mIdCacheHandles = (CharacterHandle *) __cxa_vec_new(8, 8, 0, (void (*)(void *)) ConstructCharacterHandle, NULL);
    mIdCacheIndex = 0;
    mControls = (Unk02003260B *) AllocBlock(mCharacterCount * 0x74);
    s = mControls;
    for (j = 0; j < mCharacterCount; j++) {
        r = s + j;
        new (r) UnkStruct_02003c88;
        if (r != NULL) {
            r->vfunc_04();
        }
    }
    for (k = 0; k < 5; k++) {
        SetColorFadeValue(&mOutlineFades[k], data_020dc6ac[k].mFirstColor, 31);
    }
}

CharacterMgr::~CharacterMgr() {
    gCharacterMgr = NULL;
    FreeBlock(mCharacters);
    FreeBlock(mIdCacheHandles);
    FreeBlock(mCharacterHandles);
    FreeBlock(mControls);
    __cxa_vec_cleanup((u8 *) mOutlinePaletteVram, 5, 12, (void (*)(void *)) DestructTextureVram);
    __cxa_vec_cleanup((u8 *) mOutlineFades, 5, 20, NopCharacterColorFadeDestructor);
}

void NopCharacterColorFadeDestructor(void *a) {}

void AddActiveCharacter(CharacterMgr *mgr, Unk02003260A *character) {
    character->mUnk_380 = NULL;
    if (mgr->mUsedHead == NULL) {
        character->mUnk_37c = NULL;
    } else {
        character->mUnk_37c = mgr->mUsedHead;
        mgr->mUsedHead->mUnk_380 = character;
    }
    mgr->mUsedHead = character;
}

void AddFreeCharacter(CharacterMgr *mgr, Unk02003260A *character) {
    character->mUnk_380 = NULL;
    if (mgr->mFreeHead == NULL) {
        character->mUnk_37c = NULL;
    } else {
        character->mUnk_37c = mgr->mFreeHead;
        mgr->mFreeHead->mUnk_380 = character;
    }
    mgr->mFreeHead = character;
}

void UnlinkCharacter(CharacterMgr *mgr, Unk02003260A *character) {
    if (mgr->mUsedHead == character) {
        mgr->mUsedHead = character->mUnk_37c;
    }
    if (mgr->mFreeHead == character) {
        mgr->mFreeHead = character->mUnk_37c;
    }
    if (character->mUnk_380 != NULL) {
        character->mUnk_380->mUnk_37c = character->mUnk_37c;
    }
    if (character->mUnk_37c != NULL) {
        character->mUnk_37c->mUnk_380 = character->mUnk_380;
    }
}

static inline BOOL IsCharacterNearView(Unk02003260A *character, MapCamera *view) {
    Vec3 offset;
    Vec3 center;
    Vec3 *position;

    position = character->vfunc_130();
    offset = *position;
    if (view->mEnabled == 0) {
        return FALSE;
    }
    offset.y = 0;
    const Vec3 &focus = GetCameraLookAt(view);
    center = focus;
    SubtractFromVec(&offset, &center);
    if ((offset.x < 0 ? -offset.x : offset.x) < 0x1f400 && (offset.z < 0 ? -offset.z : offset.z) < 0x1f400) {
        return TRUE;
    }
    return FALSE;
}

void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount) {
    Unk02003260A *updated;
    Unk02003260A *checked;
    s32 i;
    BOOL near;

    data_020f1880++;
    if (data_020f1880 > 0x9b) {
        data_020f1880 = 0;
    }
    UpdateOutlinePalettes(mgr);
    updated = mgr->mUsedHead;
    while (updated != NULL) {
        Unk02003260A *next = updated->mUnk_37c;
        if ((updated->mCharacterFlags & 4) != 0 && updated != NULL) {
            updated->vfunc_04();
        }
        updated = next;
    }
    checked = mgr->mUsedHead;
    while (checked != NULL) {
        Unk02003260A *next = checked->mUnk_37c;
        near = FALSE;
        for (i = 0; i < viewCount; i++) {
            if (views[i].mEnabled != 0) {
                if (IsCharacterNearView(checked, &views[i]) != 0) {
                    near = TRUE;
                    break;
                }
            }
        }
        if (near != FALSE) {
            checked->mCharacterFlags |= 1;
        } else {
            checked->mCharacterFlags &= ~1;
        }
        checked = next;
    }
}

Unk02003260A *TakeFreeCharacter(CharacterMgr *mgr) {
    Unk02003260A *character;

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

s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Unk02003260A *character) {
    CharacterHandle *handle;
    u32 i;
    s32 freeIndex;
    Unk02003260A *none;
    s32 zero;

    handle = mgr->mCharacterHandles;
    i = 0;
    freeIndex = -1;
    none = 0;
    zero = 0;
    for (; i < mgr->mCharacterCount; i++, handle++) {
        if (IsCharacterHandleValid(handle) != 0) {
            Unk02003260A *other;
            if (IsCharacterHandleValid(handle) != 0) {
                other = handle->mCharacter;
            } else {
                other = none;
            }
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

Unk02003260A *FindCharacter(CharacterMgr *mgr, s32 characterId) {
    CharacterHandle *handle;
    s32 i;
    Unk02003260A *character;

    if (characterId == -1) {
        return NULL;
    }
    if ((u32) characterId >= 0x4000) {
        handle = mgr->mIdCacheHandles;
        for (i = 0; i < 8; i++) {
            if (IsCharacterHandleValid(handle) != 0 && (u32) characterId == GetCharacterHandleCharacterId(handle)) {
                if (IsCharacterHandleValid(handle) != 0) {
                    return handle->mCharacter;
                }
                return NULL;
            }
        }
        for (character = mgr->mUsedHead; character != 0; character = character->mUnk_37c) {
            if ((u32) characterId == character->mUnk_478) {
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
    if (IsCharacterHandleValid(&mgr->mCharacterHandles[characterId]) != 0) {
        handle = &mgr->mCharacterHandles[characterId];
        if (IsCharacterHandleValid(handle) != 0) {
            return handle->mCharacter;
        }
        return NULL;
    }
    return NULL;
}

static inline Map *FindMapAtPosition(Vec3 *position) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

s32 SpawnKind2Character(CharacterMgr *mgr, u32 characterId, Vec3 *position) {
    Map *map;
    Unk02003260D params;
    u16 spawnId;
    Unk02003260A *character;

    map = FindMapAtPosition(position);
    if (map != NULL) {
        spawnId = 0;
        if (characterId >= 0x4000) {
            spawnId = (u16) characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            params.mPlayerKind = 2;
            params.mRideKind = 0;
            __clear(&params.mClearedStatusValues, 12);
            params.mStatusValues = params.mClearedStatusValues;
            params.mPlayerIndex = -1;
            params.mPlayerIdOrDataIndex = characterId;
            params.mCharacterIndex = -1;
            params.mSpawnId = -1;
            params.mPosition = *position;
            params.mHeading = 0;
            character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
            if (spawnId != 0) {
                character->mUnk_478 = spawnId;
            }
            return FindOrAddCharacterHandle(mgr, character);
        }
    }
    return -1;
}

s32 FindKind2Character(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Unk02003260A *character;
    u32 j;
    Unk02003260A *characters;

    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 2 &&
                spawnId == GetCharacterHandleCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 2 && spawnId == character->mUnk_478) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 2 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 2 &&
                characterId == (u32) character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

s32 FindYakumono(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Unk02003260A *character;
    u32 j;
    Unk02003260A *characters;

    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 5 &&
                spawnId == GetCharacterHandleCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 5 && spawnId == character->mUnk_478) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 5 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 5 &&
                characterId == (u32) character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius) {
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Unk02003260A *characters;
        u32 j;
        Unk02003260A *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 5 &&
                spawnId == GetCharacterHandleCharacterId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, &origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 5 && spawnId == character->mUnk_478) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->vfunc_130();
                origin = *center;
                SubtractFromVec(&offset, &origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    } else {
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Unk02003260A *characters;
        u32 j;
        Unk02003260A *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0 && GetCharacterHandleKind(handle) == 5 &&
                characterId == GetCharacterHandleTypeId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, &origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0 && character->GetCharacterKind() == 5 &&
                characterId == (u32) character->GetCharacterId()) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->vfunc_130();
                origin = *center;
                SubtractFromVec(&offset, &origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    }
    return -1;
}
