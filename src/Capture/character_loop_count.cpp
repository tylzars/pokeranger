#include "Capture/character_loop_count.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_handle_set.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

#pragma thumb off

// Counts a loop around a Pokemon, with its number, sound and effects, and captures it when due.
void AddCharacterLoop(CaptureLine *line, BOOL isDrawnLoop, Pokemon *character, s32 *loopFgm, s32 loopCharacterCount) {
    s32 slot;
    s32 ignored;
    s32 i;
    s32 j;
    Character *cleared = 0;
    LineCharacter *entry;
    LineCharacter *freeEntry;
    s32 value;
    Character *current;
    // Looping several at once changes the number's colour.
    if (loopCharacterCount > 1) {
        line->mNumberMgr.mMarkedColor = 0x3e0;
    } else {
        line->mNumberMgr.mMarkedColor = 0x25f;
    }
    if (character->ShouldShowCaptureNumber() != FALSE) {
        if (line->mType == LINE_TYPE_KAKUTOU && character->GetCapturePercent() < 100) {
            line->mNumberMgr.mColor = 0x51df;
        } else {
            line->mNumberMgr.mColor = 0x7dc0;
        }
        ShowCaptureNumber(&line->mNumberMgr, character);
    }
    // Find its entry, or take a free one of the ten.
    slot = -1;
    ignored = character->IgnoresLoops();
    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != FALSE) {
            current = entry->mCharacter.GetCharacter();
            if (character == current) {
                if (ignored == 0) {
                    line->mLoopedCharacters[i].mLoopCountOrTimer++;
                }
                slot = i;
                break;
            }
        }
    }
    if (slot < 0) {
        for (j = 0; j < 10; j++) {
            freeEntry = &line->mLoopedCharacters[j];
            if (IsCharacterHandleValid(freeEntry) == FALSE) {
                SetCharacterHandle(&freeEntry->mCharacter, character);
                if (ignored == 0) {
                    line->mLoopedCharacters[j].mLoopCountOrTimer = 1;
                } else {
                    line->mLoopedCharacters[j].mLoopCountOrTimer = 0;
                }
                slot = j;
                break;
            }
        }
    }
    if (slot >= 0) {
        character->SetCaptureCount(line->mLoopedCharacters[slot].mLoopCountOrTimer, loopCharacterCount);
        if (isDrawnLoop != 0) {
            character->CountDrawnLoop();
        }
        if (character->GetCapturePercent() >= 100) {
            character->SpawnCaptureFullEffect();
        }
        if (isDrawnLoop != 0) {
            SpawnLoopEffects(line, character);
        }
        value = character->mCaptureCount - 1;
        if (value < 99) {
            s32 needed = character->GetRecordCaptureCountNeeded();
            if (needed > 0) {
                needed--;
            }
            value = GetLoopFgm(line, value, needed);
        } else {
            // A hundred loops capture it outright.
            character->SetCaptureRoll(0);
            character->mCaptureOrder = slot + 1;
            ShowCaptureOk(&line->mNumberMgr, character);
            character->mJointCaptureCount = 1;
            Map *map = gMapMgr->mCurrentMap;
            map->AddCapture(character, 1);
            SetCharacterHandle(&line->mLoopedCharacters[slot].mCharacter, cleared);
            value = SE_KAKOMI06;
        }
        if (*loopFgm < value) {
            *loopFgm = value;
        }
    }
    if (character->IsCapturedInstantly() != FALSE) {
        LineCharacter *loopedEntry = &line->mLoopedCharacters[slot];
        if (IsCharacterHandleValid(loopedEntry) != FALSE) {
            character->mCaptureOrder = slot + 1;
            SetCharacterHandle(&loopedEntry->mCharacter, cleared);
            if (*loopFgm < SE_KAKOMI06) {
                *loopFgm = SE_KAKOMI06;
            }
        }
    }
}

s32 GetLoopFgm(CaptureLine *line, s32 loopIndex, s32 neededIndex) {
    s32 remaining = neededIndex - loopIndex;
    if (remaining >= 5) {
        return SE_KAKOMI01;
    }
    if (neededIndex >= 6) {
        if (remaining >= 0) {
            return SE_KAKOMI06 - remaining;
        }
        return SE_KAKOMI01 + (-1 - remaining) % 5;
    }
    if (loopIndex == neededIndex) {
        return SE_KAKOMI06;
    }
    if (loopIndex >= 6) {
        loopIndex = (loopIndex - 1) % 5;
    }
    return SE_KAKOMI01 + loopIndex;
}

// The count drops on each expiry even if its Pokemon can take no loop then; the handle goes at zero.
void UpdateRepeatLoops(CaptureLine *line) {
    s32 looped = 0;
    s32 i;
    Character *cleared = 0;
    BOOL isDrawnLoop = FALSE;
    s32 one = 1;
    s32 loopFgm = -1;
    u8 *entry;
    u8 *timer;
    LineCharacter *handle;
    for (i = 0; i < 10; i++) {
        s32 offset = i * 12;
        handle = &line->mRepeatLoopCharacters[i];
        if (IsCharacterHandleValid(handle) != FALSE) {
            entry = (u8 *) line + offset;
            timer = entry + 0x4d38;
            if (entry[0x4d38] != 0) {
                *timer = entry[0x4d38] - 1;
                if (*timer == 0) {
                    Pokemon *character;
                    character = handle->mCharacter.GetPokemon();
                    if ((character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                        (character->mFlags & COLLISION_FLAG_ENABLED) != 0 && character->mCaptureStarted == 0 &&
                        character->IsCapturableNow() != FALSE) {
                        AddCharacterLoop(line, isDrawnLoop, character, &loopFgm, entry[0x4d3a]);
                        looped = one;
                    }
                    entry[0x4d39]--;
                    if (entry[0x4d39] != 0) {
                        *timer = 15;
                    } else {
                        SetCharacterHandle(&handle->mCharacter, cleared);
                    }
                }
            }
        }
    }
    if (looped != 0) {
        line->mFgmHandles[1].Play(loopFgm);
    }
}

void AddRepeatLoops(CaptureLine *line, Pokemon *character, s32 loopCharacterCount) {
    s32 i;
    for (i = 0; i < 10; i++) {
        LineCharacter *entry = &line->mRepeatLoopCharacters[i];
        if (IsCharacterHandleValid(entry) == FALSE) {
            EnumInt type = (EnumInt) character->mRecord->mTypeIndex;
            u8 *typeLines = gPokemonDataTable->mTypeLines;
            s32 totalLoops = (typeLines + type)[20];
            s32 hitRate = character->GetHitRate(LINE_TYPE_KAKUTOU);
            if (totalLoops >= 2 && hitRate >= 100) {
                SetCharacterHandle(&entry->mCharacter, character);
                line->mRepeatLoopCharacters[i].mLoopCountOrTimer = 15;
                line->mRepeatLoopCharacters[i].mRepeatsRemaining = totalLoops - 1;
                line->mRepeatLoopCharacters[i].mLoopCharacterCount = loopCharacterCount;
            }
            break;
        }
    }
}
