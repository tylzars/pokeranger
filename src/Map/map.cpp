#pragma thumb off

#include "Map/map.h"
#include "Character/character_mgr.h"
#include "Map/spawn_slot_setup_and_spawns.h"
#include "Map/map_special.h"
#include "Map/map_arrows.h"
#include "Map/map_bg.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Mission/mission_variables.h"
#include "Memory/new_and_block_alloc.h"
#include "File/data_file_entry_find.h"
#include "Camera/shake_pattern_start.h"
#include "Graphics/color_fade_class.h"
#include "fixed_vector_math_4.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Capture/capture_line_class.h"
#include "Map/spawn_slot.h"
#include "Character/script_control_create.h"
#include "Player/player_states_and_movement.h"
#include "Map/spawn_section_nop.h"
#include "Weather/map_weather_and_scroll_paths.h"
#include "Collision/coll_common.h"
#include "Character/map_characters_and_player_ids.h"
#include "Pokemon/pokemon_list_update_and_draw.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Math/hardware_divide.h"
#include "Graphics/call_queue.h"
#include "Memory/new_and_delete.h"
#include "fixed_vector_math.h"
#include "registers.h"
#include "Menu/menu_screens.h"
#include "Collision/hit_area.h"
#include "Camera/map_screen_shake.h"
#include "Camera/screen_shake_step_and_calls.h"
#include "Effect/effect_mgr.h"
#include "Graphics/shadow_mgr.h"
#include "Yakumono/yakumono.h"
#include "Item/item.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Message/text_printer.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Script/script_commands.h"
#include "Mission/mission_data_and_triggers.h"
#include "Map/map_data.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Player/player_data.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data.h"
#include "Graphics/screen_fade.h"
#include "File/cached_data_file_ref_release.h"
#include "Effect/effect_file_cache.h"
#include "Pokemon/pokemon.h"
#include "Character/character_tint_and_velocity.h"
#include "Character/character_handle_set.h"
#include "Capture/time_bonus_numbers.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Graphics/bg_chars_blocks.h"
#include "Message/message_window.h"
#include "Save/play_stats_add.h"
#include "Message/message_bitmap_class.h"
#include "Message/message_text_mgr.h"
#include "Message/message_window_show_close.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Math/random.h"
#include "code_020c1504.h"
#include "Pokemon/notice_rate_numbered_effects.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/states_heal_and_hold.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/flying_effect.h"
#include "Save/play_stats_get.h"
#include "Save/play_stats_add_entry.h"
#include "Collision/wall_moves_and_map_bg.h"
#include "Character/control_set_wait.h"
#include "Character/control_remove.h"
#include "Camera/map_camera.h"
#include "Sprite/billboard_init.h"
#include "Graphics/palette_blend_construct.h"
#include "Sprite/anim_player_construct.h"
#include "Graphics/texture_vram.h"
#include "File/file_init_and_open.h"
#include "File/data_file_load.h"
#include "Sound/sound_mgr.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "File/compressible_file.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Character/character_talk.h"
#include "Player/player_timers_and_step_effects.h"

inline SeededRandomState::SeededRandomState() {
    u32 seed = OS_GetTick() | 1;
    mSeed = seed;
    mValue = seed;
}

inline GlobalCollisionList::~GlobalCollisionList() {
    gCollisionListPointer = 0;
}

static const DamageEffectParams gDamageEffectParams[5] = {{0, 0, 0}, {4, 16, 1}, {8, 32, 1}, {12, 48, 1}, {16, 64, 1}};

static const MapFgmSequenceParams gMapFgmSequences[7] = {
    {1, {0, SE_DOOR01, 0, 0, 0, 0, 0, 0, 0, 0}, {0, SE_DOOR01, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3, {0, SE_DOOR02, 0, 0, 0, 0, 0, 0, 0, 0}, {0, SE_DOOR02, 0, 0, 0, 0, 0, 0, 0, 0}},
    {5, {0, SE_ELEVATOR, 80, SE_DOOR02, 0, 0, 0, 0, 0, 0}, {0, SE_DOOR02, 65, SE_ELEVATOR, 0, 0, 0, 0, 0, 0}},
    {7, {0, SE_KAIDAN, 0, 0, 0, 0, 0, 0, 0, 0}, {0, SE_KAIDAN, 0, 0, 0, 0, 0, 0, 0, 0}},
    {9, {0, SE_FLD_WARP_ON, 0, 0, 0, 0, 0, 0, 0, 0}, {0, SE_FLD_WARP_OFF, 0, 0, 0, 0, 0, 0, 0, 0}},
    {6,
     {20, SE_ELEVATOR, 70, SE_DOOR02, 190, SE_DOOR02, 40, SE_ELEVATOR, 40, 65535},
     {20, SE_ELEVATOR, 70, SE_DOOR02, 190, SE_DOOR02, 40, SE_ELEVATOR, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};

GlobalCollisionList gCollisionList;
MapMgr *gMapMgr = 0;

static inline BOOL IsMapParamsArrowsOff(MapParams *params) {
    if (params != NULL) {
        return params->mExtrasDisabled != 0;
    }
    return FALSE;
}

static inline BOOL IsMapParamsFgmKept(MapParams *params) {
    if (params != NULL) {
        return params->mPlayerActionsDisabled != 0;
    }
    return FALSE;
}

static inline BOOL IsMapMissionVariableSet(u32 variableId) {
    if (GetVariable(gMissionState, variableId) > 0) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsMapSpeciesNoCaptured(u8 *captureCounts, s32 i) {
    if (captureCounts != NULL) {
        return (captureCounts[i] & 1) > 0;
    }
    return FALSE;
}

// Builds a map from its load parameters: backgrounds, arrows, spawns, events and saved state.
Map::Map(MapLoadParams *loadParams, SaveData *reloadState, s32 effectCount, s32 emitterCount, s32 fileCacheSize)
    : MapData(loadParams->mMapId), mFgmList(0, 127), mWeather(this), mCharacterList(0), mPokemonList(0),
      mEffectMgr(effectCount, emitterCount, fileCacheSize, &mHitAreas), mMapBg(0), mSecondMapBg(0), mCaptureLine(0),
      mFgmFadeState(MAP_FGM_FADE_STATE_NONE), mFgmFadeTimer(0), mFgmFadeDelayTimer(0), mFgmVolume(0x7f000),
      mDrawHidden(0), mMosaicShakeActive(0), mRevealsHiddenPokemon(0), mIsCompe(loadParams->mIsCompe),
      mDarkTintRequested(0), mDarkTintActive(0), mGrayTintOn(0), mDimRequested(0), mDimActive(0), mUpdateDisabled(0),
      mRefCount(1), mMosaicShakeFrames(0), mFgmSequenceActive(0), mUpdateMode(loadParams->mUpdateMode), mEventCount(0),
      mEvents(0), mYakumonoMessageCount(0), mYakumonoMessages(0) {
    s32 mapMessageCount;
    MapCellOverride *cellOverride;
    s32 indexOrCount;
    s32 k;
    MapBgParams bgParams;
    ConstructColorFadeEx(&mColorFades[0], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[1], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[2], 0x7fff, 0);
    ConstructColorFadeEx(&mColorFades[3], 0x7fff, 31);
    ConstructColorFadeEx(&mColorFades[4], 0x7fff, 0);
    mSpecial = NULL;
    BindFgmList();
    if (loadParams->mUnk_0e == 0) {
        if (mMapId == MAP_CITY_O2) {
            if (GetVariable(gMissionState, 0x100069) > 0) {
                SetMapDarkTint(this, TRUE, 0, 0xffff);
            }
        }
    }
    if (loadParams->mUnk_0e == 0) {
        switch (mMapId) {
            case MAP_FACTORY_A:
                break;
            case MAP_FACTORY_I:
            case MAP_FACTORY_L:
            case MAP_FACTORY_O:
            case MAP_FACTORY_P:
                if (GetVariable(gMissionState, 0x100072) > 0) {
                    SetMapGrayTint(this, TRUE, 0, 0xffff);
                }
                break;
            case MAP_FACTORY_B:
            case MAP_FACTORY_E1:
            case MAP_FACTORY_E2:
            case MAP_FACTORY_F:
            case MAP_FACTORY_H:
            case MAP_FACTORY_M:
            case MAP_FACTORY_Q:
                if (GetVariable(gMissionState, 0x100071) > 0) {
                    SetMapGrayTint(this, TRUE, 0, 0xffff);
                }
                break;
            case MAP_FACTORY_N:
            case MAP_FACTORY_V:
            case MAP_FACTORY_W:
                if (GetVariable(gMissionState, 0x100079) > 0) {
                    SetMapGrayTint(this, TRUE, 0, 0xffff);
                }
                break;
        }
    }
    // Cell overrides come from a pool linked both ways, needed only where there is collision data.
    if (mCollHeader != NULL) {
        mCellOverrides = (MapCellOverride *) AllocBlock(0xa000);
        cellOverride = mCellOverrides;
        for (indexOrCount = 0; indexOrCount < 0x800; indexOrCount++) {
            cellOverride->mPrev = cellOverride - 1;
            cellOverride->mNext = cellOverride + 1;
            cellOverride++;
        }
        mCellOverrides->mPrev = NULL;
        mCellOverrides[0x7ff].mNext = NULL;
        mFreeCellOverrides = mCellOverrides;
    } else {
        mCellOverrides = NULL;
        mFreeCellOverrides = NULL;
    }
    mParams = &gMapMgr->mMapParams[loadParams->mMapId];
    bgParams.mIsBlank = 0;
    bgParams.mBgNumber = 3;
    bgParams.mPriority = 2;
    bgParams.mChars = mBgParts[0].mChars;
    bgParams.mCharsSize = mBgParts[0].mCharsSize;
    bgParams.mTileBytes = 0x40;
    bgParams.mPalette = mBgParts[0].mPalette;
    bgParams.mPaletteSize = mBgParts[0].mPaletteSize;
    bgParams.mScreenMap = mBgParts[0].mScreenMap;
    bgParams.mMapWidth = mBgParts[0].mMapWidth;
    bgParams.mMapHeight = mBgParts[0].mMapHeight;
    bgParams.mMapCellWidth = mMapCellWidth;
    bgParams.mMapCellHeight = mMapCellHeight;
    bgParams.mCellTiles = mCellTiles;
    bgParams.mAnimScripts = mAnimScripts;
    s32 playerCount = gGameData->mPlayerCount;
    bgParams.mAnimsWriteCopies = playerCount > 1 && loadParams->mReusesLoadedMap == 0;
    mMapBg = new MapBg(&bgParams);
    if (mParams->mSecondBgKind != 0 && mBgParts[1].mChars != 0) {
        bgParams.mIsBlank = 0;
        bgParams.mBgNumber = 2;
        if (mParams->mSecondBgKind == SECOND_BG_KIND_FRONT) {
            bgParams.mPriority = 1;
        } else {
            bgParams.mPriority = 3;
        }
        bgParams.mChars = mBgParts[1].mChars;
        bgParams.mCharsSize = mBgParts[1].mCharsSize;
        bgParams.mTileBytes = 0x40;
        bgParams.mPalette = mBgParts[1].mPalette;
        bgParams.mPaletteSize = mBgParts[1].mPaletteSize;
        bgParams.mScreenMap = mBgParts[1].mScreenMap;
        bgParams.mMapWidth = mBgParts[1].mMapWidth;
        bgParams.mMapHeight = mBgParts[1].mMapHeight;
    } else {
        bgParams.mIsBlank = 1;
        bgParams.mBgNumber = 2;
        bgParams.mPriority = 3;
    }
    mSecondMapBg = new MapBg(&bgParams);
    // On two maps the background animations and the flows stay still once a mission variable is set.
    s32 isMap112Still = 0;
    if (mMapId == MAP_FACTORY_F) {
        if (IsMapMissionVariableSet(0x100071)) {
            isMap112Still = 1;
        }
    }
    s32 isMap115Still = 0;
    if (mMapId == MAP_FACTORY_L) {
        if (IsMapMissionVariableSet(0x100072)) {
            isMap115Still = 1;
        }
    }
    if (isMap112Still == 0 && isMap115Still == 0) {
        u8 *bgAnim = FindDataFileEntry(mData, "BgAnimDefault");
        if (bgAnim == NULL) {
            bgAnim = FindDataFileEntry(mData, "DEFAULT");
        }
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "BgAnimDefault2");
        if (bgAnim == NULL) {
            bgAnim = FindDataFileEntry(mData, "DEFAULT2");
        }
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT3");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT4");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT5");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT6");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT7");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT8");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT9");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT10");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
        bgAnim = FindDataFileEntry(mData, "DEFAULT11");
        if (bgAnim != NULL) {
            StartMapBgAnimWrapper(mMapBg, (BgAnimCommand *) bgAnim);
        }
    }
    if (mMapId == MAP_SHRINE_A) {
        if (GetVariable(gMissionState, 0x10006e) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == MAP_FACTORY_A) {
        if (GetVariable(gMissionState, 0x10006f) > 0) {
            StartMapAnimByIndex(this, 7);
        }
    } else if (mMapId == MAP_FACTORY_V) {
        if (GetVariable(gMissionState, 0x100070) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == MAP_ENEMYBASE_A) {
        if (GetVariable(gMissionState, 0x100074) > 0) {
            StartMapAnimByIndex(this, 3);
        }
    } else if (mMapId == MAP_VOLCANO_K) {
        if (GetVariable(gMissionState, 0x100075) > 0) {
            StartMapAnimByIndex(this, 5);
        }
    }
    InitSizeAndOrigin();
    mLookAtInMap.x = 0x10000;
    mLookAtInMap.y = 0;
    mLookAtInMap.z = 0xc000;
    VEC_Add(&mOrigin, &mLookAtInMap, &mLookAt);
    if (mParams->mExtrasDisabled == 0) {
        mArrows = new MapArrows(this);
    } else {
        mArrows = NULL;
    }
    indexOrCount = mCollEntryCount;
    if (indexOrCount > 0) {
        mCollEntryEnabled = (u8 *) AllocBlock(indexOrCount);
        for (s32 j = 0; j < indexOrCount; j++) {
            mCollEntryEnabled[j] = 1;
        }
    } else {
        mCollEntryEnabled = NULL;
    }
    if (mCollEntryEnabled != NULL) {
        if (mMapId == MAP_HARBOR_A) {
            mCollEntryEnabled[1] = 0;
        }
        for (k = 0; k < indexOrCount; k++) {
            MapCollEntry *collEntry = GetMapCollEntry(k);
            if (collEntry != NULL) {
                if (collEntry->mKind == 100) {
                    mCollEntryEnabled[k] = 0;
                }
            }
        }
    }
    if (mParams->mExtrasDisabled == 0) {
        mSpeciesNoCaptureCounts = (u8 *) AllocBlock(0xd6);
        if (mSpeciesNoCaptureCounts != NULL) {
            for (s32 j = 0; j < 0xd6; j++) {
                mSpeciesNoCaptureCounts[j] = IsMapSpeciesNoCaptured(mSpeciesNoCaptureCounts, j);
            }
        }
    } else {
        mSpeciesNoCaptureCounts = NULL;
    }
    u8 *spawnList = 0;
    // The spawn list depends on how the map is entered: free play, a mission or the common list.
    if (loadParams->mUnk_0e != 0) {
        if (loadParams->mIsFreeMode != 0) {
            spawnList = FindDataFileEntry(mData, "freemode");
        } else if (loadParams->mUsesCommonEntry != 0) {
            spawnList = FindDataFileEntry(mData, "common");
        } else if (loadParams->mMapMissionId != -1) {
            MissionSpawnEntry *missionEntry = (MissionSpawnEntry *) FindDataFileEntry(mData, "mission");
            if (missionEntry != NULL) {
                for (; missionEntry->mMissionId != -1; missionEntry++) {
                    if (missionEntry->mMissionId == loadParams->mMapMissionId) {
                        spawnList = missionEntry->mSpawnList;
                        break;
                    }
                }
            }
        }
    } else {
        s32 missionId = loadParams->mMapMissionId;
        if (missionId == 0) {
            spawnList = FindDataFileEntry(mData, "freemode");
        } else if (missionId != -1) {
            MissionSpawnEntry *missionEntry = (MissionSpawnEntry *) FindDataFileEntry(mData, "mission");
            if (missionEntry != NULL) {
                for (; missionEntry->mMissionId != -1; missionEntry++) {
                    if (missionEntry->mMissionId == missionId) {
                        spawnList = missionEntry->mSpawnList;
                        break;
                    }
                }
            }
        }
        if (spawnList == NULL) {
            spawnList = FindDataFileEntry(mData, "common");
        }
    }
    if (NopGetSpawnSection(loadParams->mMapId) != NULL) {
        spawnList = NopGetSpawnSection(loadParams->mMapId);
    }
    mSpawnMgr = new MapSpawnMgr(this, (MapObjectSpawnList *) spawnList, reloadState);
    mSpecial = CreateMapSpecial(this, reloadState);
    if (isMap112Still != 0 || isMap115Still != 0) {
        if (mSpecial != NULL) {
            mSpecial->SetFlowKindSpeed(0, 0);
        }
        if (mSpecial != NULL) {
            mSpecial->SetFlowKindSpeed(1, 0);
        }
        if (mSpecial != NULL) {
            mSpecial->SetFlowKindSpeed(2, 0);
        }
        if (mSpecial != NULL) {
            mSpecial->SetFlowKindSpeed(3, 0);
        }
    }
    indexOrCount = gMapMgr->mEventCount;
    if (indexOrCount > 0) {
        s32 mapEventCount = 0;
        MapEvent *allEvents = gMapMgr->mEvents;
        for (s32 j = 0; j < indexOrCount; j++) {
            MapEvent *event = &allEvents[j];
            if (event->mMapId == mMapId) {
                mapEventCount++;
            }
        }
        if (mapEventCount > 0) {
            s32 eventIndex = 0;
            MapEvent *mapEvents = (MapEvent *) AllocBlock(mapEventCount * 0x58);
            for (s32 j = 0; j < indexOrCount; j++) {
                MapEvent *sourceEvent = &allEvents[j];
                if (sourceEvent->mMapId == mMapId) {
                    MapEvent *destEvent = &mapEvents[eventIndex];
                    destEvent->mEventId = sourceEvent->mEventId;
                    destEvent->mMapId = sourceEvent->mMapId;
                    destEvent->mKind = sourceEvent->mKind;
                    destEvent->mCorners = sourceEvent->mCorners;
                    eventIndex++;
                    destEvent->mConditions = sourceEvent->mConditions;
                }
            }
            mEvents = mapEvents;
            mEventCount = mapEventCount;
        }
    }
    indexOrCount = gMapMgr->mYakumonoMessageCount;
    if (indexOrCount > 0) {
        YakumonoMessage *allMessages = gMapMgr->mYakumonoMessages;
        mapMessageCount = 0;
        for (s32 j = 0; j < indexOrCount; j++) {
            YakumonoMessage *message = &allMessages[j];
            if (message->mMapId == mMapId) {
                mapMessageCount++;
            }
        }
        if (mapMessageCount > 0) {
            s32 messageIndex = 0;
            YakumonoMessage *mapMessages = (YakumonoMessage *) AllocBlock(mapMessageCount * 0x3c);
            for (s32 j = 0; j < indexOrCount; j++) {
                YakumonoMessage *sourceMessage = &allMessages[j];
                if (sourceMessage->mMapId == mMapId) {
                    YakumonoMessage *destMessage = &mapMessages[messageIndex];
                    destMessage->mMessageId = sourceMessage->mMessageId;
                    destMessage->mMapId = sourceMessage->mMapId;
                    destMessage->mYakumonoId = sourceMessage->mYakumonoId;
                    destMessage->mSpawnCharacterId = sourceMessage->mSpawnCharacterId;
                    destMessage->mUnk_0a = sourceMessage->mUnk_0a;
                    messageIndex++;
                    destMessage->mUnk_0c = sourceMessage->mUnk_0c;
                }
            }
            mYakumonoMessages = mapMessages;
            mYakumonoMessageCount = mapMessageCount;
        }
    }
    if (reloadState != NULL && reloadState->mMapState.mIsWritten != 0 && reloadState->mMapState.mGrayTintOn != 0) {
        SetMapGrayTint(this, TRUE, 0, reloadState->mMapState.mGrayTintColor);
    }
    if (reloadState != NULL && reloadState->mMapState.mShakePatternId != 0) {
        StartShakePattern(&mScreenShake, reloadState->mMapState.mShakePatternId);
    }
    MapParams *mapParams = mParams;
    if (!IsMapParamsArrowsOff(mapParams) && !IsMapParamsFgmKept(mapParams)) {
        mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
        mFgmFadeTimer = 0;
    }
    UnbindFgmList();
}

Map::~Map() {
    if (mSpeciesNoCaptureCounts != 0) {
        FreeBlock(mSpeciesNoCaptureCounts);
    }
    if (mMapBg != 0) {
        delete mMapBg;
    }
    if (mSecondMapBg != 0) {
        delete mSecondMapBg;
    }
    if (mSpawnMgr != 0) {
        delete mSpawnMgr;
    }
    if (mArrows != 0) {
        delete mArrows;
    }
    if (mSpecial != 0) {
        delete mSpecial;
    }
    if (mCellOverrides != 0) {
        FreeBlock(mCellOverrides);
    }
    if (mCollEntryEnabled != 0) {
        FreeBlock(mCollEntryEnabled);
    }
    if (mSequenceFgm.IsPlaying() != FALSE) {
        mSequenceFgm.Stop(0);
    }
    if (mEvents != 0) {
        FreeBlock(mEvents);
    }
    if (mYakumonoMessages != 0) {
        FreeBlock(mYakumonoMessages);
    }
}

void Map::SaveMapState(SaveData *saveData) {
    saveData->mMapState.mIsWritten = 1;
    saveData->mMapState.mMapId = mMapId;
    saveData->mMapState.mShakePatternId = 0;
    if (mScreenShake.mRandomShakeEnabled != 0 || mScreenShake.mPatternId != 0) {
        u32 shakePatternId = mScreenShake.mPatternId;
        if (shakePatternId - 5 <= 3) {
            saveData->mMapState.mShakePatternId = shakePatternId;
        }
    }
    if (mSpawnMgr != NULL) {
        SaveMapCharacters(mSpawnMgr, saveData, this);
    }
    if (mSpecial != NULL) {
        mSpecial->SaveState(&saveData->mMapState.mSpecialState);
    }
    if (mGrayTintOn != 0) {
        saveData->mMapState.mGrayTintOn = 1;
        saveData->mMapState.mGrayTintColor = mColorFades[1].mEndColor;
    } else {
        saveData->mMapState.mGrayTintOn = 0;
        saveData->mMapState.mGrayTintColor = 0x7fff;
    }
}

void Map::InitSizeAndOrigin() {
    mSize.x = mBgParts[0].mMapWidth << 12;
    mSize.y = 0;
    mSize.z = mBgParts[0].mMapHeight << 12;
    mOrigin = gMapMgr->FindFreeMapOrigin(&mSize);
}

void Map::UpdateMosaicShake() {
    if (mMosaicShakeActive != 0) {
        reg_G2_BG3CNT |= 0x40;
        if (mMosaicShakeFrames < 43) {
            s32 mosaicSize = (mMosaicShakeFrames / 3) & 7;
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE, mosaicSize, mosaicSize);
        } else {
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE, 0, 0);
        }
        u8 frames = mMosaicShakeFrames;
        if (frames == 0) {
            StartShakePattern3(&mScreenShake);
        } else if (frames == 50) {
            mRevealsHiddenPokemon = 1;
        } else if (frames == 60) {
            ResetScreenShake(&mScreenShake);
        } else if (frames > 60) {
            mMosaicShakeActive = 0;
            mRevealsHiddenPokemon = 0;
        }
        mMosaicShakeFrames = mMosaicShakeFrames + 1;
    }
}

