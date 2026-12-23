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
    Unk02003260A *characters;
    u32 j;
    u32 tag;
    Unk02003260A *character;

    if (characterId >= 0x4000) {
        tag = (u16) characterId;
        handle = mgr->mUnk_10;
        for (i = 0; i < mgr->mUnk_04; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0) {
                if (GetCharacterHandleKind(handle) == 3 || GetCharacterHandleKind(handle) == 4) {
                    if (tag == GetCharacterHandleCharacterId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mUnk_08;
        for (j = 0; j < mgr->mUnk_04; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0) {
                if (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) {
                    if (tag == character->mUnk_478) {
                        return FindOrAddCharacterHandle(mgr, character);
                    }
                }
            }
        }
    } else {
        handle = mgr->mUnk_10;
        for (i = 0; i < mgr->mUnk_04; i++, handle++) {
            if (IsCharacterHandleValid(handle) != 0) {
                if (GetCharacterHandleKind(handle) == 3 || GetCharacterHandleKind(handle) == 4) {
                    if (characterId == GetCharacterHandleTypeId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mUnk_08;
        for (j = 0; j < mgr->mUnk_04; j++) {
            character = &characters[j];
            if (character->mUnk_04 != 0) {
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
        if (mapMgr->mUnk_6f1c[i] != NULL) {
            if (mapMgr->mUnk_6f1c[i]->vfunc_13(point) != 0) {
                return mapMgr->mUnk_6f1c[i];
            }
        }
    }
    return NULL;
}

s32 SpawnPokemonAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    Unk02040018S init;
    u16 tag;
    Unk02003260A *pokemon;

    map = FindPokemonSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = func_0204ff5c(map, characterId);
        }
        if (characterId != 0) {
            init.mUnk_00 = characterId;
            init.mUnk_04 = 0;
            init.mUnk_08 = 0;
            init.mUnk_0c = *point;
            init.mUnk_18 = 0;
            init.mUnk_1c = 0;
            init.mUnk_20 = 1;
            init.mUnk_24 = 0;
            init.mUnk_26 = -1;
            init.mUnk_28 = 1;
            init.mUnk_2c = 0;
            init.mUnk_2a = 0;
            pokemon = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&init, map);
            if (tag != 0) {
                pokemon->mUnk_478 = tag;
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
        if (mapMgr->mUnk_6f1c[i] != NULL) {
            if (mapMgr->mUnk_6f1c[i]->vfunc_13(point) != 0) {
                return mapMgr->mUnk_6f1c[i];
            }
        }
    }
    return NULL;
}

s32 SpawnYakumonoAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    Unk02040018R init;
    u16 tag;
    Unk02003260A *unused;
    Unk02003260A *yakumono;

    map = FindYakumonoSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = func_0204ff5c(map, characterId);
        }
        if (characterId != 0) {
            init.mUnk_00 = characterId;
            init.mUnk_04.x = point->x;
            init.mUnk_04.y = point->y;
            init.mUnk_04.z = point->z;
            init.mUnk_10 = 0;
            init.mUnk_12 = -1;
            yakumono = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&init, map);
            if (tag != 0) {
                yakumono->mUnk_478 = tag;
            }
            return FindOrAddCharacterHandle(mgr, yakumono);
        }
    }
    return -1;
}

s32 Map::vfunc_13(const Vec3 *a) {
    Vec3 v = *a;
    v.x -= mUnk_19ec.x;
    v.z -= mUnk_19ec.z;
    if (v.x >= 0 && v.x <= mUnk_19f8.x && v.z >= 0 && v.z <= mUnk_19f8.z) {
        return TRUE;
    }
    return FALSE;
}

static inline Map *FindItemSpawnMap(Vec3 *point) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mUnk_6f1c[i] != NULL) {
            if (mapMgr->mUnk_6f1c[i]->vfunc_13(point) != 0) {
                return mapMgr->mUnk_6f1c[i];
            }
        }
    }
    return NULL;
}

s32 SpawnItemAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    Unk02040018R init;
    u16 tag;
    Unk02003260A *item;

    map = FindItemSpawnMap(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = (u16) characterId;
            characterId = func_0204ff5c(map, characterId);
        }
        if (characterId != 0) {
            init.mUnk_00 = characterId;
            init.mUnk_04.x = point->x;
            init.mUnk_04.y = point->y;
            init.mUnk_04.z = point->z;
            init.mUnk_10 = 0;
            init.mUnk_12 = -1;
            item = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Item(&init, map, NULL);
            if (tag != 0) {
                item->mUnk_478 = tag;
            }
            return FindOrAddCharacterHandle(mgr, item);
        }
    }
    return -1;
}
