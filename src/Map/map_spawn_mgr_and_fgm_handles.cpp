#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Sprite/billboard.h"
#include "Player/player.h"
#include "Runtime/memory_clear.h"
#include "Character/character_script_set.h"
#include "Character/character_visibility.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data.h"
#include "Map/map_point_spawns.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Save/game_data.h"
#include "Map/spawn_slot.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Yakumono/yakumono.h"
#include "Capture/capture_line_fgm.h"
#include "Character/character_handle.h"
#include "Map/map.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Mission/mission_state.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Menu/menu_screens.h"
#include "Character/script_control_create.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_talk.h"
#include "Item/item.h"

void RefreshMissionProgress(MapSpawnMgr *mgr) {
    GameData *gameData = gGameData;
    mgr->mMissionProgress =
        GetMissionProgress(&gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]]);
}

// Builds a map's spawn slots from its objects and mission characters, restoring saved state.
MapSpawnMgr::MapSpawnMgr(Map *map, MapObjectSpawnList *objectSpawns, SaveData *saved) : mMissionProgress(0) {
    u32 i;
    u32 emptyIndex;
    s32 j;
    s32 charSlotIndex;
    BOOL usesPlayerSpawns;
    mObjectSpawns = NULL;
    mObjectSlots = NULL;
    mObjectSpawnCount = 0;
    mCharacterSlots = NULL;
    mCharacterSlotCount = 0;
    mPlayerSpawns = NULL;
    mPlayerSpawnCount = 0;
    mCharacterSpawns = NULL;
    mCharacterSpawnCount = 0;
    RefreshMissionProgress(this);
    if (objectSpawns != NULL) {
        mObjectSpawns = objectSpawns->mEntries;
        mObjectSpawnCount = objectSpawns->mCount;
    }
    mUsedObjectSlotCount = mObjectSpawnCount;
    mObjectSlotCount = mObjectSpawnCount + 32;
    // One mission changes the kind of one map's object spawns, all but a block at the end.
    if (map != NULL && map->mMapId == MAP_FOREST_A) {
        MissionData *missionData = gMissionData;
        if (missionData != NULL) {
            s32 missionId = missionData->mMissionId;
            if (missionId >= 0x1000) {
                s32 scenarioIndex = missionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                missionId = missionData->mScenarioList[scenarioIndex].mMapMissionId;
            }
            if (missionId == 100) {
                for (i = 0; i < objectSpawns->mCount - 46; i++) {
                    mObjectSpawns[i].mKind = 99;
                }
            }
        }
    }
    // A saved seed is used again, so the gene list comes out the same.
    if (saved != NULL && saved->mMapState.mIsWritten != 0) {
        mGeneListSeed = saved->mMapState.mGeneListSeed;
    } else {
        mGeneListSeed = gMapMgr->mRandom.mValue;
    }
    {
        GeneList *geneList = gGeneList;
        geneList->mRandom.mValue = mGeneListSeed;
        geneList->mRandom.mSeed = geneList->mRandom.mValue;
    }
    if (mObjectSlotCount != 0) {
        mObjectSlots = new MapSpawnSlot[mObjectSlotCount];
        for (i = 0; i < mObjectSpawnCount; i++) {
            if (&mObjectSlots[i] != NULL) {
                InitObjectSpawnSlot(&mObjectSlots[i], this, &mObjectSpawns[i], map, i);
            }
        }
        emptyIndex = mObjectSpawnCount;
        for (; emptyIndex < mObjectSlotCount; emptyIndex++) {
            if (&mObjectSlots[emptyIndex] != NULL) {
                InitEmptySpawnSlot(&mObjectSlots[emptyIndex], this, map, emptyIndex);
            }
        }
    }
    {
        MissionDataView *loadedData = gMissionData->mLoadedData;
        mCharacterSpawns = loadedData != NULL ? loadedData->mNpcList : NULL;
    }
    {
        MissionDataView *loadedData = gMissionData->mLoadedData;
        mCharacterSpawnCount = loadedData != NULL ? loadedData->mNpcCount : 0;
    }
    // A first entry without a position means the list is in the player layout.
    if (mCharacterSpawns != NULL && mCharacterSpawns->mX != 0 && mCharacterSpawns->mZ != 0) {
        usesPlayerSpawns = FALSE;
        mPlayerSpawns = NULL;
        mPlayerSpawnCount = 0;
    } else {
        usesPlayerSpawns = TRUE;
        mPlayerSpawns = (PlayerSpawn *) mCharacterSpawns;
        mPlayerSpawnCount = mCharacterSpawnCount;
        mCharacterSpawns = NULL;
        mCharacterSpawnCount = 0;
    }
    // Only entries for this map get a slot.
    mCharacterSlotCount = 0;
    for (j = 0; j < mPlayerSpawnCount; j++) {
        s32 mapId = mPlayerSpawns[j].mMapId;
        if (mapId == map->mMapId) {
            mCharacterSlotCount++;
        }
    }
    for (j = 0; j < mCharacterSpawnCount; j++) {
        s32 mapId = mCharacterSpawns[j].mMapId;
        if (mapId == map->mMapId) {
            mCharacterSlotCount++;
        }
    }
    if (mCharacterSlotCount != 0) {
        mCharacterSlots = new MapSpawnSlot[mCharacterSlotCount];
        if (usesPlayerSpawns != 0) {
            charSlotIndex = 0;
            for (j = 0; j < mPlayerSpawnCount; j++) {
                s32 mapId = mPlayerSpawns[j].mMapId;
                if (mapId == map->mMapId) {
                    if (&mCharacterSlots[charSlotIndex] != NULL) {
                        InitPlayerSpawnSlot(&mCharacterSlots[charSlotIndex], this, &mPlayerSpawns[j], map,
                                            j + SPAWN_ID_CHARACTER_BASE);
                    }
                    charSlotIndex++;
                }
            }
        } else {
            charSlotIndex = 0;
            for (j = 0; j < mCharacterSpawnCount; j++) {
                s32 mapId = mCharacterSpawns[j].mMapId;
                if (mapId == map->mMapId) {
                    if (&mCharacterSlots[charSlotIndex] != NULL) {
                        InitCharacterSpawnSlot(&mCharacterSlots[charSlotIndex], this, &mCharacterSpawns[j], map,
                                               j + SPAWN_ID_CHARACTER_BASE);
                    }
                    charSlotIndex++;
                }
            }
        }
    }
    if (saved != NULL && saved->mMapState.mIsWritten != 0 && saved->mMapState.mMapId == map->mMapId) {
        RestoreMapCharacters(this, saved, map);
    }
}