s32 Map::GetFgmVolume() {
    return mFgmList.mVolume;
}

// Advances the map's color fades and sound queue and gives the combined tint to its backgrounds.
s32 Map::UpdateEffectsAndState() {
    // Each step of the queued sounds starts when the wait before it runs out.
    if (mFgmSequenceActive != 0) {
        if (mFgmSequence.mSteps[0].mTimer != 0) {
            mFgmSequence.mSteps[0].mTimer = mFgmSequence.mSteps[0].mTimer - 1;
        } else {
            mSequenceFgm.Stop(0);
            if (mFgmSequence.mSteps[0].mFgmId != -1) {
                mSequenceFgm.Play(mFgmSequence.mSteps[0].mFgmId);
                for (s32 i = 0; i < 4; i++) {
                    mFgmSequence.mSteps[i].mTimer = mFgmSequence.mSteps[i + 1].mTimer;
                    mFgmSequence.mSteps[i].mFgmId = mFgmSequence.mSteps[i + 1].mFgmId;
                }
                mFgmSequence.mSteps[4].mTimer = 0;
                mFgmSequence.mSteps[4].mFgmId = 0;
                if (mFgmSequence.mSteps[0].mFgmId == 0) {
                    mFgmSequenceActive = 0;
                }
            } else {
                mFgmSequenceActive = 0;
            }
        }
    }
    AdvanceColorFade(&mColorFades[4]);
    AdvanceColorFade(&mColorFades[0]);
    if (mColorFades[0].mFadeTimer == 0) {
        mDarkTintActive = mDarkTintRequested;
    }
    u16 blendColor = mColorFades[0].mColor;
    AdvanceColorFade(&mColorFades[1]);
    u16 fadeColor = mColorFades[1].mColor;
    s32 greenProduct;
    s32 blueProduct;
    s32 red;
    s32 green;
    s32 blue;
    // The tint is the first four color fades multiplied together, channel by channel.
    StartDivide((blendColor & 31) * (fadeColor & 31), 31);
    greenProduct = (blendColor & 0x3e0) >> 5;
    greenProduct *= (fadeColor & 0x3e0) >> 5;
    red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    blueProduct = (blendColor & 0x7c00) >> 10;
    blueProduct *= (fadeColor & 0x7c00) >> 10;
    green = GetDivideQuotient();
    blue = FX_DivS32(blueProduct, 31);
    u16 firstBlend = red | (green << 5) | (blue << 10);
    AdvanceColorFade(&mColorFades[2]);
    if (mColorFades[2].mFadeTimer == 0) {
        mDimActive = mDimRequested;
    }
    fadeColor = mColorFades[2].mColor;
    StartDivide((firstBlend & 31) * (fadeColor & 31), 31);
    greenProduct = (firstBlend & 0x3e0) >> 5;
    greenProduct *= (fadeColor & 0x3e0) >> 5;
    red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    blueProduct = (firstBlend & 0x7c00) >> 10;
    blueProduct *= (fadeColor & 0x7c00) >> 10;
    green = GetDivideQuotient();
    blue = FX_DivS32(blueProduct, 31);
    AdvanceColorFade(&mColorFades[3]);
    blendColor = red | (green << 5) | (blue << 10);
    fadeColor = mColorFades[3].mColor;
    StartDivide((blendColor & 31) * (fadeColor & 31), 31);
    greenProduct = (blendColor & 0x3e0) >> 5;
    greenProduct *= (fadeColor & 0x3e0) >> 5;
    red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    blueProduct = (blendColor & 0x7c00) >> 10;
    blueProduct *= (fadeColor & 0x7c00) >> 10;
    green = GetDivideQuotient();
    blue = FX_DivS32(blueProduct, 31);
    u16 tintColor = red | (green << 5) | (blue << 10);
    if (mMapBg != NULL) {
        SetMapBgTintColor(mMapBg, tintColor);
    }
    if (mSecondMapBg != NULL) {
        SetMapBgTintColor(mSecondMapBg, tintColor);
    }
    if (mSpecial != NULL) {
        mSpecial->Update();
    }
    if (mArrows != NULL) {
        UpdateMapArrowFacing(mArrows);
    }
    UpdateMosaicShake();
    return 0;
}

s32 Map::UpdateSpawns() {
    Map *previousMap = gMapMgr->mCurrentMap;
    gMapMgr->mCurrentMap = this;
    if (mSpawnMgr != NULL) {
        UpdateSpawnSlots(mSpawnMgr, this, FALSE);
    }
    gMapMgr->mCurrentMap = previousMap;
    return 0;
}

void Map::AdvanceSpawnConditions() {
    if (mSpawnMgr != NULL) {
        AdvanceSpawnGeneConditions(mSpawnMgr, this);
    }
}

s32 Map::UpdateAll() {
    s32 result = UpdateEffectsAndState();
    UpdateMapWeather(&mWeather);
    if (mUpdateDisabled != 0) {
        return result;
    }
    UpdateMapCharacters(&mCharacterList);
    NopMapBg(mMapBg);
    if (mSecondMapBg != NULL) {
        NopMapBg(mSecondMapBg);
    }
    UpdatePokemonList(&mPokemonList);
    AdvanceAllYakumono(&mYakumonoList);
    UpdateAllItems(&mItemList);
    UpdateEffectMgr(&mEffectMgr);
    UpdateHitAreas(&mHitAreas);
    UpdateCollisions(&gCollisionList);
    UpdateScreenShake(&mScreenShake);
    MoveMapCharacters(&mCharacterList);
    UpdatePokemonMovement(&mPokemonList);
    UpdateMapCharactersAfterMove(&mCharacterList);
    PlacePokemonSprites(&mPokemonList);
    return result;
}

void Map::Animate() {
    AnimateMapCharacters(&mCharacterList);
    AnimatePokemonList(&mPokemonList);
    AnimateAllYakumono(&mYakumonoList);
    AnimateAllItems(&mItemList);
    AdvanceAllEffectsAtPlayRate(&mEffectMgr);
    AnimateMapWeather(&mWeather);
    if (mArrows != NULL) {
        AnimateMapArrows(mArrows);
    }
}

BOOL Map::UsesBlackDim() {
    return TRUE;
}

void Map::DrawWhiteDimPolygon() {
    s32 alpha = 0;
    u16 color;
    if (mDimActive != 0 || mDimRequested != 0) {
        if (UsesBlackDim() == FALSE) {
            alpha = mColorFades[2].mAlpha;
            color = mColorFades[2].mColor;
        }
    }
    if (alpha > 0) {
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_COLOR = color;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (alpha << 16);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

// Draws nothing and returns FALSE while its colour fade is fully transparent.
BOOL Map::DrawCoverPolygon() {
    s32 alpha = mColorFades[4].mAlpha;
    if (alpha > 0) {
        u32 polygonAttr = 0x160000c0 | (alpha << 16);
        u16 color = mColorFades[4].mColor;
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_COLOR = color;
        reg_G3_POLYGON_ATTR = polygonAttr;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0xf00a;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
        return TRUE;
    }
    return FALSE;
}

void Map::SetFirstMapBgScroll(s32 scrollX, s32 scrollY) {
    if (mMapBg != NULL) {
        SetMapBgScroll(mMapBg, scrollX, scrollY);
    }
}

void Map::SetSecondMapBgScroll(s32 scrollX, s32 scrollY) {
    MapBg *mapBg = mSecondMapBg;
    if (mapBg == NULL) {
        return;
    }
    MapParams *mapParams = mParams;
    u16 widthTiles = mapParams->mSecondBgWidthTiles;
    u16 heightTiles;
    if (widthTiles == 0 || (heightTiles = mapParams->mSecondBgHeightTiles) == 0) {
        SetMapBgScroll(mapBg, scrollX, scrollY);
        return;
    }
    s32 scaleX = ((widthTiles * 8 - 256) << 12) / (mBgParts[0].mMapWidth * 8 - 256);
    s32 scaleY = ((heightTiles * 8 - 192) << 12) / (mBgParts[0].mMapHeight * 8 - 192);
    SetMapBgScroll(mapBg, (((scrollX - 128) * scaleX) >> 12) + 128, (((scrollY - 96) * scaleY) >> 12) + 96);
}

// Draws the map's backgrounds, shadows, sprites, effects, weather and arrows.
void Map::DrawAll(MapCamera *camera) {
    s32 scrollX = mLookAtInMap.x >> 9;
    s32 scrollY = mLookAtInMap.z >> 9;
    SetFirstMapBgScroll(scrollX, scrollY);
    SetSecondMapBgScroll(scrollX, scrollY);
    AdvanceMapBgAnims(mMapBg);
    if (mSecondMapBg != NULL) {
        AdvanceMapBgAnims(mSecondMapBg);
    }
    if (mDrawHidden == 0) {
        DrawWhiteDimPolygon();
        if (mDarkTintActive == 0) {
            if (camera->SetupMapView(this) != FALSE) {
                SetupShadowDraw(gShadowMgr);
                DrawMapCharacterShadows(&mCharacterList);
                DrawPokemonShadows(&mPokemonList);
                DrawAllYakumonoShadows(&mYakumonoList);
                DrawQueuedShadows(gShadowMgr);
                camera->ReleaseMapView();
            }
        }
        if (camera->SetupMapView(this) != FALSE) {
            DrawMapCharacters(&mCharacterList);
            DrawPokemonList(&mPokemonList);
            DrawAllYakumono(&mYakumonoList);
            DrawAllItems(&mItemList);
            DrawAllEffects(&mEffectMgr, 0x7fff);
            camera->ReleaseMapView();
        }
        if (camera->SetupMapView(this) != FALSE) {
            DrawPokemonDiscs(&mPokemonList);
            DrawParticleEffects(&mEffectMgr, 0x7fff);
            camera->ReleaseMapView();
        }
        DrawCoverPolygon();
        if ((mDimActive == 0 && mDimRequested == 0) || mWeather.mWCircle.mRunning != 0) {
            if (mSpecial != NULL) {
                mSpecial->UpdateWeather();
            }
            DrawMapWeather(&mWeather);
        }
        if (mDimActive == 0 && mDimRequested == 0) {
            if (camera->SetupMapView(this) != FALSE) {
                if (mArrows != NULL) {
                    DrawMapArrows(mArrows);
                }
                camera->ReleaseMapView();
            }
        }
        // The flagged Pokemon are drawn once more, over the cover.
        if (DrawCoverPolygon() != FALSE) {
            if (camera->SetupMapView(this) != FALSE) {
                DrawFlaggedPokemon(&mPokemonList);
                camera->ReleaseMapView();
            }
        }
    }
}

BOOL Map::BindFgmList() {
    gMapFgmList = &mFgmList;
    return TRUE;
}

void Map::UnbindFgmList() {
    gMapFgmList = NULL;
}

// Moves the map's volume toward full, half or silent over the fade's frames and applies it.
void Map::UpdateFgmVolume() {
    if (mFgmFadeState == MAP_FGM_FADE_STATE_OUT) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0;
            mFgmFadeState = MAP_FGM_FADE_STATE_NONE;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (-mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume < 0) {
                mFgmVolume = 0;
            }
        }
    } else if (mFgmFadeState == MAP_FGM_FADE_STATE_IN) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0x7f000;
            mFgmFadeState = MAP_FGM_FADE_STATE_NONE;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (0x7f000 - mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume > 0x7f000) {
                mFgmVolume = 0x7f000;
            }
        }
    } else if (mFgmFadeState == MAP_FGM_FADE_STATE_HALF) {
        if (mFgmFadeTimer <= 0) {
            mFgmVolume = 0x3f000;
            mFgmFadeState = MAP_FGM_FADE_STATE_NONE;
        } else if (mFgmFadeDelayTimer > 0) {
            mFgmFadeDelayTimer = mFgmFadeDelayTimer - 1;
        } else {
            mFgmVolume = mFgmVolume + (0x3f000 - mFgmVolume) / mFgmFadeTimer;
            mFgmFadeTimer = mFgmFadeTimer - 1;
            if (mFgmVolume < 0) {
                mFgmVolume = 0;
            } else if (mFgmVolume > 0x7f000) {
                mFgmVolume = 0x7f000;
            }
        }
    }
    // The alpha of the fifth color fade turns the sound down further.
    s32 listVolume = mFgmList.mVolume;
    s32 coverAlpha = mColorFades[4].mAlpha;
    s32 volume;
    if (coverAlpha <= 0) {
        volume = mFgmVolume >> 12;
    } else {
        volume = (mFgmVolume * (30 - coverAlpha) / 30) >> 12;
    }
    if (volume < 0) {
        volume = 0;
    } else if (volume > 127) {
        volume = 127;
    }
    if (listVolume != volume) {
        SetMapFgmListVolume(&mFgmList, volume);
    }
}

void SetMapFgmPointVolumeScale(Map *map, s32 volume) {
    MapSpecial *special = map->mSpecial;
    if (special != NULL) {
        s32 clampedVolume = (volume * 127) >> 12;
        if (clampedVolume < 0) {
            clampedVolume = 0;
        } else if (clampedVolume > 127) {
            clampedVolume = 127;
        }
        if (special->mFgmPoints != NULL) {
            special->mFgmPoints->SetVolumeScale(clampedVolume);
        }
    }
}

Vec3 GetMapCollEntryCenter(Map *map, s32 entryIndex) {
    MapCollEntry *entry = map->GetMapCollEntry(entryIndex);
    Vec3 center = map->mOrigin;
    center.x = center.x + (((entry->mMinX + entry->mMaxX + 1) << 12) >> 1);
    center.z = center.z + (((entry->mMinZ + entry->mMaxZ + 1) << 12) >> 1);
    return center;
}

void SetMapCollEntryEnabled(Map *map, s32 entryIndex, BOOL enabled) {
    if (map->mCollEntryEnabled != NULL) {
        map->mCollEntryEnabled[entryIndex] = enabled;
    }
}

BOOL IsMapCollEntryEnabled(Map *map, s32 entryIndex) {
    s32 isEnabled;
    if (gMissionState == NULL || GetVariable(gMissionState, 0x1000d6) != 1) {
        if (map->mCollEntryEnabled != NULL) {
            isEnabled = map->mCollEntryEnabled[entryIndex];
        } else {
            isEnabled = 0;
        }
    } else {
        isEnabled = 0;
    }
    return isEnabled;
}

Vec3 GetMapRecordPosition(Map *map, MapRecord *mapRecord) {
    Vec3 pos = map->mOrigin;
    pos.x = pos.x + ((mapRecord->mOffsetX + (mapRecord->mCellX * 8 + 4)) << 9);
    pos.z = pos.z + ((mapRecord->mCellZ * 8 + 4 - mapRecord->mOffsetZ) << 9);
    return pos;
}

static inline MapTerrainRecord *GetMapTerrainAttrParams(u32 terrain) {
    MapMgr *mapMgr = gMapMgr;
    if (terrain != 0) {
        s32 i;
        for (i = 0; i < 32; i++) {
            if ((terrain & 1) != 0) {
                return &mapMgr->mAttrParams[i];
            }
            terrain >>= 1;
        }
    }
    return NULL;
}

s32 Map::GetMapRecordHeading(MapRecord *mapRecord) {
    s32 direction = mapRecord->mDirection;
    if (direction >= 0 && direction < 8) {
        s32 angle = -direction * RADIANS_EIGHTH_TURN;
        if (angle < -RADIANS_HALF_TURN) {
            return angle + RADIANS_FULL_TURN;
        }
        if (angle > RADIANS_HALF_TURN) {
            angle -= RADIANS_FULL_TURN;
        }
        return angle;
    }
    return RADIANS_HALF_TURN;
}

s32 Map::GetMapTerrainHeight(u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != NULL) {
        s32 height = attrParams->mHeight;
        if (height > 0) {
            return height;
        }
    }
    return 0;
}

s32 Map::GetMapTerrainDepth(u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != NULL) {
        s32 height = attrParams->mHeight;
        if (height < 0) {
            return -height;
        }
    }
    return 0;
}

s32 Map::GetMapTerrainSpeedScale(u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != NULL) {
        u16 speedScale = attrParams->mSpeedScale;
        if (speedScale != 1000) {
            return FX_DivS32(speedScale << 12, 1000);
        }
    }
    return 0x1000;
}

s32 Map::GetMapTerrainAccelScale(u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != NULL) {
        u16 accelScale = attrParams->mAccelScale;
        if (accelScale != 1000) {
            return FX_DivS32(accelScale << 12, 1000);
        }
    }
    return 0x1000;
}

s32 Map::GetMapTerrainDecelScale(u32 terrain) {
    MapTerrainRecord *attrParams = GetMapTerrainAttrParams(terrain);
    if (attrParams != NULL) {
        u16 decelScale = attrParams->mDecelScale;
        if (decelScale != 1000) {
            return FX_DivS32(decelScale << 12, 1000);
        }
    }
    return 0x1000;
}

u32 FindMapSpawnTypeId(Map *map, u32 spawnCharacterId) {
    if (map->mSpawnMgr == NULL) {
        return 0;
    }
    return FindSpawnTypeId(map->mSpawnMgr, spawnCharacterId);
}

u16 GetMapExtraTintColor(Map *mapSnatch) {
    return mapSnatch->mColorFades[3].mColor;
}

void StartMapExtraTint(Map *mapSnatch, u32 color, u32 frames) {
    StartColorFade(&mapSnatch->mColorFades[3], color, 31, frames);
}

u16 GetMapDarkTintColor(Map *mapSnatch) {
    return mapSnatch->mColorFades[0].mColor;
}

void Map::SetBgColorsInverted(BOOL inverted) {
    if (mMapBg != NULL) {
        SetMapBgColorsInverted(mMapBg, inverted);
    }
}

BOOL IsBoxInMapView(Map *map, Vec3 *center, s32 halfWidth, s32 halfHeight) {
    s32 x = center->x - map->mLookAt.x;
    s32 y = (center->z + center->y) - (map->mLookAt.z + map->mLookAt.y);
    if (x < 0) {
        x = -x;
    }
    if (x - (halfWidth << 9) < 0x10000) {
        if (y < 0) {
            y = -y;
        }
        if (y - (halfHeight << 9) < 0xc000) {
            return TRUE;
        }
    }
    return FALSE;
}

struct ProjectedPoint {
    s32 x;
    s32 y;
    ProjectedPoint() {}
};

static inline ProjectedPoint ProjectToMapView(Vec3 *position) {
    ProjectedPoint point;
    point.x = position->x;
    point.y = position->z - position->y;
    return point;
}

BOOL IsSpanInMapView(Map *map, Vec3 *fromPoint, Vec3 *toPoint) {
    ProjectedPoint fromFlat = ProjectToMapView(fromPoint);
    ProjectedPoint toFlat = ProjectToMapView(toPoint);
    Vec3 center;
    s32 halfWidth = (fromFlat.x - toFlat.x) >> 1;
    if (halfWidth < 0) {
        halfWidth = -halfWidth;
    }
    s32 halfHeight = (fromFlat.y - toFlat.y) >> 1;
    if (halfHeight < 0) {
        halfHeight = -halfHeight;
    }
    center.x = (fromFlat.x + toFlat.x) >> 1;
    center.y = (fromFlat.y + toFlat.y) >> 1;
    center.z = 0;
    return IsBoxInMapView(map, &center, halfWidth >> 9, halfHeight >> 9);
}

Vec3 ComputeMapRecordOrCenter(Map *map) {
    MapCollHeader *header = map->mCollHeader;
    s32 recordCount = header != NULL ? header->mRecordCount : 0;
    if (recordCount > 1) {
        return GetMapRecordPosition(map, map->GetMapRecord(1));
    }
    Vec3 center;
    center.x = map->mSize.x;
    center.y = map->mSize.y;
    center.z = map->mSize.z;
    ScaleVec(&center, 0x800);
    AddCopyToVec(&center, map->mOrigin);
    center.y = 0;
    return center;
}

MapTerrainParams *FindMapTerrainParams(Map *map, u32 terrain) {
    if (terrain != 0) {
        s32 i = 0;
        for (; i < 32; i++) {
            if ((terrain & 1) != 0) {
                return &map->mTerrainParams[i];
            }
            terrain >>= 1;
        }
    }
    return NULL;
}

s32 GetMapTerrainCaptureMapId(Map *map, s32 terrain) {
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != NULL) {
        return params->mCaptureMapId;
    }
    return 2;
}

TerrainStepEffects GetMapTerrainStepEffects(Map *map, s32 terrain) {
    TerrainStepEffects terrainStepEffects;
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != NULL) {
        terrainStepEffects.mFirstEffectId = params->mFirstStepEffectId;
        terrainStepEffects.mSecondEffectId = params->mSecondStepEffectId;
    } else {
        terrainStepEffects.mSecondEffectId = 0;
        terrainStepEffects.mFirstEffectId = 0;
    }
    return terrainStepEffects;
}

u16 GetMapTerrainStepFgm(Map *map, u32 terrain) {
    MapTerrainParams *params = FindMapTerrainParams(map, terrain);
    if (params != NULL) {
        return params->mStepFgmId;
    }
    return 0;
}

s32 GetMapSurfaceEffectId(Map *map, BOOL isRiding) {
    MapTerrainParams *params = FindMapTerrainParams(map, 0x100);
    if (isRiding == 0) {
        if (params != NULL) {
            return params->mSurfaceEffectIds.mWords[0];
        }
        return 0;
    }
    if (params != NULL) {
        return params->mSurfaceEffectIds.mWords[isRiding + 1];
    }
    return 0;
}

MapCellOverride *AllocMapCellOverrides(Map *map, s32 count) {
    if (count > 0) {
        MapCellOverride *head = map->mFreeCellOverrides;
        MapCellOverride *last = head;
        count--;
        while (count != 0 && last != NULL) {
            last = last->mNext;
            count--;
        }
        map->mFreeCellOverrides = last->mNext;
        if (map->mFreeCellOverrides != NULL) {
            map->mFreeCellOverrides->mPrev = NULL;
        }
        last->mNext = NULL;
        return head;
    }
    return NULL;
}

