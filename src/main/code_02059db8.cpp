#include "main/code_02059db8.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"

#pragma thumb on

static inline s32 IsCharacterPointNearScreen(Unk02040018E *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsXyzNearScreen(map, point.x, point.y, point.z);
    }
    return FALSE;
}
static inline s32 IsCharacterPointNearPlayer(Unk02040018E *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
void func_02059db8(Unk02059db8 *slot, Unk02059db8E *manager, Unk02040018E *map, s32 ignoreScreen, u8 force) {
    Unk02059db8B *spawn;
    Unk02003260A *character;
    Unk02003260A *object;
    s32 kind;
    BOOL fourthMet;
    BOOL thirdMet;
    BOOL secondMet;
    BOOL firstMet;
    s32 scriptId;
    if (slot->mUnk_00 != NULL || (slot->mUnk_04 != NULL && slot->mUnk_04->mUnk_00 != 0)) {
        func_0205a898(slot, map, slot->mUnk_10);
        return;
    }
    spawn = slot->mUnk_04;
    if (spawn == NULL) {
        return;
    }
    if (spawn->mUnk_02 != 0) {
        kind = 1;
    } else if (spawn->mUnk_04 != 0) {
        kind = 0;
    } else if (spawn->mUnk_06 != 0) {
        kind = 5;
    } else {
        return;
    }
    fourthMet = FALSE;
    thirdMet = FALSE;
    secondMet = FALSE;
    firstMet = FALSE;
    if (data_020f18b8 != NULL) {
        if (func_0201c184(data_020f18b8, &spawn->mUnk_2c) != 0) {
            firstMet = TRUE;
        }
    }
    if (firstMet != 0) {
        if (func_0201c184(data_020f18b8, &slot->mUnk_04->mUnk_38) != 0) {
            secondMet = TRUE;
        }
    }
    if (secondMet != 0) {
        if (func_0201c184(data_020f18b8, &slot->mUnk_04->mUnk_44) != 0) {
            thirdMet = TRUE;
        }
    }
    if (thirdMet != 0) {
        if (func_0201c184(data_020f18b8, &slot->mUnk_04->mUnk_50) != 0) {
            fourthMet = TRUE;
        }
    }
    if (IsCharacterHandleValid(&slot->mUnk_1c) == 0) {
        if (fourthMet == 0) {
            return;
        }
        if (slot->mUnk_0e != 0) {
            slot->mUnk_0e--;
            return;
        }
        if (ignoreScreen == 0 && force == 0) {
            if (IsCharacterPointNearScreen(map, slot->mUnk_04->mUnk_0c, slot->mUnk_04->mUnk_0e) != 0) {
                return;
            }
        }
        if (kind == 0) {
            spawn = slot->mUnk_04;
            func_0205af0c(slot, spawn->mUnk_04, spawn->mUnk_0c, spawn->mUnk_0e, map, slot->mUnk_10, manager);
            slot->mUnk_0e = SPAWN_RESPAWN_FRAMES;
        } else if (kind == 1) {
            u16 offsetZ = slot->mUnk_04->mUnk_0e;
            u16 offsetX = slot->mUnk_04->mUnk_0c;
            if (IsCharacterPointNearPlayer(map, offsetX, offsetZ) != 0 || force != 0) {
                spawn = slot->mUnk_04;
                s32 pokemonId = spawn->mUnk_02;
                s32 startMode = (spawn->mUnk_12 & 1) != 0 ? 1 : 0;
                if (force != 0) {
                    character = func_0205ae30(slot, pokemonId, spawn->mUnk_0c, spawn->mUnk_0e, spawn->mUnk_10, map,
                                              slot->mUnk_10, 0, 0);
                } else {
                    character = func_0205ae30(slot, pokemonId, spawn->mUnk_0c, spawn->mUnk_0e, spawn->mUnk_10, map,
                                              slot->mUnk_10, startMode, 0);
                }
                if (character != NULL) {
                    if ((slot->mUnk_04->mUnk_12 & 2) != 0) {
                        character->mUnk_418 |= 0x80000;
                    }
                    if ((slot->mUnk_04->mUnk_12 & 8) != 0) {
                        character->mUnk_418 |= 0x1000000;
                    }
                    if ((slot->mUnk_04->mUnk_12 & 4) != 0) {
                        character->mUnk_2fc.mUnk_00 = 1;
                    }
                    if ((slot->mUnk_04->mUnk_12 & 0x100) != 0) {
                        character->mUnk_418 |= 0x200000;
                    }
                    u16 spawnFlags = slot->mUnk_04->mUnk_12;
                    if ((spawnFlags & 0x10) != 0) {
                        ((UnkStruct_020346f0 *) character)->func_02043198(0);
                    } else if ((spawnFlags & 0x20) != 0) {
                        ((UnkStruct_020346f0 *) character)->func_02043198(1);
                    }
                }
                slot->mUnk_0e = SPAWN_RESPAWN_FRAMES;
            }
        } else if (kind == 5) {
            spawn = slot->mUnk_04;
            func_0205abc8(slot, spawn->mUnk_06, spawn->mUnk_0c, spawn->mUnk_0e, map, slot->mUnk_10);
            slot->mUnk_0e = SPAWN_RESPAWN_FRAMES;
        }
        object = IsCharacterHandleValid(&slot->mUnk_1c) != 0 ? slot->mUnk_1c.mUnk_00 : NULL;
        if (object == NULL) {
            return;
        }
        if (slot->mUnk_04->mUnk_08 != 0) {
            object->mUnk_478 = slot->mUnk_04->mUnk_08;
        }
        scriptId = func_0201ad40(data_020f18b4, object);
        if (scriptId == 0) {
            scriptId = slot->mUnk_04->mUnk_28;
        }
        if (scriptId > 0) {
            func_02002770(data_020f1884, object, scriptId);
        }
        slot->mUnk_16 = object->mUnk_478;
        slot->mUnk_18 = scriptId;
        func_02003810(data_020f1884, (s32) object);
    } else if (fourthMet == 0) {
        if (func_020077fc(&slot->mUnk_1c) == 4) {
            return;
        }
        object = IsCharacterHandleValid(&slot->mUnk_1c) != 0 ? slot->mUnk_1c.mUnk_00 : NULL;
        if (object != NULL) {
            object->vfunc_04();
        }
        SetCharacterHandle(&slot->mUnk_1c, NULL);
        slot->mUnk_0e = 0;
    } else {
        Vec3 *position = GetCharacterHandlePosition(&slot->mUnk_1c);
        if (IsVecNearScreen(map, position) != 0) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mUnk_1c);
        if (IsNearAnyPlayer(position) != 0) {
            return;
        }
        if (func_020077fc(&slot->mUnk_1c) == 5) {
            return;
        }
        if (func_020077fc(&slot->mUnk_1c) == 6) {
            return;
        }
        if (func_020077fc(&slot->mUnk_1c) == 4) {
            return;
        }
        object = IsCharacterHandleValid(&slot->mUnk_1c) != 0 ? slot->mUnk_1c.mUnk_00 : NULL;
        if (object != NULL) {
            object->vfunc_04();
        }
        SetCharacterHandle(&slot->mUnk_1c, NULL);
        slot->mUnk_0e = 0;
    }
}