MapSpawnMgr::~MapSpawnMgr() {
    if (mObjectSlots != NULL) {
        delete[] mObjectSlots;
    }
    if (mCharacterSlots != NULL) {
        delete[] mCharacterSlots;
    }
}

static inline StatusValues GetStatusValues(Player *character) {
    return character->mStatusValues;
}

// Writes a character into the map state when its spawn would not recreate it; TRUE if written.
BOOL TrySaveCharacter(MapSpawnMgr *mgr, SaveData *saved, u32 entryIndex, MapSpawnSlot *slot, Character *character) {
    BOOL needsSave;
    s32 spawnId;
    s32 kind;
    Vec3 *position;
    if (character == NULL) {
        return FALSE;
    }
    if (character->GetMemberIndex() != 255) {
        return FALSE;
    }
    needsSave = FALSE;
    if (slot == NULL) {
        needsSave = TRUE;
        spawnId = -1;
    } else {
        if (slot->mSpawnCharacterId != character->mSpawnCharacterId) {
            needsSave = TRUE;
        }
        if (slot->mScriptId != GetCharacterControlScriptId(character)) {
            needsSave = TRUE;
        }
        spawnId = slot->mSpawnId;
        if (spawnId >= mgr->mObjectSpawnCount) {
            needsSave = TRUE;
        }
    }
    kind = character->GetCharacterKind();
    if (kind == CHARACTER_KIND_NPC) {
        needsSave = TRUE;
        saved->mMapState.mCharacters[entryIndex].mKindValue = GetStatusValues((Player *) character);
    } else if (kind == CHARACTER_KIND_FIELD_POKEMON) {
        Pokemon *pokemon = (Pokemon *) character;
        if ((pokemon->mPokemonFlags & POKEMON_FLAG_HIDDEN_WAIT) == 0) {
            needsSave = TRUE;
            *(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue = pokemon->mPokemonFlags;
        }
    } else if (kind == CHARACTER_KIND_FOLLOWER) {
        needsSave = TRUE;
        *(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue = ((Pokemon *) character)->mPokemonFlags;
    } else if (kind == CHARACTER_KIND_YAKUMONO) {
        if (character->GetHelpDoneScriptId() != 0) {
            needsSave = TRUE;
        }
        *(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue = character->GetHelpDoneScriptId();
    }
    if (character->mTalkScriptId > 0) {
        needsSave = TRUE;
    }
    if (character->mTalkMessageId > 0) {
        needsSave = TRUE;
    }
    if (needsSave != 0) {
        saved->mMapState.mCharacters[entryIndex].mSpawnId = spawnId;
        saved->mMapState.mCharacters[entryIndex].mCharacterId = character->GetCharacterId();
        position = character->GetPosition();
        saved->mMapState.mCharacters[entryIndex].mPosition.x = position->x;
        saved->mMapState.mCharacters[entryIndex].mPosition.y = position->y;
        saved->mMapState.mCharacters[entryIndex].mPosition.z = position->z;
        saved->mMapState.mCharacters[entryIndex].mHeading = character->GetHeading();
        saved->mMapState.mCharacters[entryIndex].mKind = kind;
        saved->mMapState.mCharacters[entryIndex].mSpawnCharacterId = character->mSpawnCharacterId;
        saved->mMapState.mCharacters[entryIndex].mCharacterFlags = character->mCharacterFlags & CHARACTER_FLAGS_SAVED;
        saved->mMapState.mCharacters[entryIndex].mTalkScriptId = character->mTalkScriptId;
        saved->mMapState.mCharacters[entryIndex].mScriptId = GetCharacterControlScriptId(character);
        saved->mMapState.mCharacters[entryIndex].mTalkMessageId = character->mTalkMessageId;
        if (character->mScriptControl != NULL) {
            character->mScriptControl->SaveState(&saved->mMapState.mCharacters[entryIndex].mScriptControlState);
        }
        return TRUE;
    }
    return FALSE;
}

s32 Yakumono::GetSpawnId() {
    return mSpawnId;
}

s32 Yakumono::GetCharacterKind() {
    return CHARACTER_KIND_YAKUMONO;
}

s32 Item::GetSpawnId() {
    return mSpawnId;
}

s32 Item::GetCharacterKind() {
    return CHARACTER_KIND_ITEM;
}

// Writes into the map state every character that has to come back when the map is loaded again.
void SaveMapCharacters(MapSpawnMgr *mgr, SaveData *saved, Map *map) {
    u32 count = 0;
    u32 j;
    u32 k;
    s32 charIndex;
    Character *character;
    Player *player;
    Pokemon *pokemon;
    Yakumono *yakumono;
    Item *item;
    Character *noObject = NULL;
    Character *noCharacter = NULL;
    saved->mMapState.mGeneListSeed = mgr->mGeneListSeed;
    for (j = 0; j < mgr->mObjectSpawnCount; j++) {
        MapSpawnSlot *slot = &mgr->mObjectSlots[j];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = handle->GetCharacter();
            if (TrySaveCharacter(mgr, saved, count, &mgr->mObjectSlots[j], character) != FALSE) {
                count++;
            }
        }
    }
    for (k = mgr->mObjectSpawnCount; k < mgr->mUsedObjectSlotCount; k++) {
        MapSpawnSlot *slot = &mgr->mObjectSlots[k];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = handle->GetCharacter();
            if (TrySaveCharacter(mgr, saved, count, &mgr->mObjectSlots[k], character) != FALSE) {
                count++;
            }
        }
    }
    for (charIndex = 0; charIndex < mgr->mCharacterSlotCount; charIndex++) {
        MapSpawnSlot *slot = &mgr->mCharacterSlots[charIndex];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = handle->GetCharacter();
            if (TrySaveCharacter(mgr, saved, count, &mgr->mCharacterSlots[charIndex], character) != FALSE) {
                count++;
            }
        }
    }
    // Then come those that no spawn slot holds.
    for (player = map->mCharacterList.mFirst; player != NULL; player = player->mNextCharacter) {
        if (player->GetSpawnId() == -1 && player->GetCharacterKind() == CHARACTER_KIND_NPC) {
            if (TrySaveCharacter(mgr, saved, count, NULL, player) != FALSE) {
                count++;
            }
        }
    }
    for (pokemon = map->mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        if (pokemon->GetSpawnId() == -1) {
            if (pokemon->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                if (TrySaveCharacter(mgr, saved, count, NULL, pokemon) != FALSE) {
                    count++;
                }
            } else if (pokemon->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (pokemon->GetMemberIndex() == 255) {
                    if (TrySaveCharacter(mgr, saved, count, NULL, pokemon) != FALSE) {
                        count++;
                    }
                }
            }
        }
    }
    for (yakumono = map->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        if (yakumono->GetSpawnId() == -1 && yakumono->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
            if (TrySaveCharacter(mgr, saved, count, NULL, yakumono) != FALSE) {
                count++;
            }
        }
    }
    for (item = map->mItemList.mHead; item != NULL; item = item->mNext) {
        if (item->GetSpawnId() == -1 && item->GetCharacterKind() == CHARACTER_KIND_ITEM) {
            if (TrySaveCharacter(mgr, saved, count, NULL, item) != FALSE) {
                count++;
            }
        }
    }
    saved->mMapState.mCharacterCount = count;
}