void FreeMapCellOverrides(Map *map, MapCellOverride *overrides) {
    if (overrides == NULL) {
        return;
    }
    MapCellOverride *tail = overrides;
    while (tail->mNext != NULL) {
        tail = tail->mNext;
    }
    if (map->mFreeCellOverrides != NULL) {
        tail->mNext = map->mFreeCellOverrides;
        map->mFreeCellOverrides->mPrev = tail;
    }
    map->mFreeCellOverrides = overrides;
    overrides->mPrev = NULL;
}

void SetMapDarkTint(Map *map, BOOL enabled, s32 frames, s32 color) {
    if (color == 0xffff) {
        if (enabled != 0) {
            color = 0x2d08;
        } else {
            color = 0x7fff;
        }
    }
    StartColorFade(&map->mColorFades[0], color, 31, frames);
    map->mDarkTintRequested = enabled;
    if (frames == 0) {
        map->mDarkTintActive = map->mDarkTintRequested;
    }
    if (enabled == 0) {
        StartMapWeatherKiriZentaiZoom(&map->mWeather.mKiriZentai);
    }
}

void SetMapGrayTint(Map *map, BOOL enabled, s32 frames, s32 color) {
    if (color == 0xffff) {
        if (enabled != 0) {
            color = 0x5210;
        } else {
            color = 0x7fff;
        }
    }
    StartColorFade(&map->mColorFades[1], color, 31, frames);
    map->mGrayTintOn = enabled;
}

void SetMapDim(Map *map, BOOL enabled, s32 frames) {
    if (enabled != 0) {
        if (map->UsesBlackDim() != FALSE) {
            StartColorFade(&map->mColorFades[2], 0, 16, frames);
        } else {
            StartColorFade(&map->mColorFades[2], 0x7fff, 16, frames);
        }
    } else {
        StartColorFade(&map->mColorFades[2], 0x7fff, 0, frames);
    }
    map->mDimRequested = enabled;
    if (frames == 0) {
        map->mDimActive = map->mDimRequested;
    }
}

void SetMapWhiteCover(Map *map, BOOL enabled, s32 frames) {
    if (enabled != 0) {
        StartColorFade(&map->mColorFades[4], 0x7fff, 0, 0);
        StartColorFade(&map->mColorFades[4], 0x7fff, 30, frames);
    } else {
        StartColorFade(&map->mColorFades[4], 0x7fff, 30, 0);
        StartColorFade(&map->mColorFades[4], 0x7fff, 0, frames);
    }
}

void SetMapBlackCover(Map *map, BOOL enabled, s32 frames) {
    if (enabled != 0) {
        StartColorFade(&map->mColorFades[4], 0, 0, 0);
        StartColorFade(&map->mColorFades[4], 0, 30, frames);
    } else {
        StartColorFade(&map->mColorFades[4], 0, 30, 0);
        StartColorFade(&map->mColorFades[4], 0, 0, frames);
    }
}

void StartMapAnimByIndex(Map *map, s32 index) {
    if (map->mMapBg != NULL) {
        StartMapBgAnimByIndex(map->mMapBg, index);
    }
}

void StopMapAnimByIndex(Map *map, s32 index) {
    MapBg *mapBg = map->mMapBg;
    if (mapBg != NULL) {
        BgAnimCommand *command = map->mAnimScripts != NULL ? map->mAnimScripts[index] : 0;
        if (command != NULL) {
            StopMapBgAnim(mapBg, command);
        }
    }
}

void CountMapSpeciesNoCapture(Map *map, Character *character) {
    if (map->mSpeciesNoCaptureCounts != NULL) {
        if (character->GetCharacterKind() == 3) {
            if (map->mSpawnMgr != NULL) {
                SetSpawnCaptured(map->mSpawnMgr, character, FindSpawnId(map->mSpawnMgr, character));
            }
            s32 speciesNo = character->GetNoInKind();
            s32 captureCount = map->mSpeciesNoCaptureCounts != NULL ? map->mSpeciesNoCaptureCounts[speciesNo] >> 1 : 0;
            s32 newCount = captureCount + 1;
            if (newCount > 100) {
                newCount = 100;
            }
            ((Map *) map)->mSpeciesNoCaptureCounts[speciesNo] = newCount * 2 + 1;
        }
    }
}

s32 NopMapScriptQuery(Map *map, s32 unused) {
    return 0;
}

void StartMapFgmSequence(Map *map, s32 sequenceId) {
    if (map->mSequenceFgm.IsPlaying() != FALSE) {
        map->mSequenceFgm.Stop(0);
    }
    s32 i = 0;
    while (gMapFgmSequences[i].mId != 0) {
        if (sequenceId == gMapFgmSequences[i].mId) {
            map->mFgmSequenceActive = 1;
            map->mFgmSequence = gMapFgmSequences[i].mSteps;
            break;
        }
        i++;
    }
}

void StartMapSecondFgmSequence(Map *map, s32 sequenceId) {
    if (map->mSequenceFgm.IsPlaying() != FALSE) {
        map->mSequenceFgm.Stop(0);
    }
    s32 i = 0;
    while (gMapFgmSequences[i].mId != 0) {
        if (sequenceId == gMapFgmSequences[i].mId) {
            map->mFgmSequenceActive = 1;
            map->mFgmSequence = gMapFgmSequences[i].mSecondSteps;
            break;
        }
        i++;
    }
}

s32 FindMapYakumonoMessage(Map *map, Character *character) {
    if (character->GetCharacterKind() != 5) {
        return 0;
    }
    if (map->mYakumonoMessageCount == 0) {
        return 0;
    }
    YakumonoMessage *message = map->mYakumonoMessages;
    s32 i = 0;
    while (i < map->mYakumonoMessageCount) {
        if (message->mYakumonoId != 0 || message->mSpawnCharacterId != 0) {
            if (message->mYakumonoId == 0 || message->mYakumonoId == character->GetCharacterId()) {
                if (message->mSpawnCharacterId == 0 || message->mSpawnCharacterId == character->mSpawnCharacterId) {
                    return message->mMessageId;
                }
            }
        }
        i++;
        message++;
    }
    return 0;
}

void LoadMapSoundGroup(Map *map) {
    MapParams *params = map->mParams;
    if (params != NULL) {
        gModeMgr->LoadKind2SoundGroup(params->mSoundGroup);
    }
}

s32 GetPartyExcessCount(s32 playerIndex) {
    GameData *gameData = gGameData;
    u16 limit = gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]].mPokemonMax;
    return CountPokemonTowardLimit(&gameData->mParties[playerIndex]) - limit;
}

// Sets up a capture map: the line, the Pokemon to capture, the lineup and the screen state.
MapSnatch::MapSnatch(MapCreateParams *params)
    : Map(params, 0, 0x2e, 14, params->mUsesSmallEffectStore != 0 ? 0xfc00 : 0x1c800), mState(MAP_SNATCH_STATE_IDLE),
      mLineStopFrames(0), mRefusedTimer(0), mIsReleaseMap(params->mIsReleaseMap), mIcon13Shown(0), mSlowMotion(0),
      mCaptureLineEnabled(0), mCaptureStopped(0), mTimeCountsUp(params->mTimeCountsUp), mTimerEnabled(0),
      mIsPlayingState(1), mTimePenaltyEnabled(params->mTimePenaltyEnabled), mScoringEnabled(params->mScoringEnabled),
      mLineupToggleRequested(0), mMenuBackPressed(0), mStopRequested(0), mIcon18Forbidden(params->mIcon18Allowed == 0),
      mIcon19Forbidden(params->mIcon19Allowed == 0), mExperienceDisabled(params->mExperienceEnabled == 0),
      mEndCheckDisabled(params->mEndCheckDisabled), mCountsLoopStat(params->mCountsLoopStat),
      mAddsTargetsToLineup(params->mAddsTargetsToLineup), mIcon19Unlocked(0), mIcon18Unlocked(0), mIcon12Unlocked(0),
      mIsLineDrawing(0), mIcon18Off(0), mIcon19Off(0), mIcon12Off(0), mTimeLimit(params->mTime), mClock(params->mTime),
      mHighlightType(0), mHighlightTimer(0), mWaitTimer(0), mMosaicRamping(0), mMosaicLevel(0), mUnk_1b2c(0),
      mUnk_1b2d(0), mSpawningLineup(0), mShowingLineup(0), mFlashState(WHITE_FLASH_STATE_NONE), mCaptureCount(0),
      mTimeBonusMgr(0), mLineupList(0), mPartnerAssistPending(0), mHealAssistPending(0), mHpToLineTypeAssistPending(0),
      mHoldOthersAssistPending(0), mShakeEventRequested(0), mTelopEndRequested(0), mGainedExperience(0),
      mClearMessageId(params->mClearMessageId), mCameraOffsetZ(0), mDamageEffectLevel(0), mDamageEffectTimer(0),
      mDamageMosaicTimer(0), mMosaicSize(0), mDamageMosaicSize(0) {
    s32 targetIndex;
    s32 spawnIndex;
    s32 lineupIndex;
    MapTarget *target = mTargets;
    do {
        target->mCharacter.mCharacter = 0;
        target++;
    } while (target != &mTargets[8]);
    MapPendingScore *pendingScore = mPendingScores;
    do {
        pendingScore->mCharacter.mCharacter = 0;
        pendingScore++;
    } while (pendingScore != &mPendingScores[8]);
    mFlyingPokemon.mCharacter = 0;
    mPickedIndex = -1;
    mAssistType = LINE_TYPE_NORMAL;
    mRecordCount = 0;
    mMessageId = 0;
    mSavedVisiblePlanes = gModeMgr->GetMainVisiblePlanes();
    if (mScoringEnabled != 0) {
        mTimeBonusMgr = new TimeBonusMgr;
    }
    InitSizeAndOrigin();
    mHomeLookAt.x = mLookAt.x;
    mHomeLookAt.y = mLookAt.y;
    mHomeLookAt.z = mLookAt.z;
    mPlayerIndex = params->mPlayerIndex;
    if (params->mStartsDarkTinted != 0) {
        SetMapDarkTint(this, TRUE, 0, 0xffff);
    }
    if (params->mStartsGrayTinted != 0) {
        SetMapGrayTint(this, TRUE, 0, 0xffff);
    }
    // A release map has no capture line and no Pokemon to capture.
    if (params->mIsReleaseMap == 0) {
        s32 lineLengthLimit =
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[params->mPlayerIndex]].mLineLengthLimit;
        mCaptureLine = CreateMapCaptureLine(this);
        mCaptureLine->mLengthLimit = lineLengthLimit;
        mCaptureLine->mNeedsAllAtOnce = params->mNeedsAllAtOnce;
        for (targetIndex = 0; targetIndex < 8; targetIndex++) {
            SetCharacterHandle(&mTargets[targetIndex].mCharacter, 0);
            mTargets[targetIndex].mScore = 0;
            mTargets[targetIndex].mTimeBonus = 0;
            mTargets[targetIndex].mStaysCounted = 0;
            mTargets[targetIndex].mCaptureRecorded = 0;
            mTargets[targetIndex].mFinished = 0;
        }
        if (params->mSpawnCount != 0) {
            Vec3 spawnOrigin = mOrigin;
            spawnOrigin.x += 0x11000;
            spawnOrigin.z += 0xc800;
            for (spawnIndex = 0; spawnIndex < params->mSpawnCount; spawnIndex++) {
                PokemonSpawnParams spawnParams;
                Character *character;
                spawnParams.mSpecies = params->mSpawns[spawnIndex].mSpecies;
                spawnParams.mKind = POKEMON_KIND_CAPTURE;
                spawnParams.mPokemonFlags = params->mSpawns[spawnIndex].mPokemonFlags;
                spawnParams.mPosition.x = spawnOrigin.x + params->mSpawns[spawnIndex].mPosX;
                spawnParams.mPosition.y = spawnOrigin.y + params->mSpawns[spawnIndex].mPosY;
                spawnParams.mPosition.z = spawnOrigin.z + params->mSpawns[spawnIndex].mPosZ;
                spawnParams.mHeading = params->mSpawns[spawnIndex].mHeading;
                spawnParams.mSpawnMapId = 0;
                spawnParams.mSpawnId = -1;
                spawnParams.mPartyIndex = mPlayerIndex;
                spawnParams.mSourcePokemon = NULL;
                spawnParams.mUnk_2a = 0;
                character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawnParams, this);
                UpdateCharacterTintAndEffects(character);
                SetCharacterHandle(&mTargets[spawnIndex].mCharacter, character);
                mTargets[spawnIndex].mScore = params->mSpawns[spawnIndex].mScore;
                mTargets[spawnIndex].mTimeBonus = params->mSpawns[spawnIndex].mTimeBonus;
                mTargets[spawnIndex].mStaysCounted = params->mSpawns[spawnIndex].mStaysCounted;
                mTargets[spawnIndex].mCaptureRecorded = 0;
                mTargets[spawnIndex].mFinished = 0;
            }
        }
        FindOrLoadEffectFile(mEffectMgr.mFileCache.mCache, "ef/dekai_kira_l.dat");
    }
    {
        Vec3 lineupPosition;
        lineupPosition.z = 0;
        lineupPosition.y = 0;
        lineupPosition.x = 0;
        mLineupCount = params->mSecondSpawnCount;
        for (lineupIndex = 0; lineupIndex < mLineupCount; lineupIndex++) {
            mLineup[lineupIndex].mPokemon =
                CreateLineupPokemon(this, params->mSecondSpawns[lineupIndex].mSpecies, &lineupPosition, 0);
            mLineup[lineupIndex].mPosition.x = lineupPosition.x;
            mLineup[lineupIndex].mPosition.y = lineupPosition.y;
            mLineup[lineupIndex].mPosition.z = lineupPosition.z;
            mLineup[lineupIndex].mMemberIndex = params->mSecondSpawns[lineupIndex].mMemberIndex;
            mLineup[lineupIndex].mIsPartner = params->mSecondSpawns[lineupIndex].mIsPartner;
            mLineup[lineupIndex].mSpecies = params->mSecondSpawns[lineupIndex].mSpecies;
        }
    }
    ArrangeLineup(this);
}

MapSnatch::~MapSnatch() {
    reg_G2_BG3CNT &= ~0x40;
    InputState *captureLineInput = &gInputMgr->mCaptureLineInput;
    captureLineInput->mKeysDisabled = captureLineInput->mDisabled = 0;
    InputState *input = &gInputMgr->mInput;
    input->mKeysDisabled = input->mDisabled = 0;
    CaptureLine *captureLine = mCaptureLine;
    if (captureLine != 0) {
        delete captureLine;
    }
    TimeBonusMgr *timeBonusMgr = mTimeBonusMgr;
    if (timeBonusMgr != 0) {
        delete timeBonusMgr;
    }
    if (mCountsLoopStat != 0) {
        Pokemon *pokemon = GetPokemonList()->mFirst;
        while (pokemon != 0) {
            AddStat(gPlayStats, 0x11000006, pokemon->mTotalLoopCount);
            pokemon = pokemon->mNext;
        }
    }
}

// Shows the queued message after its delay and drops it if message window 3 is still open then.
void UpdateCaptureMessage(MapSnatch *mapSnatch) {
    u8 delay = mapSnatch->mMessageDelayTimer;
    if (delay != 0) {
        mapSnatch->mMessageDelayTimer = delay - 1;
    } else if (mapSnatch->mMessageId > 0) {
        if (IsMessageWindowClosed(3) != FALSE) {
            gMessageTextMgr->mNumber1 = mapSnatch->mMessageNumber1;
            gMessageTextMgr->mNumber2 = mapSnatch->mMessageNumber2;
            if (mapSnatch->mMessageStyle == 3) {
                if (mapSnatch->mMessageNoWait != 0) {
                    MessageWindow *window =
                        ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                } else {
                    ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                }
            } else if (mapSnatch->mMessageStyle == 1) {
                if (mapSnatch->mMessageNoWait != 0) {
                    MessageWindow *window =
                        ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0);
                    window->SetSize(1, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                } else {
                    (ShowMessageWithArgs(3, mapSnatch->mMessageId, mapSnatch->mMessageArg, 0, 0, 0))->SetSize(1, 0);
                }
            }
        }
        mapSnatch->mMessageId = 0;
    }
}

void CloseCaptureMessage(MapSnatch *mapSnatch) {
    CloseMessageWindow(3);
    mapSnatch->mMessageId = 0;
    mapSnatch->mMessageDelayTimer = 4;
}

BOOL IsCaptureMessageBusy(MapSnatch *mapSnatch) {
    if (mapSnatch->mMessageId > 0) {
        return TRUE;
    }
    return IsMessageWindowBusy(3);
}

void RequestCaptureMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2) {
    mapSnatch->mMessageStyle = 3;
    mapSnatch->mMessageNoWait = 0;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = number1;
    mapSnatch->mMessageNumber2 = number2;
}

void RequestCaptureInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2) {
    mapSnatch->mMessageStyle = 3;
    mapSnatch->mMessageNoWait = 1;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = number1;
    mapSnatch->mMessageNumber2 = number2;
}

void RequestCaptureSizedMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg) {
    mapSnatch->mMessageStyle = 1;
    mapSnatch->mMessageNoWait = 0;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = 0;
    mapSnatch->mMessageNumber2 = 0;
}

void RequestCaptureSizedInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg) {
    mapSnatch->mMessageStyle = 1;
    mapSnatch->mMessageNoWait = 1;
    mapSnatch->mMessageId = messageId;
    mapSnatch->mMessageArg = messageArg;
    mapSnatch->mMessageNumber1 = 0;
    mapSnatch->mMessageNumber2 = 0;
}

void ClearLineupPick(MapSnatch *mapSnatch) {
    mapSnatch->mPickedIndex = -1;
    mapSnatch->mAssistType = LINE_TYPE_NORMAL;
}

CaptureLine *CreateMapCaptureLine(MapSnatch *mapSnatch) {
    return new CaptureLine;
}

PokemonList *MapSnatch::GetPokemonList() {
    if (mSpawningLineup != 0) {
        return &mLineupList;
    }
    return &mPokemonList;
}

// Builds a kind 3 Pokemon, in the given object's memory when one is passed.
Pokemon *CreateLineupPokemon(MapSnatch *mapSnatch, s32 species, Vec3 *position, Pokemon *pokemon) {
    PokemonSpawnParams params;
    params.mSpecies = species;
    params.mKind = POKEMON_KIND_ASSIST;
    params.mPokemonFlags = 0;
    params.mPosition = *position;
    params.mHeading = RADIANS_HALF_TURN;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    mapSnatch->mSpawningLineup = 1;
    if (pokemon != NULL) {
        pokemon = new (pokemon) Pokemon(&params, mapSnatch);
    } else {
        pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    }
    mapSnatch->mSpawningLineup = 0;
    return pokemon;
}

void MapSnatch::InitSizeAndOrigin() {
    mSize.x = mBgParts[0].mMapWidth << 12;
    mSize.y = 0;
    mSize.z = 0x78000;
    mOrigin = gMapMgr->FindFreeMapOrigin(&mSize);
}

void MapSnatch::UpdateFgmVolume() {
    Map::UpdateFgmVolume();
}

BOOL MapSnatch::IsOnlyAssistActiveOnMap() {
    return IsOnlyAssistActive(&mPokemonList);
}

