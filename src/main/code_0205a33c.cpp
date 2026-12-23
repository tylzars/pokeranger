#include "main/code_0205a33c.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 IsObjectPointNearScreen(Unk02040018E *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsXyzNearScreen(map, point.x, point.y, point.z);
    }
    return FALSE;
}
static inline s32 IsObjectNearPlayer(Unk02040018E *map, Unk02059db8D *spawn) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += spawn->mUnk_00 << 9;
        point.y = 0;
        point.z += spawn->mUnk_02 << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
static inline s32 IsGeneListSpawnNearPlayer(Unk02040018E *map, Unk02059db8D *spawn) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += spawn->mUnk_00 << 9;
        point.y = 0;
        point.z += spawn->mUnk_02 << 9;
        return IsNearAnyPlayerOuterWrapper(&point);
    }
    return FALSE;
}
void func_0205a33c(Unk02059db8 *slot, Unk02059db8E *manager, Unk02059db8D *spawn, Unk02040018E *map, s32 force) {
    Unk02003260A *object;
    Unk02003260A *character;
    s32 progress;
    s32 value;
    Unk02059db8F *option;
    if (spawn == NULL) {
        return;
    }
    progress = manager->mUnk_04;
    if (spawn->mUnk_09 == 3 && spawn->mUnk_0a >= spawn->mUnk_0b) {
        if (spawn->mUnk_0a > progress && spawn->mUnk_0b <= progress) {
            return;
        }
    } else {
        if ((spawn->mUnk_09 & 1) != 0 && spawn->mUnk_0a > progress) {
            return;
        }
        if ((spawn->mUnk_09 & 2) != 0 && spawn->mUnk_0b <= progress) {
            return;
        }
    }
    if (IsCharacterHandleValid(&slot->mUnk_1c) == 0) {
        if (slot->mUnk_0e != 0) {
            slot->mUnk_0e--;
            return;
        }
        value = IsObjectPointNearScreen(map, spawn->mUnk_00, spawn->mUnk_02);
        if (value != 0 && force == 0) {
            return;
        }
        if (spawn->mUnk_06 == 0) {
            func_0205af0c(slot, spawn->mUnk_0c, spawn->mUnk_00, spawn->mUnk_02, map, slot->mUnk_10, manager);
            slot->mUnk_0e = SPAWN_RESPAWN_FRAMES;
        } else if (spawn->mUnk_06 == 1) {
            value = IsObjectNearPlayer(map, spawn);
            if (value != 0 || force != 0) {
                s32 pokemonId = spawn->mUnk_0c;
                s32 startMode = 0;
                BOOL useState18 = FALSE;
                s32 raisedMode = 0;
                s32 height = 0;
                s32 directionIndex = 0;
                option = spawn->mUnk_10;
                if (option != NULL) {
                    if (option->mUnk_00 != 0) {
                        startMode = option->mUnk_00;
                        directionIndex = option->mUnk_02;
                    } else if (option->mUnk_05 != 0) {
                        useState18 = TRUE;
                        directionIndex = option->mUnk_02;
                    } else if (option->mUnk_04 != 0) {
                        raisedMode = option->mUnk_04;
                        height = option->mUnk_06;
                    }
                }
                if (force != 0 && useState18 == 0) {
                    func_0205ae30(slot, pokemonId, spawn->mUnk_00, spawn->mUnk_02, 0, map, slot->mUnk_10, 0, 0);
                } else if (raisedMode != 0) {
                    func_0205ad54(slot, pokemonId, spawn->mUnk_00, spawn->mUnk_02, map, slot->mUnk_10, raisedMode,
                                  height);
                } else if (useState18 != 0) {
                    character = func_0205ac88(slot, pokemonId, spawn->mUnk_00, spawn->mUnk_02, map, slot->mUnk_10,
                                              directionIndex);
                    if (force != 0 && character != NULL) {
                        character->vfunc_cc();
                        character->vfunc_d0();
                    }
                } else {
                    func_0205ae30(slot, pokemonId, spawn->mUnk_00, spawn->mUnk_02, 0, map, slot->mUnk_10, startMode,
                                  directionIndex);
                }
                slot->mUnk_0e = SPAWN_RESPAWN_FRAMES;
            }
        } else if (spawn->mUnk_06 == 2) {
            value = IsGeneListSpawnNearPlayer(map, spawn);
            if (value != 0 || force != 0) {
                func_0205afc8(slot, manager, spawn, map, slot->mUnk_10);
                slot->mUnk_0e = 600;
            }
        } else if (spawn->mUnk_06 == 5) {
            func_0205abc8(slot, spawn->mUnk_0c, spawn->mUnk_00, spawn->mUnk_02, map, slot->mUnk_10);
        }
        object = IsCharacterHandleValid(&slot->mUnk_1c) != 0 ? slot->mUnk_1c.mUnk_00 : NULL;
        if (object == NULL) {
            return;
        }
        if (spawn->mUnk_04 != 0) {
            object->mUnk_478 = spawn->mUnk_04;
        }
        value = func_0201ad40(data_020f18b4, object);
        if (value > 0) {
            func_02002770(data_020f1884, object, value);
        }
        slot->mUnk_16 = object->mUnk_478;
        slot->mUnk_18 = value;
    } else {
        if (spawn->mUnk_06 == 0 || spawn->mUnk_06 == 5) {
            return;
        }
        Vec3 *position = GetCharacterHandlePosition(&slot->mUnk_1c);
        if (IsVecNearScreen(map, position) != 0) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mUnk_1c);
        if (IsNearAnyPlayer(position) != 0) {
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