// Puts a saved character's place, flags, scripts and kind data back onto a new one of its kind.
void RestoreCharacter(SaveData *saved, u32 entryIndex, Character *character) {
    u32 kind = saved->mMapState.mCharacters[entryIndex].mKind;
    BOOL hadBit9;
    if (kind != character->GetCharacterKind()) {
        return;
    }
    hadBit9 = FALSE;
    if (kind == CHARACTER_KIND_NPC) {
        ((Player *) character)->SetStatusValues(saved->mMapState.mCharacters[entryIndex].mKindValue);
    } else if (kind == CHARACTER_KIND_FIELD_POKEMON) {
        u32 flags = *(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue;
        // One Pokemon flag is not restored as it is: it hides the character instead.
        if ((flags & POKEMON_FLAG_HIDDEN_OUT_OF_PLAY) != 0) {
            flags &= ~POKEMON_FLAG_HIDDEN_OUT_OF_PLAY;
            hadBit9 = TRUE;
        }
        Pokemon *pokemon = (Pokemon *) character;
        pokemon->mPokemonFlags = flags;
        pokemon->ApplyPokemonFlags(pokemon->mPokemonFlags);
    } else if (kind == CHARACTER_KIND_FOLLOWER) {
        u32 flags = *(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue;
        if ((flags & POKEMON_FLAG_HIDDEN_OUT_OF_PLAY) != 0) {
            flags &= ~POKEMON_FLAG_HIDDEN_OUT_OF_PLAY;
            hadBit9 = TRUE;
        }
        Pokemon *pokemon = (Pokemon *) character;
        pokemon->mPokemonFlags = flags;
        pokemon->ApplyPokemonFlags(pokemon->mPokemonFlags);
    } else if (kind == CHARACTER_KIND_YAKUMONO) {
        character->SetHelpDoneScriptId(*(u32 *) &saved->mMapState.mCharacters[entryIndex].mKindValue);
    }
    character->SetPosition(&saved->mMapState.mCharacters[entryIndex].mPosition);
    character->SetHeading(saved->mMapState.mCharacters[entryIndex].mHeading);
    character->mSpawnCharacterId = saved->mMapState.mCharacters[entryIndex].mSpawnCharacterId;
    if ((saved->mMapState.mCharacters[entryIndex].mCharacterFlags & CHARACTER_FLAG_SCRIPT_HIDDEN) != 0 ||
        hadBit9 != 0) {
        SetCharacterScriptHidden(character, 1);
    }
    character->mCharacterFlags = (character->mCharacterFlags & ~CHARACTER_FLAGS_SAVED) |
                                 saved->mMapState.mCharacters[entryIndex].mCharacterFlags;
    character->mTalkScriptId = saved->mMapState.mCharacters[entryIndex].mTalkScriptId;
    if (saved->mMapState.mCharacters[entryIndex].mScriptId != 0) {
        SetCharacterScript(gCharacterMgr, character, saved->mMapState.mCharacters[entryIndex].mScriptId);
        character->mScriptControl->RestoreState(&saved->mMapState.mCharacters[entryIndex].mScriptControlState);
    }
    character->mTalkMessageId = saved->mMapState.mCharacters[entryIndex].mTalkMessageId;
}

void RestoreSlotCharacter(MapSpawnSlot *slot, SaveData *saved, u32 entryIndex, Map *map) {
    Character *character = slot->mCharacter.GetCharacter();
    if (character != NULL) {
        RestoreCharacter(saved, entryIndex, character);
    }
}

Character *CreateSavedCharacter(MapSpawnMgr *mgr, SaveData *saved, u32 entryIndex, Map *map, s32 spawnId) {
    Character *character;
    s32 mapId = spawnId != -1 ? map->mMapId : 0;
    if (saved->mMapState.mCharacters[entryIndex].mKind == CHARACTER_KIND_NPC) {
        PlayerMemberRecord params;
        u16 zeroes[6];
        params.mPlayerKind = PLAYER_CHARACTER_NPC;
        params.mRideKind = PLAYER_RIDE_KIND_NONE;
        __clear(zeroes, 12);
        params.mStatusValues.mValues[0] = zeroes[0];
        params.mStatusValues.mValues[1] = zeroes[1];
        params.mStatusValues.mValues[2] = zeroes[2];
        params.mStatusValues.mValues[3] = zeroes[3];
        params.mStatusValues.mValues[4] = zeroes[4];
        params.mStatusValues.mValues[5] = zeroes[5];
        params.mPlayerIndex = -1;
        params.mHeading = saved->mMapState.mCharacters[entryIndex].mHeading;
        params.mPosition.mVec.x = saved->mMapState.mCharacters[entryIndex].mPosition.x;
        params.mPosition.mVec.y = saved->mMapState.mCharacters[entryIndex].mPosition.y;
        params.mPosition.mVec.z = saved->mMapState.mCharacters[entryIndex].mPosition.z;
        params.mIds.mCharacterIndex = -1;
        params.mIds.mSpawnId = -1;
        params.mIds.mPlayerIdOrDataIndex = saved->mMapState.mCharacters[entryIndex].mCharacterId;
        character = new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
    } else if (saved->mMapState.mCharacters[entryIndex].mKind == CHARACTER_KIND_FIELD_POKEMON) {
        PokemonSpawnParams params;
        params.mSpecies = saved->mMapState.mCharacters[entryIndex].mCharacterId;
        params.mKind = POKEMON_KIND_FIELD;
        params.mPokemonFlags = 0;
        params.mPosition.mVec = saved->mMapState.mCharacters[entryIndex].mPosition;
        params.mHeading = saved->mMapState.mCharacters[entryIndex].mHeading;
        params.mUnk_1c = 0;
        params.mUnk_20 = 1;
        params.mSpawnMapId = mapId;
        params.mSpawnId = spawnId;
        params.mPartyIndex = 1;
        params.mSourcePokemon = NULL;
        params.mUnk_2a = 0;
        character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    } else if (saved->mMapState.mCharacters[entryIndex].mKind == CHARACTER_KIND_FOLLOWER) {
        PokemonSpawnParams params;
        params.mSpecies = saved->mMapState.mCharacters[entryIndex].mCharacterId;
        params.mKind = POKEMON_KIND_FOLLOWER;
        params.mPokemonFlags = 0;
        params.mPosition.mVec = saved->mMapState.mCharacters[entryIndex].mPosition;
        params.mHeading = saved->mMapState.mCharacters[entryIndex].mHeading;
        params.mUnk_1c = 0;
        params.mUnk_20 = 1;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        params.mPartyIndex = 0;
        params.mSourcePokemon = NULL;
        params.mUnk_2a = 0;
        character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    } else if (saved->mMapState.mCharacters[entryIndex].mKind == CHARACTER_KIND_YAKUMONO) {
        MapObjectSpawnParams params;
        params.mObjectId = saved->mMapState.mCharacters[entryIndex].mCharacterId;
        params.mPosition.x = saved->mMapState.mCharacters[entryIndex].mPosition.x;
        params.mPosition.y = saved->mMapState.mCharacters[entryIndex].mPosition.y;
        params.mPosition.z = saved->mMapState.mCharacters[entryIndex].mPosition.z;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        character = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, map);
    } else if (saved->mMapState.mCharacters[entryIndex].mKind == CHARACTER_KIND_ITEM) {
        MapObjectSpawnParams params;
        params.mObjectId = saved->mMapState.mCharacters[entryIndex].mCharacterId;
        params.mPosition.x = saved->mMapState.mCharacters[entryIndex].mPosition.x;
        params.mPosition.y = saved->mMapState.mCharacters[entryIndex].mPosition.y;
        params.mPosition.z = saved->mMapState.mCharacters[entryIndex].mPosition.z;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        character = new (TakeFreeCharacter(gCharacterMgr)) Item(&params, map, NULL);
    }
    RestoreCharacter(saved, entryIndex, character);
    return character;
}

// A spawn slot's character is deleted and respawned by the slot before its saved state is restored.
void RestoreMapCharacters(MapSpawnMgr *mgr, SaveData *saved, Map *map) {
    u32 i;
    s32 j;
    s32 spawnId;
    Character *character;
    MapSpawnSlot *slot;
    Character *noCharacter = NULL;
    for (i = 0; i < saved->mMapState.mCharacterCount; i++) {
        spawnId = saved->mMapState.mCharacters[i].mSpawnId;
        if (spawnId == -1) {
            CreateSavedCharacter(mgr, saved, i, map, -1);
        } else if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            if (spawnId < mgr->mObjectSpawnCount) {
                slot = &mgr->mObjectSlots[spawnId];
                character = slot->mCharacter.GetCharacter();
                if (character != NULL) {
                    delete character;
                }
                UpdateObjectSpawnSlot(&mgr->mObjectSlots[spawnId], mgr, &mgr->mObjectSpawns[spawnId], map, TRUE);
                RestoreSlotCharacter(&mgr->mObjectSlots[spawnId], saved, i, map);
            } else {
                SetSpawnSlotCharacter(mgr, CreateSavedCharacter(mgr, saved, i, map, spawnId), spawnId);
            }
        } else {
            for (j = 0; j < mgr->mCharacterSlotCount; j++) {
                if (spawnId == mgr->mCharacterSlots[j].mSpawnId) {
                    slot = &mgr->mCharacterSlots[j];
                    character = slot->mCharacter.GetCharacter();
                    if (character != NULL) {
                        delete character;
                    }
                    UpdateCharacterSpawnSlot(&mgr->mCharacterSlots[j], mgr, map, FALSE, 1);
                    RestoreSlotCharacter(&mgr->mCharacterSlots[j], saved, i, map);
                }
            }
        }
    }
}

