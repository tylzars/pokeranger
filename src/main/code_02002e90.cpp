#include "main/code_02002e90.h"
#include "main/code_02092d04.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02007bc4.h"
#include "main/code_020af688.h"
#include "main/code_02006e80.h"
#include "main/code_02058828.h"

#pragma thumb on

s32 FindPokemonIndex(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Player *characters;
    u32 j;
    u32 tag;
    Character *character;

    if (characterId >= 0x4000) {
        tag = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0) {
                if (GetCharacterHandleKind(handle) == 3 || GetCharacterHandleKind(handle) == 4) {
                    if (tag == GetCharacterHandleSpawnCharacterId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0) {
                if (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) {
                    if (tag == character->mSpawnCharacterId) {
                        return FindOrAddCharacterHandle(mgr, character);
                    }
                }
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0) {
                if (GetCharacterHandleKind(handle) == 3 || GetCharacterHandleKind(handle) == 4) {
                    if (characterId == GetCharacterHandleTypeId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0) {
                if (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) {
                    if (characterId == character->GetCharacterId()) {
                        return FindOrAddCharacterHandle(mgr, character);
                    }
                }
            }
        }
    }
    return -1;
}

static inline Map *FindPokemonSpawnMap(Vec3 *point) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL) {
            if (mapMgr->mMaps[i]->ContainsPoint(point) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

s32 SpawnPokemonAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    PokemonSpawnParams init;
    u16 tag;
    Character *pokemon;

    map = FindPokemonSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mSpecies = characterId;
            init.mKind = 0;
            init.mPokemonFlags = 0;
            init.mPosition = *point;
            init.mHeading = 0;
            init.mUnk_1c = 0;
            init.mUnk_20 = 1;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            init.mPartyIndex = 1;
            init.mSourcePokemon = 0;
            init.mUnk_2a = 0;
            pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&init, map);
            if (tag != 0) {
                pokemon->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, pokemon);
        }
    }
    return -1;
}

static inline Map *FindYakumonoSpawnMap(Vec3 *point) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL) {
            if (mapMgr->mMaps[i]->ContainsPoint(point) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

s32 SpawnYakumonoAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    MapObjectSpawnParams init;
    u16 tag;
    Character *unused;
    Character *yakumono;

    map = FindYakumonoSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mObjectId = characterId;
            init.mPosition.x = point->x;
            init.mPosition.y = point->y;
            init.mPosition.z = point->z;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            yakumono = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&init, map);
            if (tag != 0) {
                yakumono->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, yakumono);
        }
    }
    return -1;
}

BOOL Map::ContainsPoint(const Vec3 *point) {
    Vec3 localPoint = *point;
    localPoint.x -= mOrigin.x;
    localPoint.z -= mOrigin.z;
    if (localPoint.x >= 0 && localPoint.x <= mSize.x && localPoint.z >= 0 && localPoint.z <= mSize.z) {
        return TRUE;
    }
    return FALSE;
}

static inline Map *FindItemSpawnMap(Vec3 *point) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL) {
            if (mapMgr->mMaps[i]->ContainsPoint(point) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

s32 SpawnItemAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    MapObjectSpawnParams init;
    u16 tag;
    Character *item;

    map = FindItemSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mObjectId = characterId;
            init.mPosition.x = point->x;
            init.mPosition.y = point->y;
            init.mPosition.z = point->z;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            item = new (TakeFreeCharacter(gCharacterMgr)) Item(&init, map, NULL);
            if (tag != 0) {
                item->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, item);
        }
    }
    return -1;
}