BOOL MapSnatch::AreAllPokemonCaptured() {
    Pokemon *pokemon = GetPokemonList()->mFirst;
    while (pokemon != NULL) {
        if (pokemon->mKind != POKEMON_KIND_ASSIST) {
            if (pokemon->IsCaptured() == FALSE || (pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                return FALSE;
            }
        }
        pokemon = pokemon->mNext;
    }
    return TRUE;
}

// Places the party lineup in a row by line type and species, with the partner near the middle.
void ArrangeLineup(MapSnatch *mapSnatch) {
    RandomState randomState;
    LineupPlacement slots[32];
    LineupGroup groups[19];
    s32 i;
    s32 scale;
    s32 placeGroupIndex;
    s32 placeIndex;
    s32 j;
    s32 insertIndex;
    s32 shiftIndex;
    s32 partnerIndex;
    s32 slotCount;
    s32 halfOrShiftX;
    s32 totalWidth;
    s32 widthSum;
    s32 groupCount;
    s32 groupSize;
    s32 prevOrMaxExtent;
    s32 placeEnd;
    s32 sizeGroupIndex;
    s32 padIndex;
    // A fixed seed, so the same party always lines up the same way.
    randomState.mSeed = 1;
    randomState.mValue = 1;
    if (mapSnatch->mLineupCount == 0) {
        return;
    }
    slotCount = 0;
    partnerIndex = -1;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mPokemon == 0) {
            continue;
        }
        if (mapSnatch->mLineup[i].mIsPartner != 0) {
            partnerIndex = i;
            continue;
        }
        // Insert by line type, then species.
        for (j = 0; j < slotCount; j++) {
            Pokemon *pokemon = slots[j].mPokemon;
            if (pokemon->GetLineType() > mapSnatch->mLineup[i].mPokemon->GetLineType()) {
                break;
            }
            if (pokemon->GetLineType() == mapSnatch->mLineup[i].mPokemon->GetLineType()) {
                if (pokemon->GetSpeciesId() > mapSnatch->mLineup[i].mPokemon->GetSpeciesId()) {
                    break;
                }
            }
        }
        for (insertIndex = slotCount; insertIndex > j; insertIndex--) {
            slots[insertIndex].mPokemon = slots[insertIndex - 1].mPokemon;
            slots[insertIndex].mExtent = slots[insertIndex - 1].mExtent;
            slots[insertIndex].mLineupIndex = slots[insertIndex - 1].mLineupIndex;
            slots[insertIndex].mX = slots[insertIndex - 1].mX;
            slots[insertIndex].mZ = slots[insertIndex - 1].mZ;
        }
        slots[j].mPokemon = mapSnatch->mLineup[i].mPokemon;
        slots[j].mLineupIndex = i;
        slots[j].mExtent = slots[j].mPokemon->mTouchExtent + 4;
        slotCount++;
    }
    groupCount = 0;
    if (slotCount > 0) {
        groups[0].mFirstIndex = 0;
        groups[0].mLineType = slots[0].mPokemon->GetLineType();
        for (j = 1; j < slotCount; j++) {
            Pokemon *pokemon = slots[j].mPokemon;
            if (groups[groupCount].mLineType != pokemon->GetLineType()) {
                groups[groupCount].mLastIndex = j - 1;
                groupCount++;
                groups[groupCount].mFirstIndex = j;
                groups[groupCount].mLineType = pokemon->GetLineType();
            }
        }
        groups[groupCount].mLastIndex = slotCount - 1;
        groupCount++;
    }
    // Neighbours in a group zigzag up and down, spaced by their sizes.
    for (sizeGroupIndex = 0; sizeGroupIndex < groupCount; sizeGroupIndex++) {
        s32 span = groups[sizeGroupIndex].mLastIndex;
        span -= groups[sizeGroupIndex].mFirstIndex;
        groupSize = span + 1;
        if (groupSize == 1) {
            LineupPlacement *slot = &slots[groups[sizeGroupIndex].mFirstIndex];
            slot->mX = slot->mExtent;
            slot->mZ = RandomSigned(&randomState, 18);
        } else {
            for (s32 indexInGroup = 0; indexInGroup < groupSize; indexInGroup++) {
                if (indexInGroup & 1) {
                    slots[indexInGroup + groups[sizeGroupIndex].mFirstIndex].mZ = 18;
                } else {
                    slots[indexInGroup + groups[sizeGroupIndex].mFirstIndex].mZ = -18;
                }
            }
            slots[groups[sizeGroupIndex].mFirstIndex].mX =
                ((LineupPlacement *) slots)[groups[sizeGroupIndex].mFirstIndex].mExtent;
            for (s32 indexInGroup = 1; indexInGroup < groupSize; indexInGroup++) {
                LineupPlacement *previous;
                LineupPlacement *slot;
                slot = &slots[indexInGroup + groups[sizeGroupIndex].mFirstIndex];
                previous = &slots[indexInGroup + groups[sizeGroupIndex].mFirstIndex - 1];
                s32 extent = slot->mExtent;
                prevOrMaxExtent = previous->mExtent;
                s32 extentSum = prevOrMaxExtent + extent;
                s32 spacing;
                if (prevOrMaxExtent < extent) {
                    prevOrMaxExtent = extent;
                }
                // The zigzag already separates them in depth, so less sideways room is needed.
                if (extentSum > 36) {
                    spacing = FX_Sqrt((extentSum * extentSum << 12) - 0x510000) >> 12;
                    if (spacing < prevOrMaxExtent) {
                        spacing = prevOrMaxExtent;
                    }
                } else {
                    spacing = prevOrMaxExtent;
                }
                slot->mX = spacing + previous->mX;
            }
        }
        groups[sizeGroupIndex].mWidth =
            (slots[groups[sizeGroupIndex].mLastIndex].mX + slots[groups[sizeGroupIndex].mLastIndex].mExtent) -
            (slots[groups[sizeGroupIndex].mFirstIndex].mX - slots[groups[sizeGroupIndex].mFirstIndex].mExtent);
    }
    totalWidth = 0;
    for (j = 0; j < groupCount; j++) {
        totalWidth += groups[j].mWidth;
    }
    // The partner gets a group of its own where the running width passes half.
    if (partnerIndex != -1) {
        Pokemon *pokemon = mapSnatch->mLineup[partnerIndex].mPokemon;
        slots[slotCount].mPokemon = pokemon;
        slots[slotCount].mLineupIndex = partnerIndex;
        slots[slotCount].mExtent = pokemon->mTouchExtent + 4;
        slots[slotCount].mX = slots[slotCount].mExtent;
        slots[slotCount].mZ = 0;
        halfOrShiftX = totalWidth >> 1;
        widthSum = 0;
        for (insertIndex = 0; insertIndex < groupCount; insertIndex++) {
            widthSum += groups[insertIndex].mWidth;
            if (widthSum > halfOrShiftX) {
                break;
            }
        }
        for (shiftIndex = groupCount; shiftIndex > insertIndex; shiftIndex--) {
            groups[shiftIndex].mLineType = groups[shiftIndex - 1].mLineType;
            groups[shiftIndex].mWidth = groups[shiftIndex - 1].mWidth;
            groups[shiftIndex].mFirstIndex = groups[shiftIndex - 1].mFirstIndex;
            groups[shiftIndex].mLastIndex = groups[shiftIndex - 1].mLastIndex;
        }
        groups[insertIndex].mLineType = LINE_TYPE_NORMAL;
        groups[insertIndex].mWidth = slots[slotCount].mExtent << 1;
        groups[insertIndex].mFirstIndex = slotCount;
        groups[insertIndex].mLastIndex = slotCount;
        groupCount++;
    }
    totalWidth = 0;
    for (j = 0; j < groupCount; j++) {
        padIndex = groups[j].mFirstIndex;
        s32 padEnd = groups[j].mLastIndex;
        for (; padIndex <= padEnd; padIndex++) {
            slots[padIndex].mX += 2;
        }
        groups[j].mWidth += 4;
        totalWidth += groups[j].mWidth;
    }
    // Squeeze a long row to fit, centre a medium one and spread a short one out.
    if (totalWidth > 224) {
        scale = 0xe0000 / totalWidth;
        halfOrShiftX = 0x2000;
    } else if (totalWidth >= 128) {
        halfOrShiftX = ((256 - totalWidth) >> 1) << 9;
        scale = 0x1000;
    } else {
        scale = 0x80000 / totalWidth;
        halfOrShiftX = 0x8000;
    }
    Vec3 groupStart = mapSnatch->mOrigin;
    groupStart.x += 0x1000;
    groupStart.z += 0x60800;
    groupStart.x += halfOrShiftX;
    groupStart.z += 0xb400;
    for (placeGroupIndex = 0; placeGroupIndex < groupCount; placeGroupIndex++) {
        placeIndex = groups[placeGroupIndex].mFirstIndex;
        placeEnd = groups[placeGroupIndex].mLastIndex;
        for (; placeIndex <= placeEnd; placeIndex++) {
            Vec3 memberPos = groupStart;
            s32 offsetX = slots[placeIndex].mX << 9;
            memberPos.x += MUL_FIXED12_ROUNDED(offsetX, scale);
            memberPos.z -= slots[placeIndex].mZ << 9;
            s32 lineupIndex = slots[placeIndex].mLineupIndex;
            mapSnatch->mLineup[lineupIndex].mPokemon->SetPosition(&memberPos);
            Vec3 *entryPos = &mapSnatch->mLineup[lineupIndex].mPosition;
            *entryPos = memberPos;
        }
        s32 groupWidth = groups[placeGroupIndex].mWidth << 9;
        groupStart.x += MUL_FIXED12_ROUNDED(groupWidth, scale);
    }
}

s32 MapSnatch::CountLineupPokemon() {
    s32 count = 0;
    s32 i;
    s32 lineupCount = mLineupCount;
    for (i = 0; i < lineupCount; i++) {
        if (mLineup[i].mPokemon != NULL || mLineup[i].mIsPartner != 0) {
            count++;
        }
    }
    return count;
}

s32 MapSnatch::CountTargets() {
    s32 count = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            if (mTargets[i].mFinished == 0) {
                count++;
            }
        }
    }
    return count;
}

s32 MapSnatch::CountPendingScores() {
    s32 count = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (IsCharacterHandleValid(&mPendingScores[i])) {
            count++;
        }
    }
    return count;
}

BOOL MapSnatch::IsCaptureActive() {
    if (mTimerEnabled != 0) {
        if (mIsPlayingState != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MapSnatch::IsTimerRunning() {
    if (mTimerEnabled != 0) {
        if (mIsPlayingState != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MapSnatch::IsCapturePlaying() {
    return mState == MAP_SNATCH_STATE_PLAY;
}

void UpdateCaptureClock(MapSnatch *mapSnatch) {
    if (mapSnatch->IsTimerRunning() != FALSE) {
        if (mapSnatch->mTimeCountsUp != 0) {
            if (mapSnatch->mClock < 0x014996ff) {
                mapSnatch->mClock = mapSnatch->mClock + 1;
            }
        } else {
            if (mapSnatch->mClock != 0) {
                mapSnatch->mClock = mapSnatch->mClock - 1;
            }
        }
    }
}

// Finishes captured ones that left play; stops after the first one it sends to the lineup.
void MoveDoneTargetToLineup(MapSnatch *mapSnatch) {
    s32 i;
    MapCreateParams params;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mapSnatch->mTargets[i])) {
            if (mapSnatch->mTargets[i].mFinished == 0) {
                Pokemon *pokemon = mapSnatch->mTargets[i].mCharacter.GetPokemon();
                if (pokemon->IsCaptured() != FALSE) {
                    if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0) {
                        if (mapSnatch->mTargets[i].mStaysCounted == 0) {
                            if (mapSnatch->mTargets[i].mCaptureRecorded != 0) {
                                mapSnatch->mTargets[i].mFinished = 1;
                                if (mapSnatch->mAddsTargetsToLineup != 0) {
                                    if (pokemon->GetLineType() != LINE_TYPE_NORMAL) {
                                        params.mSpawnCount = 0;
                                        params.mStartsDarkTinted = 0;
                                        params.mStartsGrayTinted = 0;
                                        params.mAddsTargetsToLineup = 0;
                                        params.mSecondSpawnCount = 1;
                                        params.mSecondSpawns[0].mSpecies = pokemon->GetSpeciesId();
                                        mapSnatch->AddCaptureSpawns(&params);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void RecreatePartnerLineupPokemon(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mIsPartner != 0) {
            MapLineupEntry *entry = &mapSnatch->mLineup[i];
            if (mapSnatch->mLineup[i].mPokemon != NULL) {
                mapSnatch->mLineup[i].mPokemon->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
            }
            entry->mPokemon =
                CreateLineupPokemon(mapSnatch, mapSnatch->mLineup[i].mSpecies, &mapSnatch->mLineup[i].mPosition, 0);
            return;
        }
    }
}

void StartPartnerAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = POKEMON_KIND_ASSIST;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetAssistCenterEffectState(gMenuMgr->mHpGauge.mPartnerGauge);
    SetMenuHpGaugePartnerValue(gMenuMgr, 0);
    SetMenuHpGaugePartnerFraction(gMenuMgr, 0);
    mapSnatch->SetMapIcon19Locked(TRUE);
    mapSnatch->SetMapIcon18Locked(TRUE);
    StartAssistTint(mapSnatch, FALSE);
}

void StartHealAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = POKEMON_KIND_ASSIST;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetHealState();
    ShowMenuHpGauge(gMenuMgr);
    mapSnatch->SetMapIcon19Locked(TRUE);
    mapSnatch->SetMapIcon18Locked(TRUE);
    StartAssistTint(mapSnatch, TRUE);
}

void StartHpToLineTypeAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = POKEMON_KIND_ASSIST;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetHpToLineTypeState();
    mapSnatch->mOldHp = gMenuMgr->mHp;
    mapSnatch->mHpCost = mapSnatch->mAssistPokemon->GetLineTypeHpCost();
    ShowMenuHpGauge(gMenuMgr);
    mapSnatch->SetMapIcon19Locked(TRUE);
    mapSnatch->SetMapIcon18Locked(TRUE);
    StartAssistTint(mapSnatch, TRUE);
}

void RefreshPartnerHighlight(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL) {
            if (mapSnatch->mLineup[i].mIsPartner != 0) {
                if (gMenuMgr->mHpGauge.mPartnerGauge > 0) {
                    pokemon->SetAttackAnimHoldState();
                } else {
                    pokemon->LeaveAttackAnimHoldState();
                }
            } else {
                pokemon->LeaveAttackAnimHoldState();
            }
        }
    }
    mapSnatch->mHighlightTimer = 0;
}

void StartHoldOthersAssist(MapSnatch *mapSnatch) {
    PokemonSpawnParams params;
    Vec3 position = mapSnatch->mOrigin;
    Pokemon *pokemon;
    position.x -= 0x2000;
    position.z += 0xc000;
    params.mSpecies = mapSnatch->mLineup[mapSnatch->mPickedIndex].mSpecies;
    params.mKind = POKEMON_KIND_ASSIST;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = mapSnatch->mPlayerIndex;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, mapSnatch);
    mapSnatch->mAssistPokemon = pokemon;
    mapSnatch->mAssistPokemon->SetHoldOthersState();
    mapSnatch->SetMapIcon19Locked(TRUE);
    mapSnatch->SetMapIcon18Locked(TRUE);
    StartAssistTint(mapSnatch, FALSE);
}

void StartShakeEvent(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    mapSnatch->RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    StartShakePattern(&mapSnatch->mScreenShake, 7);
}

void DismissUnlinedPokemon(MapSnatch *mapSnatch) {
    s32 i;
    Pokemon *pokemon;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mapSnatch->mTargets[i])) {
            pokemon = mapSnatch->mTargets[i].mCharacter.GetPokemon();
            if (pokemon != NULL) {
                if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                    if (pokemon->mCaptureStarted == 0) {
                        if (pokemon->IsCaptured() == FALSE) {
                            pokemon->StartForcedLeaveWithEffect();
                        }
                    }
                }
            }
        }
    }
}

void FinishShakeEvent(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    InputMgr *inputMgr = gInputMgr;
    InputState *input;
    inputMgr->mCaptureLineInput.mDisabled = 0;
    input = &inputMgr->mCaptureLineInput;
    input->mKeysDisabled = input->mDisabled;
    ResetScreenShake(&mapSnatch->mScreenShake);
    mapSnatch->mShakeEventRequested = 0;
}

void StartTelopEnd(MapSnatch *mapSnatch) {
    mapSnatch->mStep = 0;
    mapSnatch->RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    SetCaptureLineStopping(mapSnatch, FALSE);
    StartMapExtraTint(mapSnatch, 0, 30);
    gModeMgr->StartScreenTelop(mapSnatch->mTelopId, 0);
}

void FinishTelopEnd(MapSnatch *mapSnatch) {
    gModeMgr->StartScreenTelop(0, 0);
    mapSnatch->mTelopEndRequested = 0;
}

// Every five seconds, lights up the lineup Pokemon of the next line type that is ready.
void UpdateLineupHighlight(MapSnatch *mapSnatch) {
    s32 typeMarks[18];
    s32 found;
    s32 i;
    s32 j;
    s32 type;
    s32 tried;
    s32 lastType;
    Pokemon *pokemon;
    if (mapSnatch->mPickedIndex != -1) {
        return;
    }
    if (mapSnatch->mHighlightTimer > 0) {
        mapSnatch->mHighlightTimer--;
        return;
    }
    found = 0;
    for (j = 0; j < 18; j++) {
        typeMarks[j] = 0;
    }
    // Only the first lineup Pokemon of each line type decides whether that type takes part.
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mIsPartner == 0) {
            if (mapSnatch->mLineup[i].mPokemon != NULL) {
                u32 k = mapSnatch->mLineup[i].mPokemon->GetLineType();
                if (typeMarks[k] == 0) {
                    if (mapSnatch->mLineup[i].mPokemon->IsBestPercentOver100() != FALSE) {
                        found = 1;
                        typeMarks[k] = found;
                    } else {
                        typeMarks[k] = 2;
                    }
                }
            }
        }
    }
    lastType = mapSnatch->mHighlightType;
    type = lastType;
    if (found != 0) {
        for (tried = 0; tried < 18; tried++) {
            type++;
            if (type == 18) {
                type = 0;
            }
            if (typeMarks[type] == 1) {
                break;
            }
        }
        if (type == lastType) {
            if (typeMarks[type] != 1) {
                found = 0;
            }
        }
    }
    if (found != 0) {
        mapSnatch->mHighlightType = type;
        mapSnatch->mHighlightTimer = 300;
        for (i = 0; i < mapSnatch->mLineupCount; i++) {
            if (mapSnatch->mLineup[i].mIsPartner == 0) {
                pokemon = mapSnatch->mLineup[i].mPokemon;
                if (pokemon != NULL) {
                    if (mapSnatch->mHighlightType == pokemon->GetLineType()) {
                        pokemon->SetAttackAnimHoldState();
                    } else {
                        pokemon->LeaveAttackAnimHoldState();
                    }
                }
            }
        }
    } else {
        ClearLineupHighlight(mapSnatch);
    }
}

void ClearLineupHighlight(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL && mapSnatch->mLineup[i].mIsPartner == 0) {
            if (pokemon != NULL) {
                pokemon->LeaveAttackAnimHoldState();
            }
        }
    }
}

// Decides which of three capture menu icons are usable, and shows or hides them on a change.
void UpdateCaptureMenuButtons(MapSnatch *mapSnatch) {
    s32 isIcon18Off;
    s32 isIcon19Off;
    s32 isIcon12Off;
    s32 hasUncaptured;
    Pokemon *pokemon;
    s32 isDrawing = mapSnatch->mIsLineDrawing;
    isIcon12Off = mapSnatch->mIcon12Off;
    if (isDrawing != 0) {
        isIcon18Off = 1;
        isIcon19Off = isIcon18Off;
    } else {
        if (mapSnatch->mPokemonList.mDiscLatch != 0) {
            isIcon18Off = 0;
        } else {
            isIcon18Off = 1;
        }
        isIcon19Off = 0;
        isIcon12Off = isIcon19Off;
    }
    // Two of the icons need an uncaptured Pokemon in play.
    hasUncaptured = 0;
    for (pokemon = mapSnatch->mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
            if (pokemon->mCaptureStarted != 0 && pokemon->IsCaptureRollWon() != FALSE) {
                continue;
            }
            if (pokemon->IsCaptured() != FALSE) {
                continue;
            }
            if (pokemon->mCaptureFinished != 0) {
                continue;
            }
            if (IsOutOfPlayDeoxysCaptured(pokemon) == FALSE) {
                hasUncaptured = 1;
                break;
            }
        }
    }
    if (hasUncaptured == 0) {
        isIcon18Off = 1;
        isIcon19Off = isIcon18Off;
    }
    if (mapSnatch->mIcon18Forbidden != 0) {
        isIcon18Off = 1;
    }
    if (mapSnatch->mIcon19Forbidden != 0) {
        isIcon19Off = 1;
    }
    if (mapSnatch->mIcon18Unlocked == 0) {
        isIcon18Off = 1;
    }
    if (mapSnatch->mIcon19Unlocked == 0) {
        isIcon19Off = 1;
    }
    if (mapSnatch->mIcon12Unlocked == 0) {
        isIcon12Off = 1;
    }
    // The end or a level-up switches all three off; an open message only one of them.
    if (mapSnatch->mCaptureStopped != 0) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (mapSnatch->mStopRequested != 0) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (IsCaptureInLevelUp(mapSnatch) != FALSE) {
        isIcon12Off = 1;
        isIcon19Off = isIcon12Off;
        isIcon18Off = isIcon12Off;
    }
    if (IsMessageWindowClosed(6) == FALSE) {
        isIcon19Off = 1;
    }
    if (mapSnatch->CountLineupPokemon() > 0 || isIcon18Off == 0) {
        if (gMenuMgr->mMenu != NULL) {
            gMenuMgr->mMenu->SetMenuIconKindParked(MENU_ICON_KIND_PEN, FALSE);
        }
    } else {
        if (gMenuMgr->mMenu != NULL) {
            gMenuMgr->mMenu->SetMenuIconKindParked(MENU_ICON_KIND_PEN, TRUE);
        }
    }
    if (mapSnatch->mIcon18Off != isIcon18Off) {
        if (isIcon18Off != 0) {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_ESCAPE);
            }
        } else {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->SlideInMenuIcon(MENU_ICON_KIND_ESCAPE);
            }
        }
        mapSnatch->mIcon18Off = isIcon18Off;
    }
    if (mapSnatch->mIcon19Off != isIcon19Off) {
        if (isIcon19Off != 0) {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_PEN);
            }
        } else {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->SlideInMenuIcon(MENU_ICON_KIND_PEN);
            }
        }
        mapSnatch->mIcon19Off = isIcon19Off;
    }
    if (mapSnatch->mIcon12Off != isIcon12Off) {
        if (isIcon12Off != 0) {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->CloseMenuIconSet(12);
            }
        } else {
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->OpenMenuIconSet(12);
            }
        }
        mapSnatch->mIcon12Off = isIcon12Off;
    }
}

void MapSnatch::StartLineDrawing() {
    mIsLineDrawing = 1;
    UpdateCaptureMenuButtons(this);
}

void MapSnatch::StopLineDrawing() {
    mIsLineDrawing = 0;
    UpdateCaptureMenuButtons(this);
}

void StartMosaicDecrease(MapSnatch *mapSnatch) {
    mapSnatch->mMosaicRamping = 1;
    mapSnatch->mTargetMosaicLevel = 0;
}

void StartMosaicIncrease(MapSnatch *mapSnatch) {
    mapSnatch->mMosaicRamping = 1;
    mapSnatch->mTargetMosaicLevel = 0xf000;
}

void UpdateMosaicRamp(MapSnatch *mapSnatch) {
    if (mapSnatch->mMosaicRamping != 0) {
        s32 gap = mapSnatch->mTargetMosaicLevel - mapSnatch->mMosaicLevel;
        if (gap > 0x1800) {
            mapSnatch->mMosaicLevel = mapSnatch->mMosaicLevel + 0x1800;
        } else if (gap < -0x1800) {
            mapSnatch->mMosaicLevel = mapSnatch->mMosaicLevel - 0x1800;
        } else {
            mapSnatch->mMosaicLevel = mapSnatch->mTargetMosaicLevel;
            mapSnatch->mMosaicRamping = 0;
        }
        mapSnatch->mMosaicSize = mapSnatch->mMosaicLevel >> 12;
    } else {
        mapSnatch->mMosaicSize = 0;
    }
}

void UpdateWhiteFlash(MapSnatch *mapSnatch) {
    if (IsWhiteFlashRunning(mapSnatch) == FALSE) {
        return;
    }
    if (mapSnatch->mFlashState == WHITE_FLASH_STATE_START) {
        StopStream(gStreamSound, 0);
        StopAllWazaSounds(gWazaSound, 0);
        gStreamSoundVolumeFollowsFade = 1;
        gWazaVolumeFollowsFade = 0;
        PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_ESP_PEN02));
        gModeMgr->StartMainScreenFadeToWhite(10);
        mapSnatch->mFlashState = WHITE_FLASH_STATE_HOLD;
        mapSnatch->mFlashStateFrames = 0;
    } else if (mapSnatch->mFlashState == WHITE_FLASH_STATE_HOLD) {
        if (gModeMgr->IsMainScreenFadeDone() != FALSE) {
            if (mapSnatch->mFlashStateFrames > 70) {
                gModeMgr->FadeInMainScreen(20);
                mapSnatch->mFlashState = WHITE_FLASH_STATE_FADE_IN;
            }
        }
    } else if (mapSnatch->mFlashState == WHITE_FLASH_STATE_FADE_IN) {
        if (gModeMgr->IsMainScreenFadeDone() != FALSE) {
            gStreamSoundVolumeFollowsFade = 1;
            gWazaVolumeFollowsFade = 1;
            mapSnatch->mFlashState = WHITE_FLASH_STATE_NONE;
        }
    }
    mapSnatch->mFlashStateFrames++;
}

BOOL IsWhiteFlashRunning(MapSnatch *mapSnatch) {
    return mapSnatch->mFlashState != WHITE_FLASH_STATE_NONE;
}

void QueueCaptureMosaic(MapSnatch *mapSnatch) {
    s32 mosaicSize = mapSnatch->mMosaicSize;
    if (mosaicSize <= 0) {
        mosaicSize = mapSnatch->mDamageMosaicSize;
        if (mosaicSize <= 0) {
            mosaicSize = 0;
        }
    }
    reg_G2_BG3CNT |= 0x40;
    gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE, mosaicSize, mosaicSize);
}