void AdvanceSpawnGeneConditions(MapSpawnMgr *mgr, Map *map) {
    AdvanceGeneConditions(&mgr->mGeneConditions, map);
}

void UpdateSpawnSlots(MapSpawnMgr *mgr, Map *map, BOOL ignoreScreen) {
    u32 i;
    s32 j;
    for (i = 0; i < mgr->mObjectSpawnCount; i++) {
        if (mgr->mObjectSlots[i].mEnabled != 0) {
            UpdateObjectSpawnSlot(&mgr->mObjectSlots[i], mgr, &mgr->mObjectSpawns[i], map, FALSE);
        }
    }
    for (j = 0; j < mgr->mCharacterSlotCount; j++) {
        if (mgr->mCharacterSlots[j].mEnabled != 0) {
            UpdateCharacterSpawnSlot(&mgr->mCharacterSlots[j], mgr, map, ignoreScreen, 0);
        }
    }
}

MapObjectSpawn *GetObjectSpawn(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return &mgr->mObjectSpawns[spawnId];
    }
    return NULL;
}

BOOL IsYakumonoSpawn(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        if (mgr->mObjectSpawns != NULL) {
            if (mgr->mObjectSpawns[spawnId].mKind == SPAWN_KIND_YAKUMONO) {
                return TRUE;
            }
            return FALSE;
        }
    } else {
        if (mgr->mCharacterSpawns != NULL) {
            if (mgr->mCharacterSpawns[spawnId - SPAWN_ID_CHARACTER_BASE].mYakumonoId != 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

s32 TakeObjectSpawnSlot(MapSpawnMgr *mgr) {
    u32 slotIndex = mgr->mUsedObjectSlotCount;
    if (slotIndex < mgr->mObjectSlotCount) {
        mgr->mObjectSlots[slotIndex].mEnabled = 1;
        mgr->mUsedObjectSlotCount++;
        return slotIndex;
    }
    return -1;
}

s32 EnableObjectSpawnSlot(MapSpawnMgr *mgr, u32 slotIndex) {
    if (slotIndex < mgr->mObjectSlotCount) {
        if (mgr->mUsedObjectSlotCount <= slotIndex) {
            mgr->mUsedObjectSlotCount = slotIndex + 1;
        }
        mgr->mObjectSlots[slotIndex].mEnabled = 1;
        return slotIndex;
    }
    return -1;
}

s32 FindSpawnId(MapSpawnMgr *mgr, Character *character) {
    u32 i;
    s32 j;
    Character *noCharacter = NULL;
    for (i = 0; i < mgr->mUsedObjectSlotCount; i++) {
        MapSpawnSlot *objectSlot = &mgr->mObjectSlots[i];
        Character *held = objectSlot->mCharacter.GetCharacter();
        if (character == held) {
            return i;
        }
    }
    for (j = 0; j < mgr->mCharacterSlotCount; j++) {
        MapSpawnSlot *characterSlot = &mgr->mCharacterSlots[j];
        Character *held = characterSlot->mCharacter.GetCharacter();
        if (character == held) {
            MapSpawnSlot *found = &mgr->mCharacterSlots[j];
            PlayerSpawn *playerSpawn = mgr->mCharacterSlots[j].mPlayerSpawn;
            CharacterSpawn *characterSpawn = found->mCharacterSpawn;
            if (playerSpawn != NULL && mgr->mPlayerSpawns != NULL) {
                return (playerSpawn - mgr->mPlayerSpawns) + SPAWN_ID_CHARACTER_BASE;
            }
            if (characterSpawn != NULL && mgr->mCharacterSpawns != NULL) {
                return (characterSpawn - mgr->mCharacterSpawns) + SPAWN_ID_CHARACTER_BASE;
            }
            return -1;
        }
    }
    return -1;
}

// Ids below the character base index object slots; higher ids are searched in the character slots.
Character *GetSpawnedCharacter(MapSpawnMgr *mgr, s32 spawnId) {
    Character *character;
    s32 i;
    s32 count;
    if (spawnId < 0) {
        character = NULL;
    } else if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        MapSpawnSlot *objectSlot = &mgr->mObjectSlots[spawnId];
        character = objectSlot->mCharacter.GetCharacter();
    } else {
        character = NULL;
        i = 0;
        count = mgr->mCharacterSlotCount;
        for (; i < count; i++) {
            MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
            MapSpawnSlot *slots = mgr->mCharacterSlots;
            if (spawnId == slot->mSpawnId) {
                character = IsCharacterHandleValid(&slots[i].mCharacter) != FALSE ? slot->mCharacter.mCharacter : NULL;
                break;
            }
        }
    }
    return character;
}

void SetSpawnSlotCharacter(MapSpawnMgr *mgr, Character *character, s32 spawnId) {
    s32 i;
    if (spawnId >= 0) {
        if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            SetCharacterHandle(&mgr->mObjectSlots[spawnId].mCharacter, character);
        } else {
            for (i = 0; i < mgr->mCharacterSlotCount; i++) {
                MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
                if (spawnId == slot->mSpawnId) {
                    SetCharacterHandle(&slot->mCharacter, character);
                }
            }
        }
    }
}

// Returns the id of the spawn entry with this spawn character id (a gene list entry gives its row), else 0
s32 FindSpawnTypeId(MapSpawnMgr *mgr, u32 spawnCharacterId) {
    u32 i;
    s32 j;
    CharacterSpawn *spawn;
    for (i = 0; i < mgr->mObjectSpawnCount; i++) {
        if (spawnCharacterId == *(const u16 *) &mgr->mObjectSpawns[i].mSpawnCharacterId) {
            return mgr->mObjectSpawns[i].mId;
        }
    }

    for (j = 0; j < mgr->mCharacterSpawnCount; j++) {
        spawn = (CharacterSpawn *) &mgr->mCharacterSpawns[(u32) j];
        if (spawnCharacterId == spawn->mSpawnCharacterId) {
            if (mgr->mCharacterSpawns[j].mPlayerId != 0) {
                return mgr->mCharacterSpawns[j].mPlayerId;
            }
            if (mgr->mCharacterSpawns[j].mPokemonId != 0) {
                return mgr->mCharacterSpawns[j].mPokemonId;
            }
            if (mgr->mCharacterSpawns[j].mYakumonoId != 0) {
                return mgr->mCharacterSpawns[j].mYakumonoId;
            }
            if (mgr->mCharacterSpawns[j].mItemId != 0) {
                return mgr->mCharacterSpawns[(u32) j].mItemId;
            }
            return 0;
        }
    }

    return 0;
}

s32 GetSpawnTalkMessageId(MapSpawnMgr *mgr, s32 spawnId) {
    s32 i;
    CharacterSpawn *spawns;
    s32 messageId = 0;
    GameData *gameData;
    if (spawnId == -1) {
        return messageId;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return messageId;
    }
    i = spawnId - SPAWN_ID_CHARACTER_BASE;
    if (mgr->mPlayerSpawns != NULL) {
        return mgr->mPlayerSpawns[i].mTalkMessageId;
    }
    spawns = mgr->mCharacterSpawns;
    if (spawns != NULL) {
        gameData = gGameData;
        if (gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]].mPlayerKind == 0 &&
                spawns[i].mTalkMessageId != 0 ||
            spawns[i].mAltTalkMessageId == 0) {
            return spawns[i].mTalkMessageId;
        }
        return spawns[i].mAltTalkMessageId;
    }
    return messageId;
}

