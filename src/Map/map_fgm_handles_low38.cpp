#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Sprite/billboard.h"
#include "Player/player.h"
#include "Runtime/memory_clear.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data_table.h"
#include "Map/map_point_spawns.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Save/game_data.h"
#include "Map/spawn_slot.h"
#include "Yakumono/yakumono.h"
#include "Capture/capture_line_fgm.h"
#include "Character/character_handle.h"
#include "Map/map.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Mission/mission_state.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Menu/menu_screens.h"
#include "Sound/fgm_handle.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_talk.h"
#include "Item/item.h"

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