void SpawnAssistRateEffects(MapSnatch *mapSnatch) {
    if (mapSnatch->mAssistType != LINE_TYPE_NORMAL) {
        Pokemon *pokemon = mapSnatch->GetPokemonList()->mFirst;
        while (pokemon != NULL) {
            if (pokemon->mKind != POKEMON_KIND_ASSIST) {
                if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                    pokemon->SpawnRateEffect(mapSnatch->mAssistType);
                }
            }
            pokemon = pokemon->mNext;
        }
    }
}

s32 CountMarkedLineupPokemon(MapSnatch *mapSnatch) {
    s32 count = 0;
    s32 i;
    s32 lineupCount = mapSnatch->mLineupCount;
    for (i = 0; i < lineupCount; i++) {
        Pokemon *pokemon = mapSnatch->mLineup[i].mPokemon;
        if (pokemon != NULL) {
            if ((pokemon->mCharacterFlags & CHARACTER_FLAGS_OUTLINES) != 0 || mapSnatch->mLineup[i].mSpecies == 0) {
                count++;
            }
        }
    }
    return count;
}

static inline PlayerRecord *GetMapPlayerRecord(s16 playerIndex) {
    return gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[playerIndex];
}

// Runs the capture mission each frame: play, lineup, assists, level up, release and the end.
s32 MapSnatch::UpdateEffectsAndState() {
    s32 flag;
    s32 menuChoice;
    s32 value;
    s32 lineTypeExtraValue;
    s32 levelOrClock;
    s32 previousCameraOffsetZ;
    s32 hpGainOrMemberIndex;
    s32 k;
    s32 otherIndex;
    s32 otherMemberIndex;
    Pokemon *pokemon;
    Pokemon *pickedPokemon;
    Pokemon *unused;
    MenuBase *menu;
    LevelRow *newLevelRow;
    PlayerRecord *playerRecord;
    Map::UpdateEffectsAndState();
    // A back choice from the menu is remembered until the current state reads it.
    menu = gMenuMgr->mMenu;
    if (menu == NULL) {
        menuChoice = -1;
    } else {
        menuChoice = menu->GetMenuChoice();
    }
    if (menuChoice == 8) {
        mMenuBackPressed = 1;
    }
    if (mSlowMotion != 0) {
        mSlowMotionFrames++;
        SetCaptureLineStopping(this, FALSE);
    }
    // Set when the player asked to open or close the party lineup this frame.
    flag = 0;
    if (mUpdateDisabled == 0) {
        if (gModeMgr->IsMainScreenFadedIn() != FALSE) {
            if (mLineupToggleRequested != 0) {
                if (CountLineupPokemon() > 0) {
                    flag = 1;
                }
                mLineupToggleRequested = 0;
                mMenuBackPressed = 0;
            }
        }
    }
    previousCameraOffsetZ = mCameraOffsetZ;
    switch (mState) {
        case MAP_SNATCH_STATE_IDLE:
            mIsPlayingState = 0;
            break;
        // Wait for the fade, then fade back in and start a waiting assist or resume play.
        case MAP_SNATCH_STATE_RESUME:
            flag = 0;
            mIsPlayingState = 0;
            if (gModeMgr->IsMainScreenFadeDone() != FALSE) {
                gStreamSoundVolumeFollowsFade = 1;
                gWazaVolumeFollowsFade = 1;
                gModeMgr->FadeInMainScreen(10);
                StartMosaicDecrease(this);
                mCameraOffsetZ = 0;
                flag = 1;
            }
            if (flag != 0) {
                mShowingLineup = 0;
                UnlockMapCaptureMenu(this);
                SpawnAssistRateEffects(this);
                if (mPartnerAssistPending != 0) {
                    StartPartnerAssist(this);
                    mState = MAP_SNATCH_STATE_PARTNER_ASSIST;
                } else if (mHealAssistPending != 0) {
                    StartHealAssist(this);
                    mState = MAP_SNATCH_STATE_HEAL_ASSIST;
                } else if (mHpToLineTypeAssistPending != 0) {
                    StartHpToLineTypeAssist(this);
                    mState = MAP_SNATCH_STATE_HP_TO_LINE_TYPE_ASSIST;
                } else if (mHoldOthersAssistPending != 0) {
                    StartHoldOthersAssist(this);
                    mState = MAP_SNATCH_STATE_HOLD_OTHERS_ASSIST;
                } else {
                    ShowMenuHpGauge(gMenuMgr);
                    if (CountLineupPokemon() > 0) {
                        SetMapIcon19Locked(FALSE);
                    }
                    SetMapIcon18Locked(FALSE);
                    mState = MAP_SNATCH_STATE_PLAY;
                }
            }
            break;
        // Normal play: check for the ways it can end or be interrupted, in order of priority.
        case MAP_SNATCH_STATE_PLAY:
            mIsPlayingState = TRUE;
            if (CountLineupPokemon() > 0) {
                SetMapIcon19Locked(FALSE);
            }
            SetMapIcon18Locked(FALSE);
            if (ShouldEndCapture(this) != FALSE) {
                mStep = 0;
                mState = MAP_SNATCH_STATE_CLEAR;
            } else if (mCaptureStopped != 0) {
                mState = MAP_SNATCH_STATE_DONE;
            } else if (mShakeEventRequested != 0) {
                StartShakeEvent(this);
                mState = MAP_SNATCH_STATE_SHAKE_EVENT;
            } else if (mTelopEndRequested != 0) {
                StartTelopEnd(this);
                mState = MAP_SNATCH_STATE_TELOP_END;
            } else if (flag != 0) {
                mUnk_1ba8 = 0;
                mStep = 10;
                ReleaseMenuHpGauge(gMenuMgr);
                gModeMgr->StartMainFadeToBlack(10);
                StartMosaicIncrease(this);
                mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
                mFgmFadeTimer = 10;
                mLineupFgm.Play(SE_OPEN_A);
                RefreshPartnerHighlight(this);
                mState = MAP_SNATCH_STATE_LINEUP_OPEN;
            } else if (RecordFreshCaptures(this) != FALSE) {
                SetMapIcon19Locked(TRUE);
                SetMapIcon18Locked(TRUE);
                mStep = 0;
                mState = MAP_SNATCH_STATE_LEVEL_UP_WAIT;
            } else if (mStopRequested != 0) {
                StopCapture();
                mStopRequested = 0;
            }
            MoveDoneTargetToLineup(this);
            break;
        // Fading out: once dark, stop the music and show the lineup.
        case MAP_SNATCH_STATE_LINEUP_OPEN:
            mIsPlayingState = 0;
            if (gModeMgr->IsMainScreenFadeDone() != FALSE) {
                StopStream(gStreamSound, 0);
                gStreamSoundVolumeFollowsFade = 1;
                gWazaVolumeFollowsFade = 0;
                mCameraOffsetZ = 0x60000;
                SetMapIcon19Locked(TRUE);
                SetMapIcon18Locked(TRUE);
                SetMapIcon12Locked(FALSE);
                LockMapCaptureMenu(this);
                RefreshPartnerHighlight(this);
                gModeMgr->FadeInMainScreen(10);
                StartMosaicDecrease(this);
                mShowingLineup = 1;
                ClearLineupPick(this);
                mState = MAP_SNATCH_STATE_LINEUP;
            }
            break;
        // The lineup is up: leave it on request, or on its own when play can no longer go on.
        case MAP_SNATCH_STATE_LINEUP:
            mIsPlayingState = 0;
            UpdateLineupHighlight(this);
            if (mCaptureStopped != 0 || mStopRequested != 0 || ShouldEndCapture(this) != FALSE) {
                RequestLineupToggle();
            }
        L_case4:
            if (flag != 0) {
                mUnk_1ba8 = 0;
                mStep = 10;
                gModeMgr->StartMainFadeToBlack(10);
                StartMosaicIncrease(this);
                mFgmFadeState = MAP_FGM_FADE_STATE_IN;
                mFgmFadeTimer = 10;
                mLineupFgm.Play(SE_OPEN_B);
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                    }
                }
                CloseCaptureMessage(this);
                mState = MAP_SNATCH_STATE_RESUME;
            }
            break;
        // Wait until the sent-out Pokemon is gone, and a little longer, before fading back.
        case MAP_SNATCH_STATE_FLY_AWAY:
            mIsPlayingState = 0;
            pokemon = mFlyingPokemon.GetPokemon();
            if (pokemon == NULL || pokemon->IsOutOfPlay() != FALSE) {
                mStep = mStep - 1;
                if (mStep < 0) {
                    gWazaSound->mUseFullVolume = 0;
                    mUnk_1ba8 = 0;
                    mStep = 10;
                    gModeMgr->StartMainFadeToBlack(10);
                    StartMosaicIncrease(this);
                    mFgmFadeState = MAP_FGM_FADE_STATE_IN;
                    mFgmFadeTimer = 10;
                    CloseCaptureMessage(this);
                    mState = MAP_SNATCH_STATE_RESUME;
                }
            }
            break;
        case MAP_SNATCH_STATE_LINEUP_CONFIRM:
            mIsPlayingState = 0;
            menu = gMenuMgr->mMenu;
            if (menu == NULL) {
                menuChoice = -1;
            } else {
                menuChoice = menu->GetMenuChoice();
            }
            if (flag != 0) {
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(15);
                }
                CloseCaptureMessage(this);
                goto L_case4;
            }
            if (menuChoice == 0) {
                mState = MAP_SNATCH_STATE_LINEUP_USE;
            } else if (mCaptureStopped != 0 || ShouldEndCapture(this) != FALSE) {
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(15);
                }
                CloseCaptureMessage(this);
                mState = MAP_SNATCH_STATE_LINEUP;
            }
            break;
        // After the confirmation closes, send the picked Pokemon out as an assist.
        case MAP_SNATCH_STATE_LINEUP_USE:
            mIsPlayingState = 0;
            if (IsMenuMgrChoiceOpen(gMenuMgr) == FALSE) {
                pickedPokemon = mLineup[mPickedIndex].mPokemon;
                gWazaSound->mUseFullVolume = 1;
                SetCharacterHandle(&mFlyingPokemon, pickedPokemon);
                pickedPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                gModeMgr->AddUsedPokemon(mPlayerIndex, pickedPokemon,
                                         mLineup[mPickedIndex].mMemberIndex != -1 ? LINEUP_ENTRY_MEMBER
                                                                                  : LINEUP_ENTRY_NOT_MEMBER);
                pickedPokemon->StartFlyAway();
                if (mLineup[mPickedIndex].mIsPartner == 0) {
                    mLineup[mPickedIndex].mPokemon = 0;
                }
                SetMapIcon19Locked(TRUE);
                // The partner has its own assist; for any other Pokemon the line type decides.
                mAssistType = pickedPokemon->GetLineType();
                if (mAssistType != LINE_TYPE_NORMAL) {
                    AddStatEntry(gPlayStats, 0x21000000, mAssistType, 1);
                }
                if (mLineup[mPickedIndex].mIsPartner != 0) {
                    mPartnerAssistPending = 1;
                } else if (mAssistType == LINE_TYPE_DENKI) {
                    mHealAssistPending = 1;
                } else if (mAssistType == LINE_TYPE_ESP) {
                    mHoldOthersAssistPending = 1;
                } else if (mAssistType == LINE_TYPE_AKU) {
                    value = pickedPokemon->GetLineTypeValue();
                    lineTypeExtraValue = pickedPokemon->GetLineTypeExtraValue();
                    SetLineType(mCaptureLine, mAssistType, value, lineTypeExtraValue);
                    mHpToLineTypeAssistPending = TRUE;
                } else {
                    value = pickedPokemon->GetLineTypeValue();
                    lineTypeExtraValue = pickedPokemon->GetLineTypeExtraValue();
                    SetLineType(mCaptureLine, mAssistType, value, lineTypeExtraValue);
                }
                mStep = 40;
                mState = MAP_SNATCH_STATE_FLY_AWAY;
            }
            break;
        case MAP_SNATCH_STATE_PARTNER_ASSIST:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInAssistCenterEffectState() != FALSE) {
                mPartnerAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = NULL;
                RecreatePartnerLineupPokemon(this);
                ShowMenuHpGauge(gMenuMgr);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(FALSE);
                }
                SetMapIcon18Locked(FALSE);
                StopAssistTint(this);
                mState = MAP_SNATCH_STATE_PLAY;
            }
            break;
        case MAP_SNATCH_STATE_HEAL_ASSIST:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInHealState() != FALSE) {
                mHealAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = NULL;
                ShowMenuHpGauge(gMenuMgr);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(FALSE);
                }
                SetMapIcon18Locked(FALSE);
                StopAssistTint(this);
                mState = MAP_SNATCH_STATE_PLAY;
            }
            break;
        case MAP_SNATCH_STATE_HP_TO_LINE_TYPE_ASSIST:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInHpToLineTypeState() != FALSE) {
                value = mAssistPokemon->GetNameNo();
                RequestCaptureMessage(this, 0xd60017, value, mOldHp, mHpCost);
                delete mAssistPokemon;
                mAssistPokemon = NULL;
                mState = MAP_SNATCH_STATE_HP_TO_LINE_TYPE_MESSAGE;
            }
            break;
        case MAP_SNATCH_STATE_HP_TO_LINE_TYPE_MESSAGE:
            mIsPlayingState = 0;
            if (IsCaptureMessageBusy(this) == FALSE) {
                CloseCaptureMessage(this);
                mHpToLineTypeAssistPending = 0;
                ShowMenuHpGauge(gMenuMgr);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(FALSE);
                }
                SetMapIcon18Locked(FALSE);
                StopAssistTint(this);
                mState = MAP_SNATCH_STATE_PLAY;
            }
            break;
        case MAP_SNATCH_STATE_HOLD_OTHERS_ASSIST:
            mIsPlayingState = 0;
            if (mAssistPokemon->IsNotInHoldOthersState() != FALSE) {
                mHoldOthersAssistPending = 0;
                delete mAssistPokemon;
                mAssistPokemon = NULL;
                ShowMenuHpGauge(gMenuMgr);
                if (CountLineupPokemon() > 0) {
                    SetMapIcon19Locked(FALSE);
                }
                SetMapIcon18Locked(FALSE);
                StopAssistTint(this);
                mState = MAP_SNATCH_STATE_PLAY;
            }
            break;
        case MAP_SNATCH_STATE_SHAKE_EVENT:
            flag = 0;
            mIsPlayingState = 0;
            // Shake event: targets with no line on them are sent away, then play resumes.
            if (mStep < 120) {
                mStep = mStep + 1;
                if (mStep == 30) {
                    DismissUnlinedPokemon(this);
                }
            } else {
                for (s32 i = 0; i < 8; i++) {
                    if (IsCharacterHandleValid(&mTargets[i]) != FALSE) {
                        pokemon = mTargets[i].mCharacter.GetPokemon();
                        if (pokemon != NULL) {
                            if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                                if (pokemon->mCaptureStarted == 0) {
                                    if (pokemon->IsCaptured() == FALSE) {
                                        if (pokemon->HasFinishedForcedLeave() == FALSE) {
                                            pokemon->StartForcedLeaveWithEffect();
                                        }
                                    }
                                }
                            }
                        }
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    FinishShakeEvent(this);
                    mState = MAP_SNATCH_STATE_PLAY;
                }
            }
            break;
        case MAP_SNATCH_STATE_TELOP_END:
            mIsPlayingState = 0;
            // End telop: wait a moment, show the message, then finish.
            if (mStep < 60) {
                mStep = mStep + 1;
            } else if (mStep == 60) {
                RequestCaptureSizedMessage(this, 0xda0019, 0);
                mStep = mStep + 1;
            } else {
                if (IsCaptureMessageBusy(this) == FALSE) {
                    CloseCaptureMessage(this);
                    FinishTelopEnd(this);
                    mState = MAP_SNATCH_STATE_DONE;
                }
            }
            break;
        case MAP_SNATCH_STATE_CLEAR:
            // Cleared: freeze play and start the jingle, or end at once when nothing was caught.
            if (mStep == 0) {
                RemoveMapLineCharacters();
                gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
                SetCaptureLineStopping(this, TRUE);
                SetTimerEnabled(FALSE);
                SetMapIcon19Locked(TRUE);
                SetMapIcon18Locked(TRUE);
                if (GetCaptureCount() > 0) {
                    gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_FANFARE01), 0);
                    mStep = 1;
                } else {
                    mStep = 0;
                    gModeMgr->StopCurrentSoundSeq(10);
                    mState = MAP_SNATCH_STATE_DONE;
                }
            } else if (mStep == 1) {
                if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                    // Record the captures, then report the experience gained.
                    value = RecordFreshCaptures(this);
                    if (mIsCompe == 0) {
                        if (mClearMessageId != 0) {
                            RequestCaptureMessage(this, mClearMessageId, 0, mGainedExperience, 0);
                        } else if (mGainedExperience == 0 ||
                                   GetNextLevelExperience(GetMapPlayerRecord(mPlayerIndex)) == 0) {
                            RequestCaptureMessage(this, 0x12e0014, 0, mGainedExperience, 0);
                        } else {
                            RequestCaptureMessage(this, 0x12e000a, 0, mGainedExperience, 0);
                        }
                    }
                    if (value != 0) {
                        mStep = 2;
                    } else {
                        mStep = 3;
                    }
                }
            } else {
                if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                    gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAP_BRIDGE, SEQ_CAP_BRIDGE), 600);
                }
                if (IsCaptureMessageBusy(this) == FALSE) {
                    CloseCaptureMessage(this);
                    if (mStep == 2) {
                        SetMapIcon19Locked(TRUE);
                        SetMapIcon18Locked(TRUE);
                        mStep = 0;
                        mState = MAP_SNATCH_STATE_LEVEL_UP_WAIT;
                    } else {
                        mStep = 0;
                        mState = MAP_SNATCH_STATE_DONE;
                    }
                }
            }
            break;
        case MAP_SNATCH_STATE_LEVEL_UP_WAIT:
            mIsPlayingState = 0;
            RemoveMapLineCharacters();
            gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
            SetCaptureLineStopping(this, TRUE);
            if (mStep == 0) {
                mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
                mFgmFadeTimer = 45;
            }
            // A short pause before the level up is shown.
            mStep = mStep + 1;
            if (mStep > 60) {
                mStep = 0;
                mState = MAP_SNATCH_STATE_LEVEL_UP_MESSAGE;
            }
            break;
        case MAP_SNATCH_STATE_LEVEL_UP_MESSAGE:
            mIsPlayingState = 0;
            if (mStep == 0) {
                // Level up: the message says how much the maximum HP and one other level value grew.
                LevelRow *oldLevelRow;
                levelOrClock = GetMapPlayerRecord(mPlayerIndex)->mLevel;
                if (levelOrClock < 1) {
                    levelOrClock = 1;
                } else if (levelOrClock > gGameData->mLevelMax) {
                    levelOrClock = gGameData->mLevelMax;
                }
                oldLevelRow = gGameData->mLevelTable + levelOrClock - 1;
                newLevelRow = GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex));
                hpGainOrMemberIndex = newLevelRow->mHpMax - oldLevelRow->mHpMax;
                k = newLevelRow->mShownLineLength - oldLevelRow->mShownLineLength;
                mSavedSoundSeqId = gModeMgr->GetSoundSeqId();
                gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_POWERUP_FANFARE, SEQ_POWERUP_FANFARE), 0);
                RequestCaptureMessage(this, 0x12e000b, 0, hpGainOrMemberIndex, k);
                mStep = 1;
            } else {
                if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                    gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAP_BRIDGE, SEQ_CAP_BRIDGE), 600);
                }
                if (IsCaptureMessageBusy(this) == FALSE) {
                    CloseCaptureMessage(this);
                    mStep = 0;
                    mState = MAP_SNATCH_STATE_LEVEL_UP_HEAL;
                }
            }
            break;
        case MAP_SNATCH_STATE_LEVEL_UP_HEAL:
            mIsPlayingState = 0;
            if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAP_BRIDGE, SEQ_CAP_BRIDGE), 600);
            }
            if (mStep == 0) {
                // Show the gauge at its new size, then refill it.
                SetMenuHpGaugeHpMax(gMenuMgr, GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex))->mHpMax);
                mStep = 1;
            } else if (mStep < 60) {
                mStep = mStep + 1;
            } else if (mStep == 60) {
                gModeMgr->AddHealAmount(mPlayerIndex, gMenuMgr->mHpGauge.mHpMax, 0);
                mStep = 100;
            } else if (mStep == 100) {
                if (gModeMgr->IsHealDone(mPlayerIndex) != FALSE) {
                    mStep = 0;
                    mState = MAP_SNATCH_STATE_LEVEL_UP_APPLY;
                }
            }
            break;
        case MAP_SNATCH_STATE_LEVEL_UP_APPLY:
            mIsPlayingState = 0;
            // Store the new level and HP, then end or carry on playing.
            newLevelRow = GetLevelRowForExperience(GetMapPlayerRecord(mPlayerIndex));
            playerRecord = GetMapPlayerRecord(mPlayerIndex);
            playerRecord->mLevel = newLevelRow->mLevel;
            RefreshLevelStats(playerRecord);
            SyncStatusVariables(playerRecord);
            SetHp(GetMapPlayerRecord(mPlayerIndex), gMenuMgr->mHp);
            if (AreAllPokemonCaptured() != FALSE) {
                mStep = 0;
                mState = MAP_SNATCH_STATE_DONE;
            } else {
                SetCaptureLineStopping(this, FALSE);
                u8 *disabledFlags = &gInputMgr->mCaptureLineInput.mDisabled;
                *disabledFlags = 0;
                disabledFlags[1] = *disabledFlags;
                mFgmFadeState = MAP_FGM_FADE_STATE_IN;
                mFgmFadeTimer = 45;
                gModeMgr->StartSoundSeqById(mSavedSoundSeqId, 120);
                mStep = 0;
                mState = MAP_SNATCH_STATE_PLAY;
            }
            break;
        case MAP_SNATCH_STATE_RELEASE_ASK:
            mShowingLineup = 1;
            mCameraOffsetZ = 0x60000;
            // Over the party limit: show how many must go.
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (gModeMgr->IsMainScreenFadedIn() != FALSE) {
                ClearReleaseSelection(this);
                RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
                CloseCaptureMessage(this);
                RequestCaptureInstantMessage(this, 0x12e0005, 0, GetPartyExcessCount(mPlayerIndex), 0);
                mState = MAP_SNATCH_STATE_RELEASE_ASK_WAIT;
            }
            break;
        case MAP_SNATCH_STATE_RELEASE_ASK_WAIT:
            mCameraOffsetZ = 0x60000;
            // Wait for the choice: pick by hand, or have the last removable members marked.
            menu = gMenuMgr->mMenu;
            if (menu == NULL) {
                menuChoice = -1;
            } else {
                menuChoice = menu->GetMenuChoice();
            }
            if (menuChoice == 0) {
                CloseCaptureMessage(this);
                mWaitTimer = 2;
                mState = MAP_SNATCH_STATE_RELEASE_SELECT_OPEN;
            } else if (menuChoice == 1) {
                s32 excessCount = GetPartyExcessCount(mPlayerIndex);
                s32 i = mLineupCount - 1;
                while (excessCount > 0) {
                    if (mLineup[i].mPokemon != 0) {
                        if (IsRemovableMember(&gGameData->mParties[mPlayerIndex], mLineup[i].mMemberIndex) != FALSE) {
                            excessCount = excessCount - 1;
                            mLineup[i].mPokemon->mCharacterFlags |= CHARACTER_FLAG_PURPLE_OUTLINE;
                        }
                    }
                    i = i - 1;
                }
                CloseCaptureMessage(this);
                mWaitTimer = 2;
                mState = MAP_SNATCH_STATE_RELEASE_LEAVE;
            }
            break;
        case MAP_SNATCH_STATE_RELEASE_SELECT_OPEN:
            mShowingLineup = 1;
            mCameraOffsetZ = 0x60000;
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (gModeMgr->IsMainScreenFadedIn() != FALSE) {
                if (IsMenuMgrChoiceOpen(gMenuMgr) == FALSE) {
                    ShowMapIcon12(this);
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0004, 0);
                    mRefusedTimer = 0;
                    ClearLineupPick(this);
                    mState = MAP_SNATCH_STATE_RELEASE_SELECT;
                }
            }
            break;
        case MAP_SNATCH_STATE_RELEASE_SELECT:
            // Choosing by hand: a refusal shows its message for a while before the usual prompt returns.
            mMenuBackPressed = 0;
            if (mRefusedTimer != 0) {
                if (mRefusedTimer == 200) {
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0002, mRefusedName);
                }
                mRefusedTimer = mRefusedTimer - 1;
                if (mRefusedTimer == 0) {
                    CloseCaptureMessage(this);
                    RequestCaptureSizedInstantMessage(this, 0x12e0004, 0);
                }
            }
            if (CountMarkedLineupPokemon(this) > 0) {
                if (mIcon13Shown == 0) {
                    if (gMenuMgr->mMenu != NULL) {
                        gMenuMgr->mMenu->OpenMenuIconSet(13);
                    }
                    mIcon13Shown = 1;
                }
            } else if (mIcon13Shown != 0) {
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(13);
                }
                mIcon13Shown = 0;
            }
            mCameraOffsetZ = 0x60000;
            menu = gMenuMgr->mMenu;
            if (menu == NULL) {
                menuChoice = -1;
            } else {
                menuChoice = menu->GetMenuChoice();
            }
            if (menuChoice == 6 && CountMarkedLineupPokemon(this) > 0) {
                CloseCaptureMessage(this);
                if (CountMarkedLineupPokemon(this) <= 0) {
                    mState = MAP_SNATCH_STATE_RELEASE_SELECT_OPEN;
                } else {
                    mWaitTimer = 60;
                    mState = MAP_SNATCH_STATE_RELEASE_LEAVE;
                }
            } else if (menuChoice == 8) {
                CloseCaptureMessage(this);
                if (GetPartyExcessCount(mPlayerIndex) > 0) {
                    mWaitTimer = 2;
                    mState = MAP_SNATCH_STATE_RELEASE_ASK;
                } else {
                    if (gMenuMgr->mMenu != NULL) {
                        gMenuMgr->mMenu->CloseMenuIconSet(12);
                    }
                    if (gMenuMgr->mMenu != NULL) {
                        gMenuMgr->mMenu->CloseMenuIconSet(13);
                    }
                    mIcon13Shown = 0;
                    mState = MAP_SNATCH_STATE_DONE;
                }
            }
            break;
        case MAP_SNATCH_STATE_RELEASE_LEAVE:
            // Once the confirmation closes, send every marked Pokemon away; the message names it if there is only one.
            if (mWaitTimer != 0) {
                mWaitTimer = mWaitTimer - 1;
            } else if (IsMenuMgrChoiceOpen(gMenuMgr) == FALSE) {
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(12);
                }
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(13);
                }
                mIcon13Shown = 0;
                Pokemon *soleMarkedPokemon = 0;
                for (s32 i = 0; i < mLineupCount; i++) {
                    pokemon = mLineup[i].mPokemon;
                    if (pokemon != NULL) {
                        if ((pokemon->mCharacterFlags & CHARACTER_FLAGS_OUTLINES) != 0) {
                            if (soleMarkedPokemon == NULL) {
                                soleMarkedPokemon = pokemon;
                            } else {
                                soleMarkedPokemon = NULL;
                                break;
                            }
                        }
                    }
                }
                for (s32 i = 0; i < mLineupCount; i++) {
                    if (mLineup[i].mPokemon != 0) {
                        if ((*(const u32 *) &mLineup[i].mPokemon->mCharacterFlags & CHARACTER_FLAGS_OUTLINES) != 0) {
                            mLineup[i].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                            mLineup[i].mPokemon->StartForcedLeave();
                            mLineup[i].mSpecies = 0;
                        }
                    }
                }
                CloseCaptureMessage(this);
                if (soleMarkedPokemon != NULL) {
                    RequestCaptureSizedInstantMessage(this, 0x12e0006, soleMarkedPokemon->GetNameNo());
                } else {
                    RequestCaptureSizedInstantMessage(this, 0x12e0007, 0);
                }
                mState = MAP_SNATCH_STATE_RELEASE_LEAVE_WAIT;
            }
            break;
        // When all have left, delete them and close the gaps in the member numbering.
        case MAP_SNATCH_STATE_RELEASE_LEAVE_WAIT: {
            s32 isWaiting = 0;
            for (s32 i = 0; i < mLineupCount; i++) {
                if (mLineup[i].mPokemon != 0) {
                    if (mLineup[i].mSpecies == 0) {
                        if (mLineup[i].mPokemon->HasFinishedForcedLeave() == FALSE) {
                            isWaiting = 1;
                            break;
                        }
                    }
                }
            }
            if (isWaiting == 0) {
                for (s32 i = 0; i < mLineupCount; i++) {
                    if (mLineup[i].mPokemon != 0) {
                        if (mLineup[i].mSpecies == 0) {
                            Player *memberCharacter;
                            hpGainOrMemberIndex = mLineup[i].mMemberIndex;
                            memberCharacter =
                                GetMemberCharacter(&gGameData->mParties[mPlayerIndex], hpGainOrMemberIndex);
                            if (memberCharacter != NULL) {
                                delete memberCharacter;
                            }
                            RemoveMemberAt(&gGameData->mParties[mPlayerIndex], hpGainOrMemberIndex);
                            delete mLineup[i].mPokemon;
                            mLineup[i].mPokemon = 0;
                            mLineup[i].mMemberIndex = -1;
                            for (otherIndex = 0; otherIndex < mLineupCount; otherIndex++) {
                                otherMemberIndex = mLineup[otherIndex].mMemberIndex;
                                if (otherMemberIndex != -1 && otherMemberIndex > hpGainOrMemberIndex) {
                                    mLineup[otherIndex].mMemberIndex = otherMemberIndex - 1;
                                }
                            }
                        }
                    }
                }
                CloseCaptureMessage(this);
                if (CountRemovableMembers(&gGameData->mParties[mPlayerIndex]) == 0) {
                    mState = MAP_SNATCH_STATE_DONE;
                } else if (mPartyOverLimit != 0 && GetPartyExcessCount(mPlayerIndex) < 1) {
                    mState = MAP_SNATCH_STATE_DONE;
                } else {
                    mWaitTimer = 60;
                    mState = MAP_SNATCH_STATE_RELEASE_SELECT_OPEN;
                }
            }
            break;
        }
        case MAP_SNATCH_STATE_DONE:
            mIsPlayingState = 0;
            break;
        default:
            break;
    }
    if (previousCameraOffsetZ != mCameraOffsetZ) {
        Vec3 cameraPoint = mOrigin;
        cameraPoint.x += 0x11000;
        cameraPoint.z += mCameraOffsetZ + 0xc800;
        gMapMgr->mMainCamera->LookAtPoint(&cameraPoint, 0);
    }
    // The weather stands still while the lineup, assists and level up are shown.
    if (mState == MAP_SNATCH_STATE_PLAY || mState == MAP_SNATCH_STATE_CLEAR || mState == 19 ||
        mState == MAP_SNATCH_STATE_SHAKE_EVENT || mState == MAP_SNATCH_STATE_TELOP_END ||
        mState == MAP_SNATCH_STATE_DONE) {
        UpdateMapWeather(&mWeather);
    }
    UpdateMosaicRamp(this);
    UpdateWhiteFlash(this);
    UpdateCaptureClock(this);
    for (s32 i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mPendingScores[i]) != FALSE) {
            Pokemon *scoredPokemon = mPendingScores[i].mCharacter.GetPokemon();
            // A finished capture adds to the clock and score; extra loops add time, joint ones score.
            if (scoredPokemon->mCaptureFinished != 0) {
                if (mScoringEnabled != 0) {
                    s32 score = mPendingScores[i].mScore;
                    s32 timeBonus = mPendingScores[i].mTimeBonus;
                    s32 bonusLoopCount = scoredPokemon->mExtraLoopCount - 1;
                    s32 jointCaptureCount = scoredPokemon->mJointCaptureCount;
                    if (bonusLoopCount < 0) {
                        bonusLoopCount = 0;
                    } else if (bonusLoopCount > 10) {
                        bonusLoopCount = 10;
                    }
                    levelOrClock = bonusLoopCount * 60 + timeBonus;
                    levelOrClock = mClock + levelOrClock;
                    if ((u32) levelOrClock < 0x14996ff) {
                        mClock = levelOrClock;
                    } else {
                        mClock = 0x14996ff;
                    }
                    if (jointCaptureCount > 1) {
                        mTimeBonusMgr->SpawnTimeBonus(scoredPokemon->GetPosition(), jointCaptureCount);
                        score = score * jointCaptureCount;
                    }
                    if (score > 0) {
                        gModeMgr->AddTrialScore(mPlayerIndex, score);
                    }
                }
                SetCharacterHandle(&mPendingScores[i].mCharacter, 0);
            }
        }
    }
    return 0;
}