s32 GetCharacterTalkMessageId(MapSpawnMgr *mgr, Character *character) {
    return GetSpawnTalkMessageId(mgr, FindSpawnId(mgr, character));
}

s32 GetSpawnTalkScriptId(MapSpawnMgr *mgr, s32 spawnId) {
    s32 scriptId = 0;
    s32 i;
    if (spawnId == -1) {
        return scriptId;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return scriptId;
    }
    i = spawnId - SPAWN_ID_CHARACTER_BASE;
    if (mgr->mPlayerSpawns != NULL) {
        return mgr->mPlayerSpawns[i].mTalkScriptId;
    }
    if (mgr->mCharacterSpawns != NULL) {
        scriptId = mgr->mCharacterSpawns[i].mTalkScriptId;
    }
    return scriptId;
}

s32 GetCharacterTalkScriptId(MapSpawnMgr *mgr, Character *character) {
    return GetSpawnTalkScriptId(mgr, FindSpawnId(mgr, character));
}

// Marks the slot so a gene list spawn draws a new Pokemon, and counts the capture for the gene conditions
void SetSpawnCaptured(MapSpawnMgr *mgr, Character *character, s32 spawnId) {
    s32 geneRow = 0;
    if (spawnId >= 0) {
        if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            if (mgr->mObjectSpawns[spawnId].mKind == SPAWN_KIND_GENE_LIST) {
                geneRow = mgr->mObjectSpawns[spawnId].mId;
            }
            mgr->mObjectSlots[spawnId].mNeedsRepick = 1;
        } else {
            s32 i;
            u16 count = mgr->mCharacterSlotCount;
            for (i = geneRow; i < count; i++) {
                MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
                if (spawnId == slot->mSpawnId) {
                    slot->mNeedsRepick = 1;
                    break;
                }
            }
        }
    }
    AddGeneConditionHits(&mgr->mGeneConditions, character, geneRow);
}