BOOL IsSlowMotionSkipFrame(MapSnatch *mapSnatch) {
    if (mapSnatch->mSlowMotion != 0) {
        if (mapSnatch->mSlowMotionFrames % 5 > 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Updates a capture map for a frame; slow motion, a white flash or a level up hold most of it back.
s32 MapSnatch::UpdateAll() {
    s32 result;
    s32 updatesPokemon;
    UpdateCaptureMessage(this);
    result = UpdateEffectsAndState();
    UpdateLineStopFrames(this);
    if (IsSlowMotionSkipFrame(this) != FALSE) {
        return result;
    }
    if (IsWhiteFlashRunning(this) != FALSE) {
        return result;
    }
    if (IsCaptureInLevelUp(this) != FALSE) {
        if (mCaptureLineEnabled != 0) {
            if (IsCaptureLineStopped(this) == FALSE) {
                UpdateCaptureLine(mCaptureLine);
            }
        }
        return result;
    }
    if (mUpdateDisabled != 0) {
        UpdateEffectMgr(&mEffectMgr);
    } else {
        NopMapBg(mMapBg);
        if (mSecondMapBg != NULL) {
            NopMapBg(mSecondMapBg);
        }
        if (mShowingLineup != 0) {
            UpdatePokemonList(&mLineupList);
            UpdatePokemonMovement(&mLineupList);
            PlacePokemonSprites(&mLineupList);
        } else {
            // One state freezes the Pokemon while the effects and the line go on.
            updatesPokemon = 1;
            if (mState == 19) {
                updatesPokemon = 0;
            }
            if (updatesPokemon != 0) {
                UpdatePokemonList(&mPokemonList);
            }
            if (updatesPokemon != 0) {
                UpdatePokemonList(&mLineupList);
            }
            UpdateEffectMgr(&mEffectMgr);
            UpdateCollisions(&gCollisionList);
            UpdateHitAreas(&mHitAreas);
            UpdateScreenShake(&mScreenShake);
            if (updatesPokemon != 0) {
                UpdatePokemonMovement(&mPokemonList);
            }
            if (updatesPokemon != 0) {
                UpdatePokemonMovement(&mLineupList);
            }
            if (updatesPokemon != 0) {
                PlacePokemonSprites(&mPokemonList);
            }
            if (updatesPokemon != 0) {
                PlacePokemonSprites(&mLineupList);
            }
            if (mState == MAP_SNATCH_STATE_PLAY || mState == MAP_SNATCH_STATE_CLEAR || mState == 19 ||
                mState == MAP_SNATCH_STATE_SHAKE_EVENT || mState == MAP_SNATCH_STATE_TELOP_END ||
                mState == MAP_SNATCH_STATE_DONE) {
                if (mCaptureLineEnabled != 0) {
                    if (IsCaptureLineStopped(this) == FALSE) {
                        UpdateCaptureLine(mCaptureLine);
                    }
                }
            }
        }
        UpdateDamageMosaic(this);
    }
    return result;
}

void MapSnatch::Animate() {
    CaptureLine *captureLine;
    UpdateCaptureMenuButtons(this);
    if (IsSlowMotionSkipFrame(this) != FALSE) {
        return;
    }
    if (IsWhiteFlashRunning(this) != FALSE) {
        return;
    }
    if (IsCaptureInLevelUp(this) != FALSE) {
        return;
    }
    if (mShowingLineup != 0) {
        AnimatePokemonList(&mLineupList);
    } else {
        AnimatePokemonList(&mPokemonList);
        AdvanceAllEffectsAtPlayRate(&mEffectMgr);
    }
    AnimateMapWeather(&mWeather);
    if (mTimeBonusMgr != NULL) {
        AdvanceTimeBonuses(mTimeBonusMgr);
    }
    if (mState == MAP_SNATCH_STATE_PLAY || mState == MAP_SNATCH_STATE_CLEAR || mState == 19 ||
        mState == MAP_SNATCH_STATE_SHAKE_EVENT || mState == MAP_SNATCH_STATE_TELOP_END ||
        mState == MAP_SNATCH_STATE_DONE) {
        if (mCaptureLineEnabled != 0) {
            captureLine = mCaptureLine;
            AdvanceCaptureNumbers(&captureLine->mNumberMgr);
            AdvanceEffectBase(&captureLine->mAnchor);
            AdvanceEffectBase(&captureLine->mLineFlash);
        }
    }
}

void SetCaptureLineStopping(MapSnatch *mapSnatch, BOOL stopping) {
    if (stopping != 0) {
        if (mapSnatch->mLineStopFrames == 0) {
            mapSnatch->mLineStopFrames = 1;
        }
    } else {
        mapSnatch->mLineStopFrames = 0;
    }
}

void UpdateLineStopFrames(MapSnatch *mapSnatch) {
    if (mapSnatch->mLineStopFrames != 0) {
        if (mapSnatch->mLineStopFrames < 20) {
            mapSnatch->mLineStopFrames++;
        }
    }
}

BOOL IsCaptureLineStopped(MapSnatch *mapSnatch) {
    return mapSnatch->mLineStopFrames == 20;
}

BOOL ShouldDrawCaptureLine(MapSnatch *mapSnatch) {
    if (mapSnatch->mState == MAP_SNATCH_STATE_PLAY || mapSnatch->mState == MAP_SNATCH_STATE_CLEAR ||
        mapSnatch->mState == MAP_SNATCH_STATE_LEVEL_UP_WAIT || mapSnatch->mState == MAP_SNATCH_STATE_LEVEL_UP_MESSAGE ||
        mapSnatch->mState == MAP_SNATCH_STATE_LEVEL_UP_HEAL || mapSnatch->mState == 12 || mapSnatch->mState == 13 ||
        mapSnatch->mState == MAP_SNATCH_STATE_LEVEL_UP_APPLY || mapSnatch->mState == MAP_SNATCH_STATE_DONE) {
        return TRUE;
    }
    return FALSE;
}

// Draws a capture map: Pokemon, effects, weather, the capture line and the time bonuses.
void MapSnatch::DrawAll(MapCamera *camera) {
    s32 x = mLookAtInMap.x >> 9;
    s32 z = mLookAtInMap.z >> 9;
    QueueCaptureMosaic(this);
    SetFirstMapBgScroll(x, z);
    SetSecondMapBgScroll(x, z);
    AdvanceMapBgAnims(mMapBg);
    if (mSecondMapBg != NULL) {
        AdvanceMapBgAnims(mSecondMapBg);
    }
    if (mDrawHidden == 0) {
        if (camera->SetupMapView(this) != FALSE) {
            SetupShadowDraw(gShadowMgr);
            DrawPokemonShadows(&mPokemonList);
            DrawPokemonShadows(&mLineupList);
            DrawQueuedShadows(gShadowMgr);
            camera->ReleaseMapView();
        }
        if (camera->SetupMapView(this) != FALSE) {
            DrawPokemonList(&mPokemonList);
            DrawPokemonList(&mLineupList);
            DrawAllEffects(&mEffectMgr, 0x7fff);
            camera->ReleaseMapView();
        }
        if (camera->SetupMapView(this) != FALSE) {
            DrawPokemonDiscs(&mPokemonList);
            DrawPokemonDiscs(&mLineupList);
            camera->ReleaseMapView();
        }
        if (mState != MAP_SNATCH_STATE_RESUME && mState != MAP_SNATCH_STATE_LINEUP &&
            mState != MAP_SNATCH_STATE_LINEUP_CONFIRM && mState != MAP_SNATCH_STATE_LINEUP_USE &&
            mState != MAP_SNATCH_STATE_FLY_AWAY && mState != MAP_SNATCH_STATE_RELEASE_ASK_WAIT &&
            mState != MAP_SNATCH_STATE_RELEASE_ASK && mState != MAP_SNATCH_STATE_RELEASE_SELECT &&
            mState != MAP_SNATCH_STATE_RELEASE_SELECT_OPEN && mState != MAP_SNATCH_STATE_RELEASE_LEAVE &&
            mState != MAP_SNATCH_STATE_RELEASE_LEAVE_WAIT) {
            DrawMapWeather(&mWeather);
        }
        if (ShouldDrawCaptureLine(this) != FALSE) {
            if (mCaptureLineEnabled != 0) {
                mCaptureLine->DrawLoops();
            }
        }
        if (ShouldDrawCaptureLine(this) != FALSE) {
            UpdateDamageFlash(this);
            if (mCaptureLineEnabled != 0) {
                mCaptureLine->Draw();
            }
        }
        if (camera->SetupMapView(this) != FALSE) {
            if (mTimeBonusMgr != NULL) {
                DrawTimeBonuses(mTimeBonusMgr);
            }
            camera->ReleaseMapView();
        }
        DrawCoverPolygon();
    }
}

// Returns whether the picked lineup Pokemon can be used now and, unless only checking, shows its message.
BOOL ShowPickMessage(MapSnatch *mapSnatch, BOOL checkOnly) {
    BOOL isUsable;
    Pokemon *pokemon;
    s32 currentHp;
    s32 hpCost;
    s32 messageId;
    s32 typeSpeciesOrCost;
    isUsable = TRUE;
    if (mapSnatch->mPickedIndex != -1) {
        pokemon = mapSnatch->mLineup[mapSnatch->mPickedIndex].mPokemon;
        currentHp = 0;
        hpCost = 0;
        messageId = 0xd60000;
        typeSpeciesOrCost = pokemon->GetLineType();
        // A partner is told apart by species and needs some of the partner gauge.
        if (mapSnatch->mLineup[mapSnatch->mPickedIndex].mIsPartner != 0) {
            typeSpeciesOrCost = pokemon->GetCharacterId();
            if (gMenuMgr->mHpGauge.mPartnerGauge < 1) {
                if (typeSpeciesOrCost == SPECIES_PLUSLE_PARTNER) {
                    messageId = 0xd6001e;
                } else if (typeSpeciesOrCost == SPECIES_MINUN_PARTNER) {
                    messageId = 0xd60020;
                }
                isUsable = FALSE;
            } else if (typeSpeciesOrCost == SPECIES_PLUSLE_PARTNER) {
                messageId = 0xd6001d;
            } else if (typeSpeciesOrCost == SPECIES_MINUN_PARTNER) {
                messageId = 0xd6001f;
            }
        } else if (typeSpeciesOrCost == 16) {
            // This line type costs a share of HP, so it cannot be used with 1 HP or less.
            typeSpeciesOrCost = pokemon->GetLineTypeHpCost();
            if (typeSpeciesOrCost == 0) {
                messageId = 0xd60015;
                isUsable = currentHp;
            } else {
                hpCost = typeSpeciesOrCost;
                messageId = 0xd60012;
                currentHp = gMenuMgr->mHp;
            }
        } else if (typeSpeciesOrCost == 9) {
            messageId = 0xd60001;
        } else if (typeSpeciesOrCost == 12) {
            messageId = 0xd60002;
        } else if (typeSpeciesOrCost == 2) {
            messageId = 0xd60003;
        } else if (typeSpeciesOrCost == 10) {
            messageId = 0xd60004;
        } else if (typeSpeciesOrCost == 4) {
            messageId = 0xd60005;
        } else if (typeSpeciesOrCost == 7) {
            messageId = 0xd60006;
        } else if (typeSpeciesOrCost == 13) {
            messageId = 0xd60007;
        } else if (typeSpeciesOrCost == 11) {
            messageId = 0xd6001b;
        } else if (typeSpeciesOrCost == 14) {
            messageId = 0xd60008;
        } else if (typeSpeciesOrCost == 5) {
            messageId = 0xd60021;
        } else if (typeSpeciesOrCost == 3) {
            messageId = 0xd60022;
        } else if (typeSpeciesOrCost == 6) {
            messageId = 0xd60023;
        } else if (typeSpeciesOrCost == 1) {
            messageId = 0xd60024;
        }
        if (checkOnly == 0) {
            CloseCaptureMessage(mapSnatch);
            RequestCaptureInstantMessage(mapSnatch, messageId, 0, currentHp, hpCost);
        }
    }
    return isUsable;
}

// Handles a lineup touch while picking an assist or releasing; the result says what it did.
s32 MapSnatch::PickPokemon(Character *pokemon) {
    s32 memberIndex;
    s32 i;
    s32 isUsableOrLineupCount;
    s32 previousPickedIndex;
    s32 releaseCharacterId;
    s32 releaseNoInKind;
    BOOL isAlreadyPicked;
    s32 pickedCharacterId;
    s32 pickedNoInKind;
    if (gModeMgr->IsMainScreenFadedIn() == FALSE) {
        return 0;
    }
    if (mCaptureStopped == 0 && mLineupToggleRequested == 0 && mMenuBackPressed == 0 && mStopRequested == 0) {
        // Touching nothing backs out of the pick.
        if (pokemon == NULL) {
            if (mState == MAP_SNATCH_STATE_LINEUP_CONFIRM) {
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(0x12);
                }
                SetMapIcon12Locked(FALSE);
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                    }
                }
                CloseCaptureMessage(this);
                ClearLineupPick(this);
                mState = MAP_SNATCH_STATE_LINEUP;
            } else if (mState == MAP_SNATCH_STATE_LINEUP) {
                if (mPickedIndex != -1) {
                    if (mLineup[mPickedIndex].mPokemon != 0) {
                        mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                    }
                }
                CloseCaptureMessage(this);
                ClearLineupPick(this);
            }
            return 0;
        }
        // Picking an assist: a touch selects it and, if it can be used, offers to confirm it.
        if (mState == MAP_SNATCH_STATE_LINEUP || mState == MAP_SNATCH_STATE_LINEUP_CONFIRM) {
            for (i = 0; i < mLineupCount; i++) {
                if (mLineup[i].mPokemon == pokemon) {
                    if (mPickedIndex == i) {
                        isAlreadyPicked = TRUE;
                    } else {
                        isAlreadyPicked = FALSE;
                    }
                    if (isAlreadyPicked == 0) {
                        if (mPickedIndex != -1) {
                            if (mLineup[mPickedIndex].mPokemon != 0) {
                                mLineup[mPickedIndex].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                            }
                        }
                        pokemon->mCharacterFlags |= CHARACTER_FLAG_PURPLE_OUTLINE;
                        mPickedIndex = i;
                        ModeMgr *modeMgr = gModeMgr;
                        pickedCharacterId = pokemon->GetCharacterId();
                        pickedNoInKind = pokemon->GetNoInKind();
                        modeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, pickedCharacterId, pickedNoInKind, 0);
                    }
                    isUsableOrLineupCount = ShowPickMessage(this, isAlreadyPicked);
                    if (mState == MAP_SNATCH_STATE_LINEUP) {
                        if (isUsableOrLineupCount != 0) {
                            RequestMenuByKind(gMenuMgr, MENU_KIND_TUKAU, 0x80, 0x60, 0);
                            SetMapIcon12Locked(TRUE);
                            mState = MAP_SNATCH_STATE_LINEUP_CONFIRM;
                            if (mLineup[i].mMemberIndex != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        return 0;
                    } else if (mState == MAP_SNATCH_STATE_LINEUP_CONFIRM) {
                        if (isUsableOrLineupCount != 0) {
                            if (mLineup[i].mMemberIndex != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        if (gMenuMgr->mMenu != NULL) {
                            gMenuMgr->mMenu->CloseMenuIconSet(0x12);
                        }
                        SetMapIcon12Locked(FALSE);
                        mState = MAP_SNATCH_STATE_LINEUP;
                        return 0;
                    }
                }
            }
        } else if (mState == MAP_SNATCH_STATE_RELEASE_SELECT) {
            // Releasing members: a touch marks or unmarks one, unless it may not be released.
            isUsableOrLineupCount = mLineupCount;
            memberIndex = -1;
            for (i = 0; i < isUsableOrLineupCount; i++) {
                if (mLineup[i].mPokemon == pokemon) {
                    memberIndex = mLineup[i].mMemberIndex;
                    break;
                }
            }
            if (memberIndex != -1) {
                previousPickedIndex = mPickedIndex;
                mPickedIndex = memberIndex;
                if (IsRemovableMember(&gGameData->mParties[mPlayerIndex], memberIndex) == FALSE) {
                    pokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                    mRefusedTimer = 200;
                    mRefusedName = pokemon->GetNameNo();
                    if (mPickedIndex != previousPickedIndex) {
                        ModeMgr *modeMgr = gModeMgr;
                        releaseCharacterId = pokemon->GetCharacterId();
                        releaseNoInKind = pokemon->GetNoInKind();
                        modeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, releaseCharacterId, releaseNoInKind, 0);
                    }
                    return 5;
                }
                if ((*(s32 *) &pokemon->mCharacterFlags & CHARACTER_FLAGS_OUTLINES) == 0) {
                    pokemon->mCharacterFlags |= CHARACTER_FLAG_PURPLE_OUTLINE;
                    if (mPickedIndex != previousPickedIndex) {
                        ModeMgr *modeMgr = gModeMgr;
                        releaseCharacterId = pokemon->GetCharacterId();
                        releaseNoInKind = pokemon->GetNoInKind();
                        modeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, releaseCharacterId, releaseNoInKind, 0);
                    }
                    return 3;
                }
                pokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
                gModeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, 0, 0, 0);
                ClearLineupPick(this);
                return 4;
            }
        }
    }
    return 0;
}

void MapSnatch::StartCapture() {
    mUpdateDisabled = 0;
    SetCaptureLineEnabled(TRUE);
    if (mState != MAP_SNATCH_STATE_IDLE) {
        return;
    }
    mIcon18Off = 0;
    mIcon19Off = 0;
    mIcon12Off = 1;
    if (CountLineupPokemon() > 0 && mIcon19Forbidden == 0) {
        SetMapIcon19Locked(FALSE);
    }
    if (mIcon19Forbidden != 0 && gMenuMgr->mMenu != NULL) {
        gMenuMgr->mMenu->SetMenuIconKindParked(MENU_ICON_KIND_PEN, TRUE);
    }
    if (mIcon18Forbidden == 0) {
        SetMapIcon18Locked(FALSE);
    }
    StopLineDrawing();
    mState = MAP_SNATCH_STATE_PLAY;
}

void MapSnatch::StopCapture() {
    mCaptureStopped = 1;
    RemoveMapLineCharacters();
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
    if (gModeMgr->IsTrialRequested(mPlayerIndex) == FALSE) {
        SetCaptureLineStopping(this, TRUE);
    }
}

BOOL MapSnatch::IsCaptureFinished() {
    return mState == MAP_SNATCH_STATE_DONE;
}

void MapSnatch::SetMapIcon19Locked(BOOL locked) {
    mIcon19Unlocked = locked == 0;
}

void MapSnatch::SetMapIcon18Locked(BOOL locked) {
    if (locked == 0 && mIcon18Forbidden != 0) {
        return;
    }
    mIcon18Unlocked = locked == 0;
}

void MapSnatch::SetMapIcon12Locked(BOOL locked) {
    mIcon12Unlocked = locked == 0;
}

void LockMapCaptureMenu(MapSnatch *mapSnatch) {
    gModeMgr->SetCaptureMenuLocked(mapSnatch->mPlayerIndex, TRUE);
    mapSnatch->mIcon12Off = 0;
}

void UnlockMapCaptureMenu(MapSnatch *mapSnatch) {
    gModeMgr->SetCaptureMenuLocked(mapSnatch->mPlayerIndex, FALSE);
    mapSnatch->mIcon19Off = 0;
    mapSnatch->mIcon12Off = 1;
    mapSnatch->SetMapIcon12Locked(TRUE);
}

// Drops more Pokemon to capture into the running map and adds more to the lineup.
void MapSnatch::AddCaptureSpawns(MapCreateParams *params) {
    s32 spawnIndex;
    s32 j;
    s32 lineupCount;
    s32 k;
    if (params->mSpawnCount != 0) {
        Vec3 homeLookAt = mHomeLookAt;
        for (spawnIndex = 0; spawnIndex < params->mSpawnCount; spawnIndex++) {
            PokemonSpawnParams spawnParams;
            Pokemon *pokemon;
            spawnParams.mSpecies = params->mSpawns[spawnIndex].mSpecies;
            spawnParams.mKind = POKEMON_KIND_CAPTURE;
            spawnParams.mPokemonFlags = params->mSpawns[spawnIndex].mPokemonFlags;
            spawnParams.mPosition.x = homeLookAt.x + params->mSpawns[spawnIndex].mPosX;
            // They start high above the map.
            spawnParams.mPosition.y = 0x19000;
            spawnParams.mPosition.z = homeLookAt.z + params->mSpawns[spawnIndex].mPosZ;
            spawnParams.mHeading = RADIANS_HALF_TURN;
            spawnParams.mSpawnMapId = 0;
            spawnParams.mSpawnId = -1;
            spawnParams.mPartyIndex = mPlayerIndex;
            spawnParams.mSourcePokemon = NULL;
            spawnParams.mUnk_2a = 0;
            pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawnParams, this);
            pokemon->SetFallState();
            for (j = 0; j < 8; j++) {
                if (IsCharacterHandleValid(&mTargets[j]) == FALSE) {
                    SetCharacterHandle(&mTargets[j].mCharacter, pokemon);
                    mTargets[j].mScore = params->mSpawns[spawnIndex].mScore;
                    mTargets[j].mTimeBonus = params->mSpawns[spawnIndex].mTimeBonus;
                    mTargets[j].mStaysCounted = params->mSpawns[spawnIndex].mStaysCounted;
                    mTargets[j].mCaptureRecorded = 0;
                    break;
                }
            }
        }
    }
    if (params->mSecondSpawnCount != 0) {
        lineupCount = mLineupCount;
        for (k = 0; k < params->mSecondSpawnCount; k++) {
            if (lineupCount < 32) {
                Vec3 position;
                SetVec(&position, 0, 0, 0);
                mLineup[lineupCount].mPokemon =
                    CreateLineupPokemon(this, params->mSecondSpawns[k].mSpecies, &position, 0);
                mLineup[lineupCount].mSpecies = params->mSecondSpawns[k].mSpecies;
                mLineup[lineupCount].mMemberIndex = -1;
                mLineup[lineupCount].mIsPartner = 0;
                lineupCount++;
            }
        }
        mLineupCount = lineupCount;
        ArrangeLineup(this);
    }
}

void MapSnatch::StartSlowMotion() {
    gModeMgr->StopCurrentSoundSeq(0);
    mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
    mFgmFadeTimer = 0;
    mSlowMotion = 1;
    mSlowMotionFrames = 0;
}

void MapSnatch::SetBgColorsInverted(BOOL inverted) {
    Map::SetBgColorsInverted(inverted);
}

void MapSnatch::DeleteTargetsOfSpecies(s32 species) {
    s32 i;
    Pokemon *pokemon;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            pokemon = mTargets[i].mCharacter.GetPokemon();
            if (species == pokemon->GetSpeciesId()) {
                if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                    if (pokemon->IsCaptured() == FALSE) {
                        delete pokemon;
                        SetCharacterHandle(&mTargets[i].mCharacter, 0);
                    }
                }
            }
        }
    }
}

void MapSnatch::DeleteAllTargets() {
    s32 i;
    Pokemon *pokemon;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            pokemon = mTargets[i].mCharacter.GetPokemon();
            delete pokemon;
            SetCharacterHandle(&mTargets[i].mCharacter, 0);
        }
    }
}

void MapSnatch::SetLineLengthLimit(s32 lengthLimit) {
    mCaptureLine->mLengthLimit = lengthLimit;
}

void MapSnatch::ApplyLineBreakPenalty() {
    if (mTimePenaltyEnabled != 0) {
        if (mClock > 600) {
            mClock -= 600;
        } else {
            mClock = 0;
        }
    }
}

void MapSnatch::ApplyLineHitPenalty() {
    if (mTimePenaltyEnabled != 0) {
        if (mClock > 600) {
            mClock -= 600;
        } else {
            mClock = 0;
        }
    } else if (gMenuMgr->mHp > 0) {
        DecrementMenuHpGaugeHp(gMenuMgr);
        AddStat(gPlayStats, 0x11000009, 1);
    }
}

s32 MapSnatch::GetMaxCapturedAtOnce() {
    return mCaptureLine->mMaxCapturedAtOnce;
}

void MapSnatch::SetLineNeedsAllAtOnce(BOOL needsAllAtOnce) {
    mCaptureLine->mNeedsAllAtOnce = needsAllAtOnce;
}

void MapSnatch::AddCapture(Character *character, s32 capturedCount) {
    s16 score;
    s16 timeBonus;
    s32 targetIndex;
    s32 i;
    s32 j;
    targetIndex = -1;
    for (i = 0; i < 8; i++) {
        if (mTargets[i].mCharacter.GetCharacter() == character) {
            targetIndex = i;
            break;
        }
    }
    mCaptureCount++;
    if (mScoringEnabled != 0 && mCaptureStopped == 0) {
        if (targetIndex != -1) {
            score = mTargets[targetIndex].mScore;
            timeBonus = mTargets[targetIndex].mTimeBonus;
        } else {
            score = 0;
            timeBonus = 0;
        }
        for (j = 0; j < 8; j++) {
            if (IsCharacterHandleValid(&mPendingScores[j]) == FALSE) {
                SetCharacterHandle(&mPendingScores[j].mCharacter, character);
                mPendingScores[j].mScore = score;
                mPendingScores[j].mTimeBonus = timeBonus;
                break;
            }
        }
    }
}

void MapSnatch::StartHoldOthers(Pokemon *exceptPokemon) {
    Pokemon *pokemon;
    StartMapExtraTint(this, 0x294a, 40);
    for (pokemon = mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        if (pokemon != exceptPokemon) {
            SetWaitControl(gCharacterMgr, pokemon);
        }
    }
}

void MapSnatch::StopHoldOthers() {
    Pokemon *pokemon;
    StartMapExtraTint(this, 0x5294, 40);
    for (pokemon = mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        RemoveActionControl(gCharacterMgr, pokemon);
    }
}

void StartAssistTint(MapSnatch *mapSnatch, BOOL assistOnly) {
    Pokemon *pokemon;
    StartMapExtraTint(mapSnatch, 0x5294, 20);
    for (pokemon = mapSnatch->mPokemonList.mFirst; pokemon != NULL; pokemon = pokemon->mNext) {
        if (assistOnly == 0 || pokemon == mapSnatch->mAssistPokemon) {
            pokemon->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
        } else {
            pokemon->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
        }
    }
}

void StopAssistTint(MapSnatch *mapSnatch) {
    StartMapExtraTint(mapSnatch, 0x7fff, 20);
}

void MapSnatch::StartWhiteFlash() {
    mFlashState = WHITE_FLASH_STATE_START;
}

void MapSnatch::RequestShakeEvent() {
    mShakeEventRequested = 1;
}

BOOL MapSnatch::IsShakeEventActive() {
    if (mShakeEventRequested != 0) {
        return TRUE;
    }
    return mState == MAP_SNATCH_STATE_SHAKE_EVENT;
}

void MapSnatch::RequestTelopEnd(s16 telopId) {
    mTelopEndRequested = 1;
    mTelopId = telopId;
}

BOOL MapSnatch::IsTelopEndActive() {
    if (mTelopEndRequested != 0) {
        return TRUE;
    }
    return mState == MAP_SNATCH_STATE_TELOP_END;
}

void MapSnatch::RequestStopCapture() {
    mStopRequested = 1;
}

s32 MapSnatch::GetCaptureRecords(MapCaptureRecord **records) {
    *records = mRecords;
    return mRecordCount;
}

// Records a capture and grants its experience; returns nonzero when that reaches the next level.
BOOL MapSnatch::RecordCapture(Pokemon *pokemon) {
    BOOL leveledUp;
    s32 targetIndex;
    s32 i;
    leveledUp = FALSE;
    targetIndex = -1;
    for (i = 0; i < 8; i++) {
        if (IsCharacterHandleValid(&mTargets[i])) {
            if (mTargets[i].mCharacter.GetPokemon() == pokemon) {
                targetIndex = i;
                break;
            }
        }
    }
    if (targetIndex != -1) {
        if (mTargets[targetIndex].mCaptureRecorded != 0) {
            return FALSE;
        }
    }
    if (targetIndex != -1) {
        mTargets[targetIndex].mCaptureRecorded = 1;
        if (mRecordCount < 8) {
            mRecords[mRecordCount].mPokemon = pokemon;
            mRecords[mRecordCount].mTargetIndex = targetIndex;
            mRecords[mRecordCount].mSpecies = pokemon->GetCharacterId();
            mRecordCount++;
        }
    } else {
        pokemon->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
        if (mRecordCount < 8) {
            mRecords[mRecordCount].mPokemon = 0;
            mRecords[mRecordCount].mTargetIndex = -1;
            mRecords[mRecordCount].mSpecies = pokemon->GetCharacterId();
            mRecordCount++;
        }
    }
    if (mExperienceDisabled == 0) {
        s32 experience = pokemon->GetGrantedExperience();
        PlayerRecord *playerRecord;
        u32 nextLevelExperience;
        AddExperience(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]], experience);
        mGainedExperience += experience;
        playerRecord = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]];
        {
            u16 level = playerRecord->mLevel;
            if (level == GetLevelCap(playerRecord)) {
                return FALSE;
            }
        }
        nextLevelExperience =
            GetNextLevelExperience(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]]);
        if (nextLevelExperience == 0) {
            return FALSE;
        }
        if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]].mExperience >=
            nextLevelExperience) {
            leveledUp = TRUE;
        }
    }
    return leveledUp;
}

inline MapBase::~MapBase() {}

BOOL RecordFreshCaptures(MapSnatch *mapSnatch) {
    BOOL leveledUp = FALSE;
    Pokemon *pokemon = mapSnatch->GetPokemonList()->mFirst;
    while (pokemon != NULL) {
        if (pokemon->IsCaptured() != FALSE) {
            u32 flags = pokemon->mCharacterFlags;
            if ((flags & CHARACTER_FLAG_IN_PLAY) == 0 && (flags & CHARACTER_FLAG_DELETE_REQUESTED) == 0) {
                if (mapSnatch->RecordCapture(pokemon) != FALSE) {
                    leveledUp = TRUE;
                }
            }
        }
        pokemon = pokemon->mNext;
    }
    return leveledUp;
}

BOOL IsCaptureInLevelUp(MapSnatch *mapSnatch) {
    return (u32) (mapSnatch->mState - MAP_SNATCH_STATE_LEVEL_UP_WAIT) <=
                   MAP_SNATCH_STATE_LEVEL_UP_APPLY - MAP_SNATCH_STATE_LEVEL_UP_WAIT
               ? TRUE
               : FALSE;
}

BOOL ShouldEndCapture(MapSnatch *mapSnatch) {
    if (mapSnatch->mEndCheckDisabled != 0) {
        return FALSE;
    }
    if (mapSnatch->AreAllPokemonCaptured() != FALSE) {
        return TRUE;
    }
    return mapSnatch->IsOnlyAssistActiveOnMap();
}

void MapSnatch::StartDamageEffect(s32 level) {
    if (level == 0) {
        mDamageEffectLevel = 0;
        mDamageEffectTimer = 0;
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = 0;
        return;
    }
    u32 shakePatternId = gDamageEffectParams[level].mShakePatternId;
    u32 frameCount = gDamageEffectParams[level].mFrameCount;
    u32 mosaicFrameCount = gDamageEffectParams[level].mMosaicFrameCount;
    StartShakePattern(&mScreenShake, shakePatternId);
    if (mDamageEffectLevel < level) {
        mDamageEffectLevel = level;
        mDamageEffectTimer = frameCount;
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = mosaicFrameCount;
    } else if (mDamageEffectLevel == level) {
        if (mDamageEffectTimer < frameCount) {
            mDamageEffectTimer = frameCount;
        }
        mDamageFlashFrames = 0;
        mDamageMosaicTimer = mosaicFrameCount;
    }
}

void UpdateDamageMosaic(MapSnatch *mapSnatch) {
    if (mapSnatch->mDamageMosaicTimer != 0) {
        mapSnatch->mDamageMosaicTimer--;
    }
    mapSnatch->mDamageMosaicSize = mapSnatch->mDamageMosaicTimer >> 2;
}

void UpdateDamageFlash(MapSnatch *mapSnatch) {
    if (mapSnatch->mDamageEffectLevel != 0) {
        if (mapSnatch->mDamageEffectTimer != 0) {
            mapSnatch->mDamageEffectTimer--;
        }
        if (mapSnatch->mDamageEffectTimer == 0) {
            mapSnatch->mDamageEffectLevel = 0;
        }
        mapSnatch->mDamageFlashFrames++;
    }
    if (mapSnatch->mDamageEffectLevel != 0) {
        if (mapSnatch->mDamageFlashFrames < 4) {
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_MTX_MODE = 0;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_COLOR = 0x318c;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_POLYGON_ATTR = 0x001f00c0;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0xf000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0x1000f000;
            reg_G3_END_VTXS = 0;
            gModeMgr->SetMainVisiblePlanes(1);
        }
    } else {
        gModeMgr->SetMainVisiblePlanes(mapSnatch->mSavedVisiblePlanes);
    }
}

void MapSnatch::SetPickMessageHidden(BOOL hidden) {
    if (hidden != 0) {
        if (IsCaptureMessageBusy(this) == FALSE) {
            return;
        }
        CloseCaptureMessage(this);
        return;
    }
    if (mState == MAP_SNATCH_STATE_LINEUP || mState == MAP_SNATCH_STATE_LINEUP_CONFIRM) {
        ShowPickMessage(this, FALSE);
    }
}

void ClearReleaseSelection(MapSnatch *mapSnatch) {
    s32 i;
    for (i = 0; i < mapSnatch->mLineupCount; i++) {
        if (mapSnatch->mLineup[i].mPokemon != 0) {
            mapSnatch->mLineup[i].mPokemon->mCharacterFlags &= ~CHARACTER_FLAG_PURPLE_OUTLINE;
        }
    }
    gModeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, 0, 0, 0);
    if (gMenuMgr->mMenu != NULL) {
        gMenuMgr->mMenu->CloseMenuIconSet(12);
    }
    if (gMenuMgr->mMenu != NULL) {
        gMenuMgr->mMenu->CloseMenuIconSet(13);
    }
    mapSnatch->mIcon13Shown = 0;
}

void ShowMapIcon12(MapSnatch *mapSnatch) {
    gModeMgr->RequestMenu(FIELD_MENU_REQUEST_POKEMON_CHANGE, 0, 0, 0);
    if (gMenuMgr->mMenu != NULL) {
        gMenuMgr->mMenu->OpenMenuIconSet(12);
    }
}

void MapSnatch::StartReleaseSelection() {
    mPartyOverLimit = GetPartyExcessCount(mPlayerIndex) > 0;
    if (mPartyOverLimit != 0) {
        mState = MAP_SNATCH_STATE_RELEASE_ASK;
    } else {
        mState = MAP_SNATCH_STATE_RELEASE_SELECT_OPEN;
    }
}

BOOL MapSnatch::IsReleaseSelectionDone() {
    return mState == MAP_SNATCH_STATE_DONE;
}

s32 MapSnatch::GetReleaseCount() {
    s32 count = 0;
    if (mIsReleaseMap != 0) {
        count = CountMarkedLineupPokemon(this);
    }
    return count;
}

MapMgr::MapMgr() : mCharacterMgr(0x5c) {
    gMapMgr = this;
    LoadMapCsv();
}

Billboard::Billboard() {
    InitBillboard(this);
}