// Reaction of an object spawn that replaces the one of its reaction entry.
u8 GetSpawnReactionOverride(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId == -1) {
        return OBJECT_SPAWN_NO_OVERRIDE;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return mgr->mObjectSpawns[spawnId].mReactionOverride;
    }
    return OBJECT_SPAWN_NO_OVERRIDE;
}

s32 GetMapFgmScaledVolume(MapFgmHandle *handle) {
    MapFgmList *list = handle->mList;
    if (list != NULL) {
        s32 volume = (handle->mVolume * list->mVolume) >> 7;
        if (volume < 0) {
            return 0;
        }
        if (volume > 127) {
            return 127;
        }
        return volume;
    }
    return handle->mVolume;
}

BOOL MapFgmHandle::Play(s32 soundId) {
    TryAddMapFgmHandle(this);
    if (HSN::FgmHandle::Play(soundId) != FALSE) {
        HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(this));
        return TRUE;
    }
    return FALSE;
}

BOOL MapFgmHandle::Replay(s32 soundId) {
    TryAddMapFgmHandle(this);
    if (HSN::FgmHandle::Replay(soundId) != FALSE) {
        HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(this));
        return TRUE;
    }
    return FALSE;
}

void RefreshMapFgmVolume(MapFgmHandle *handle) {
    handle->HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(handle));
}