void MapMgr::LoadMapCsv() {
    CompressibleFile compressibleFile;
    DataFile dataFile;
    InitAndOpenFile(&compressibleFile, "map/map_csv");
    mMapCsv = AllocBlock(GetFileTotalSize(&compressibleFile, 1));
    ReadFileData(&compressibleFile, mMapCsv, 0);
    DC_FlushRange(mMapCsv, GetFileDataSize(&compressibleFile));
    {
        u32 fileDataSize = GetFileDataSize(&compressibleFile);
        void *csvData = mMapCsv;
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, csvData, fileDataSize);
    }
    mMapParams = (MapParams *) FindDataFileEntry(&dataFile, "mapparam");
    MapTerrainRecord *attrRows = (MapTerrainRecord *) FindDataFileEntry(&dataFile, "attrparam");
    MapTerrainRecord *attrRowsEnd = (MapTerrainRecord *) FindDataFileEntry(&dataFile, "attrparamend");
    s32 rowCount = attrRowsEnd - attrRows;
    MapTerrainRecord *defaultRow = attrRows;
    s32 i;
    s32 k;
    for (k = 0; k < rowCount; k++) {
        if (attrRows[k].mTerrainBit <= 1) {
            defaultRow = &attrRows[k];
            break;
        }
    }
    // Each terrain bit takes its own row, or the default row when the table has none.
    for (i = 0; i < 32; i++) {
        u32 terrainBit = 1 << i;
        s32 j;
        mAttrParams[i] = *defaultRow;
        for (j = 0; j < rowCount; j++) {
            if (terrainBit == attrRows[j].mTerrainBit) {
                mAttrParams[i] = attrRows[j];
                break;
            }
        }
    }
    u8 *sectionStart = FindDataFileEntry(&dataFile, "mapeventlist");
    u8 *sectionEnd = FindDataFileEntry(&dataFile, "mapeventlistend");
    if (sectionStart != NULL && sectionEnd != NULL) {
        mEvents = (MapEvent *) sectionStart;
        mEventCount = (sectionEnd - sectionStart) / 0x58;
    } else {
        mEvents = NULL;
        mEventCount = 0;
    }
    sectionStart = FindDataFileEntry(&dataFile, "yakumsg");
    sectionEnd = FindDataFileEntry(&dataFile, "yakumsgend");
    if (sectionStart != NULL && sectionEnd != NULL) {
        mYakumonoMessages = (YakumonoMessage *) sectionStart;
        mYakumonoMessageCount = (sectionEnd - sectionStart) / 0x3c;
    } else {
        mYakumonoMessages = NULL;
        mYakumonoMessageCount = 0;
    }
    mMapEnvs = (MapEnvEntry *) FindDataFileEntry(&dataFile, "mapenv");
    if (IsFileOpen(&compressibleFile)) {
        FS_CloseFile(&compressibleFile);
    }
    mCurrentMap = NULL;
    mViewMap = NULL;
    mMainCamera = NULL;
    for (i = 0; i < 4; i++) {
        mMaps[i] = 0;
    }
}

MapMgr::~MapMgr() {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mMaps[i] != 0) {
            delete mMaps[i];
        }
    }
    FreeBlock(mMapCsv);
    gMapMgr = 0;
}

// Updates the loaded maps and their cameras, volume and characters for a frame.
void MapMgr::UpdateMaps(s32 updateFlags) {
    u8 isInView[4];
    s32 zero = 0;
    s32 i;
    s32 j;
    s32 index;
    // A map is in view when any camera looks at a point inside it.
    for (i = 0; i < 4; i++) {
        if (mMaps[i] != 0) {
            isInView[i] = zero;
            for (j = 0; j < 5; j++) {
                if (mCameras[j].mEnabled != 0) {
                    Vec3 lookAt = GetCameraLookAt(&mCameras[j]);
                    if (mMaps[i]->ContainsPoint(&lookAt) != FALSE) {
                        isInView[i] = 1;
                        break;
                    }
                }
            }
        }
    }
    if (mMainCamera != NULL) {
        if ((updateFlags & MAP_UPDATE_OBJECTS) != 0) {
            for (index = 0; index < 4; index++) {
                if (mMaps[index] != 0) {
                    if (isInView[index] != 0) {
                        mMaps[index]->SetLookAt(GetCameraLookAtInMap(mMainCamera, mMaps[index]));
                    } else {
                        mMaps[index]->SetLookAt(GetCameraLookAt(mMainCamera));
                    }
                    // Maps of one update mode rest while they are out of view.
                    if (isInView[index] != 0 || mMaps[index]->mUpdateMode != MAP_UPDATE_MODE_IN_VIEW) {
                        mCurrentMap = mMaps[index];
                        if (mCurrentMap->BindFgmList() != FALSE) {
                            mCurrentMap->UpdateAll();
                            mCurrentMap->UnbindFgmList();
                        }
                        mCurrentMap = NULL;
                    }
                }
            }
        }
        for (index = 0; index < 5; index++) {
            if (mCameras[index].mEnabled != 0) {
                mCameras[index].AdvanceLookAt();
            }
        }
        if (gModeMgr->mPauseTimer == 0 && (updateFlags & MAP_UPDATE_ANIMS) != 0) {
            for (index = 0; index < 4; index++) {
                if (mMaps[index] != 0) {
                    if (isInView[index] != 0 || mMaps[index]->mUpdateMode != MAP_UPDATE_MODE_IN_VIEW) {
                        mCurrentMap = mMaps[index];
                        if (mCurrentMap->BindFgmList() != FALSE) {
                            mCurrentMap->Animate();
                            mCurrentMap->UnbindFgmList();
                        }
                        mCurrentMap = NULL;
                    }
                }
            }
        }
        for (index = 0; index < 4; index++) {
            if (mMaps[index] != 0) {
                mCurrentMap = mMaps[index];
                if (mCurrentMap->BindFgmList() != FALSE) {
                    mCurrentMap->UpdateFgmVolume();
                    mCurrentMap->UnbindFgmList();
                }
                mCurrentMap = NULL;
            }
        }
    }
    UpdateCharacters(&mCharacterMgr, mCameras, 5);
}

void MapMgr::UpdateAndAnimateMaps() {
    UpdateMaps(MAP_UPDATE_OBJECTS | MAP_UPDATE_ANIMS);
}

void MapMgr::AnimateMapsOnly() {
    UpdateMaps(MAP_UPDATE_ANIMS);
}

void MapMgr::UpdateMapCamerasAndVolume() {
    UpdateMaps(0);
}

static inline Map *FindLoadedMapAtPosition(MapMgr *mapMgr, Vec3 *position) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

void MapMgr::DrawViewMap() {
    mViewMap = NULL;
    if (mMainCamera != NULL) {
        Vec3 lookAt = GetCameraLookAt(mMainCamera);
        mViewMap = FindLoadedMapAtPosition(this, &lookAt);
        if (mViewMap != NULL) {
            if (mViewMap->BindFgmList() != FALSE) {
                Vec3 lookAtInMap = GetCameraLookAtInMap(mMainCamera, mViewMap);
                mViewMap->SetLookAt(lookAtInMap);
                mViewMap->DrawAll(mMainCamera);
                mViewMap->UnbindFgmList();
            }
        }
    }
    if (mViewMap != NULL) {
        ModeMgr *modeMgr = gModeMgr;
        modeMgr->SetMapVolumeLimit(mViewMap->GetFgmVolume());
    } else {
        gModeMgr->SetMapVolumeLimit(0x7f);
    }
}

MapCamera *MapMgr::AllocCamera(s32 partyIndex) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (mCameras[i].mEnabled == 0) {
            MapCamera *camera = &mCameras[i];
            camera->FollowParty(partyIndex, 0);
            mCameras[i].mEnabled = 1;
            return camera;
        }
    }
    return NULL;
}

void MapMgr::FreeCamera(MapCamera *camera) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (&mCameras[i] == camera) {
            mCameras[i].mEnabled = 0;
            break;
        }
    }
    if (mMainCamera == camera) {
        mMainCamera = NULL;
    }
}

// The first grid position where a map of this size overlaps no loaded map, else the grid's start.
Vec3 MapMgr::FindFreeMapOrigin(Vec3 *size) {
    s32 startX = 0;
    s32 firstMapIndex = 0;
    Vec3 origin;
    s32 halfWidth = size->x >> 1;
    s32 halfDepth = size->z >> 1;
    for (s32 originZ = 0; originZ < 0x200000; originZ += 0x20000) {
        s32 x;
        for (x = startX; x < 0x200000; x += 0x20000) {
            s32 centerX = x + halfWidth;
            s32 i;
            for (i = firstMapIndex; i < 4; i++) {
                if (mMaps[i] != 0) {
                    Vec3 otherOrigin = mMaps[i]->mOrigin;
                    Vec3 otherSize = mMaps[i]->mSize;
                    s32 distanceZ;
                    s32 distanceX;
                    s32 minDistanceX = (size->x + otherSize.x) >> 1;
                    distanceX = centerX - (otherOrigin.x + (otherSize.x >> 1));
                    distanceZ = originZ + halfDepth - (otherOrigin.z + (otherSize.z >> 1));
                    s32 minDistanceZ = (*(const s32 *) &size->z + otherSize.z) >> 1;
                    if (distanceX < 0) {
                        distanceX = -distanceX;
                    }
                    if (distanceX < minDistanceX) {
                        if (distanceZ < 0) {
                            distanceZ = -distanceZ;
                        }
                        if (distanceZ < minDistanceZ) {
                            break;
                        }
                    }
                }
            }
            if (i == 4) {
                origin.x = x;
                origin.y = 0;
                origin.z = originZ;
                return origin;
            }
        }
    }
    origin.z = 0;
    origin.y = 0;
    origin.x = 0;
    return origin;
}

void MapMgr::SpawnMapPartyCharacter(s32 playerIndex, s32 index, Map *map) {
    SpawnPartyCharacter(&gGameData->mParties[playerIndex], index, map);
}

void MapMgr::SpawnMapPartyCharacters(s32 playerIndex, Map *map, BOOL leaderOnly) {
    u32 i;
    if (leaderOnly != 0) {
        SpawnMapPartyCharacter(playerIndex, 0, map);
    } else {
        s32 partyOffset = playerIndex * 0x1340;
        for (i = 0; i < ((Party *) ((u8 *) gGameData->mParties + partyOffset))->mMemberCount; i++) {
            SpawnMapPartyCharacter(playerIndex, i, map);
        }
    }
}

void MapMgr::ReleaseMapPartyCharacter(s32 playerIndex, u32 index) {
    ReleasePartyCharacter(&gGameData->mParties[playerIndex], index);
}

void MapMgr::ReleaseMapPartyCharacters(s32 playerIndex) {
    u32 i;
    s32 partyOffset = playerIndex * 0x1340;
    for (i = 0; i < ((Party *) ((u8 *) gGameData->mParties + partyOffset))->mMemberCount; i++) {
        ReleaseMapPartyCharacter(playerIndex, i);
    }
}

static inline Map *FindLoadedMapById(MapMgr *mapMgr, s32 mapId) {
    int i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map && mapId == map->mMapId) {
            return map;
        }
    }
    return NULL;
}

// Gives a mission point's world position, or zero without mission data or when its map is not loaded.
Vec3 GetMapMgrPointPosition(MapMgr *mapMgr, u32 pointId) {
    Vec3 position;
    SetVec(&position, 0, 0, 0);
    MissionDataView *loadedData = gMissionData->mLoadedData;
    MissionPoint *points = loadedData ? loadedData->mPointList : 0;
    if (points) {
        Map *map;
        map = FindLoadedMapById(gMapMgr, points[pointId].mMapId);
        if (map) {
            Vec3 originCopy;
            Vec3 origin = map->mOrigin;
            originCopy.x = origin.x;
            originCopy.y = origin.y;
            originCopy.z = origin.z;
            CopyVec(&position, &originCopy);
            position.x += points[pointId].mX << 9;
            position.z += points[pointId].mZ << 9;
        }
    }
    return position;
}

// Load parameters for a capture map, picked by the ground at the position when one is given.
MapCreateParams MakeCaptureMapParams(s16 playerIndex, Map *map, Vec3 *pos) {
    MapCreateParams params;
    params.mMapId = MAP_CGRASS_DEFAULT;
    if (pos != NULL) {
        params.mMapId = GetMapTerrainCaptureMapId(map, GetMapTerrainAt(pos));
    }
    s32 isIcon19Allowed = 1;
    s32 addsTargets = 0;
    params.mUpdateMode = MAP_UPDATE_MODE_ALWAYS;
    params.mReusesLoadedMap = 0;
    params.mIsFreeMode = 0;
    u8 isCompe = map->mIsCompe;
    params.mIsCompe = isCompe;
    params.mUsesSmallEffectStore = 1;
    params.mTime = 0;
    params.mTimeCountsUp = 0;
    params.mTimePenaltyEnabled = 0;
    params.mScoringEnabled = 0;
    params.mNeedsAllAtOnce = 0;
    params.mStartsDarkTinted = map->mDarkTintActive;
    params.mStartsGrayTinted = map->mGrayTintOn;
    if (isCompe != 0) {
        isIcon19Allowed = 0;
    }
    if (isIcon19Allowed != 0) {
        s32 usesRide4;
        if (map->mParams != 0) {
            usesRide4 = map->mParams->mUseRide4 != 0;
        } else {
            usesRide4 = 0;
        }
        if (usesRide4 == 0) {
            addsTargets = 1;
        }
    }
    params.mAddsTargetsToLineup = addsTargets;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mPlayerIndex = playerIndex;
    params.mIcon18Allowed = 1;
    params.mIcon19Allowed = isIcon19Allowed;
    params.mExperienceEnabled = 1;
    params.mEndCheckDisabled = 0;
    params.mClearMessageId = 0;
    params.mIsReleaseMap = 0;
    params.mCountsLoopStat = 1;
    return params;
}

void ForceMapSpawns(MapMgr *mapMgr) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map != NULL && map->mSpawnMgr != NULL) {
            UpdateSpawnSlots(map->mSpawnMgr, map, TRUE);
        }
    }
}

BOOL AreMapsInSameGroup(MapMgr *mapMgr, s32 firstMapId, s32 secondMapId) {
    if ((u32) (gMissionState->mMissionId - 0x101f) <= 7) {
        return TRUE;
    }
    return mapMgr->mMapParams[firstMapId].mMapGroup == mapMgr->mMapParams[secondMapId].mMapGroup;
}

void SaveMapRandomValue(MapMgr *mapMgr, SaveData *saveData) {
    saveData->mMapRandomValue = mapMgr->mRandom.mValue;
}

Map *LoadFieldMap(MapMgr *mapMgr, MapLoadParams *params, SaveData *reloadState) {
    s32 i;
    if (params->mReusesLoadedMap != 0) {
        for (i = 0; i < 4; i++) {
            Map *map = mapMgr->mMaps[i];
            if (map != NULL) {
                EnumInt mapId = (EnumInt) map->mMapId;
                if (params->mMapId == mapId) {
                    map->mRefCount++;
                    return mapMgr->mMaps[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == 0) {
            mapMgr->mMaps[i] = new Map(params, reloadState, 0x1c, 10, 0x7000);
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

Map *LoadCaptureMap(MapMgr *mapMgr, MapCreateParams *params) {
    s32 i;
    if (params->mReusesLoadedMap != 0) {
        for (i = 0; i < 4; i++) {
            Map *map = mapMgr->mMaps[i];
            if (map != NULL) {
                EnumInt mapId = (EnumInt) map->mMapId;
                if (params->mMapId == mapId) {
                    map->mRefCount++;
                    return mapMgr->mMaps[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == 0) {
            mapMgr->mMaps[i] = new MapSnatch(params);
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

void ReleaseLoadedMap(MapMgr *mapMgr, Map *map) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] == map) {
            Map *slotMap = mapMgr->mMaps[i];
            slotMap->mRefCount--;
            if (slotMap->mRefCount == 0) {
                mapMgr->mMaps[i] = 0;
                delete map;
            }
            break;
        }
    }
}

s32 GetMapSoundSeqId(MapMgr *mapMgr, s32 missionId, Map *map) {
    if (map != NULL && map->mIsCompe != 0) {
        return SOUND_SEQ_ID(GROUP_RANGER_TEST, SEQ_RANGER_TEST);
    }
    return mapMgr->mMapParams[missionId].mSoundSeqId;
}

void Map::SetLookAtInMap(Vec3 *lookAtInMap) {
    mLookAtInMap = *lookAtInMap;
    VEC_Add(&mLookAtInMap, &mOrigin, &mLookAt);
}

Vec3 *Map::GetLookAt() {
    return &mLookAt;
}

void Map::SetLookAt(const Vec3 &lookAt) {
    mLookAt = lookAt;
    VEC_Subtract(&mLookAt, &mOrigin, &mLookAtInMap);
}

BOOL Map::TryMapFollowWithCamera(MapCamera *camera, s32 frames) {
    if (mSpecial == NULL) {
        return FALSE;
    }
    return mSpecial->TryFollowWithCamera(camera, frames);
}

BOOL MapSnatch::IsMapIcon12Locked() {
    return mIcon12Unlocked == 0;
}

BOOL MapSnatch::IsMapIcon18Locked() {
    return mIcon18Unlocked == 0;
}

BOOL MapSnatch::IsMapIcon19Locked() {
    return mIcon19Unlocked == 0;
}

void MapSnatch::RemoveMapLineCharacters() {
    RemoveAllLineCharacters(mCaptureLine);
}

void MapSnatch::SetLineTypeTimerEnabled(BOOL enabled) {
    mCaptureLine->mTypeTimerEnabled = enabled;
}

Character *MapSnatch::GetTarget(s32 targetIndex) {
    if (IsCharacterHandleValid(&mTargets[targetIndex])) {
        return mTargets[targetIndex].mCharacter.mCharacter;
    }
    return NULL;
}

PokemonList *MapSnatch::GetLineupList() {
    return &mLineupList;
}

s64 MapSnatch::GetTotalLineLength() {
    return mCaptureLine->mTotalLength;
}

void MapSnatch::SetScoringEnabled(BOOL enabled) {
    mScoringEnabled = enabled;
}

void MapSnatch::SetTimePenaltyEnabled(BOOL enabled) {
    mTimePenaltyEnabled = enabled;
}

s32 MapSnatch::GetCaptureCount() {
    return mCaptureCount;
}

void MapSnatch::SetMapIcon18Allowed(BOOL allowed) {
    mIcon18Forbidden = allowed == 0;
}

void MapSnatch::RequestLineupToggle() {
    mLineupToggleRequested = 1;
}

void MapSnatch::SetCaptureLineEnabled(BOOL enabled) {
    mCaptureLineEnabled = enabled;
}

BOOL MapSnatch::IsTimeUp() {
    if (HasTimeLimit()) {
        if (GetTimeRemaining() == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void MapSnatch::SetTimeLimit(s32 frames) {
    mClock = frames;
    mTimeLimit = mClock;
}

u32 MapSnatch::GetTimeRemaining() {
    if (HasTimeLimit()) {
        if (mTimeCountsUp == 0) {
            return mClock;
        }
    }
    return 0x14996ff;
}

s32 MapSnatch::GetClockFrames() {
    return mClock;
}

s32 MapSnatch::GetTimeLimit() {
    if (HasTimeLimit()) {
        return mTimeLimit;
    }
    return 0;
}

void MapSnatch::SetTimeCountsUp(BOOL countsUp) {
    mTimeCountsUp = countsUp;
}

void MapSnatch::SetTimerEnabled(BOOL enabled) {
    mTimerEnabled = enabled;
}

BOOL MapSnatch::HasTimeLimit() {
    return mTimeLimit != -1;
}

Vec3 *MapSnatch::GetHomeLookAt() {
    return &mHomeLookAt;
}

BOOL Map::RecordCapture(Pokemon *pokemon) {
    return FALSE;
}
s32 Map::GetCaptureRecords(MapCaptureRecord **records) {
    return 0;
}
void Map::RemoveMapLineCharacters() {}
BOOL Map::IsCapturePlaying() {
    return FALSE;
}
BOOL Map::IsTimerRunning() {
    return FALSE;
}
void Map::SetLineTypeTimerEnabled(BOOL enabled) {}
s32 Map::GetReleaseCount() {
    return 0;
}
BOOL Map::IsReleaseSelectionDone() {
    return TRUE;
}
void Map::StartReleaseSelection() {}
void Map::SetPickMessageHidden(BOOL hidden) {}
Character *Map::GetTarget(s32 targetIndex) {
    return NULL;
}
s64 Map::GetTotalLineLength() {
    return 0;
}
BOOL Map::IsTelopEndActive() {
    return FALSE;
}
void Map::RequestTelopEnd(s16 telopId) {}
BOOL Map::IsShakeEventActive() {
    return FALSE;
}
void Map::RequestShakeEvent() {}
s32 Map::GetCaptureCount() {
    return 0;
}
s32 Map::GetMaxCapturedAtOnce() {
    return 0;
}
BOOL Map::IsMapIcon12Locked() {
    return FALSE;
}
void Map::SetMapIcon12Locked(BOOL locked) {}
BOOL Map::IsMapIcon18Locked() {
    return FALSE;
}
void Map::SetMapIcon18Locked(BOOL locked) {}
BOOL Map::IsMapIcon19Locked() {
    return FALSE;
}
void Map::SetMapIcon19Locked(BOOL locked) {}
void Map::SetLineNeedsAllAtOnce(BOOL needsAllAtOnce) {}
void Map::SetScoringEnabled(BOOL enabled) {}
void Map::SetTimePenaltyEnabled(BOOL enabled) {}
void Map::SetLineLengthLimit(s32 lengthLimit) {}
void Map::SetMapIcon18Allowed(BOOL allowed) {}
void Map::StartSlowMotion() {}
void Map::AddCaptureSpawns(MapCreateParams *params) {}
s32 Map::CountTargets() {
    return 0;
}
s32 Map::CountPendingScores() {
    return 0;
}
s32 Map::CountLineupPokemon() {
    return 0;
}
BOOL Map::IsCaptureFinished() {
    return FALSE;
}
void Map::StopCapture() {}
void Map::SetCaptureLineEnabled(BOOL enabled) {}
void Map::StartCapture() {}
BOOL Map::IsTimeUp() {
    return FALSE;
}
void Map::SetTimeLimit(s32 frames) {}
s32 Map::GetClockFrames() {
    return 0;
}
s32 Map::GetTimeLimit() {
    return 0;
}
void Map::SetTimeCountsUp(BOOL countsUp) {}
void Map::SetTimerEnabled(BOOL enabled) {}
BOOL Map::HasTimeLimit() {
    return FALSE;
}
BOOL Map::AreAllPokemonCaptured() {
    return FALSE;
}
BOOL Map::IsOnlyAssistActiveOnMap() {
    return FALSE;
}
void Map::RequestLineupToggle() {}
s32 Map::PickPokemon(Character *pokemon) {
    return 0;
}
void Map::DeleteAllTargets() {}
void Map::DeleteTargetsOfSpecies(s32 species) {}

Vec3 *Map::GetHomeLookAt() {
    return GetLookAt();
}

PokemonList *Map::GetLineupList() {
    return NULL;
}