void MapFgmHandle::SetVolume(s32 volume) {
    BOOL changed = TryAddMapFgmHandle(this);
    if (mVolume != volume) {
        mVolume = volume;
        changed = TRUE;
    }
    if (changed != 0) {
        RefreshMapFgmVolume(this);
    }
}

s32 GetMapFgmVolume(MapFgmHandle *handle) {
    return handle->mVolume;
}

MapFgmList *GetMapFgmList() {
    return gMapFgmList;
}

BOOL TryAddMapFgmHandle(MapFgmHandle *handle) {
    if (handle->mList == NULL && gMapFgmList != NULL) {
        AddMapFgmHandle(GetMapFgmList(), handle);
        return TRUE;
    }
    return FALSE;
}

void RemoveMapFgmHandleFromList(MapFgmHandle *handle) {
    if (handle->mList) {
        RemoveMapFgmHandle(handle->mList, handle);
    }
}

MapFgmList *gMapFgmList;

MapFgmList::~MapFgmList() {
    if (gMapFgmList == this) {
        gMapFgmList = NULL;
    }
    while (mHead != NULL) {
        RemoveMapFgmHandle(this, mHead);
    }
}

void SetMapFgmListVolume(MapFgmList *list, s32 volume) {
    MapFgmHandle *handle;
    if (list->mVolume != volume) {
        list->mVolume = volume;
        handle = list->mHead;
        while (handle != NULL) {
            RefreshMapFgmVolume(handle);
            handle = handle->mNextHandle;
        }
    }
}

void AddMapFgmHandle(MapFgmList *list, MapFgmHandle *handle) {
    handle->mPrevHandle = NULL;
    handle->mNextHandle = list->mHead;
    if (handle->mNextHandle != NULL) {
        handle->mNextHandle->mPrevHandle = handle;
    }
    handle->mList = list;
    list->mHead = handle;
}

s32 RemoveMapFgmHandle(MapFgmList *list, MapFgmHandle *handle) {
    if (handle->mPrevHandle != NULL) {
        handle->mPrevHandle->mNextHandle = handle->mNextHandle;
    }
    if (handle->mNextHandle != NULL) {
        handle->mNextHandle->mPrevHandle = handle->mPrevHandle;
    }
    if (list->mHead == handle) {
        list->mHead = handle->mNextHandle;
    }
    handle->mNextHandle = NULL;
    handle->mPrevHandle = NULL;
    handle->mList = NULL;
    return 0;
}
