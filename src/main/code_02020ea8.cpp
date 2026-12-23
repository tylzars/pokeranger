#include "main/code_02020ea8.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02047210.h"

#pragma thumb off

void AddCharacterLoop(CaptureLine *line, s32 isDrawnLoop, Pokemon *character, s32 *loopFgm, s32 loopCharacterCount) {
    s32 slot;
    s32 ignored;
    s32 i;
    s32 j;
    s32 noCharacter = 0;
    Unk02003260A *cleared = 0;
    LineCharacter *entry;
    LineCharacter *freeEntry;
    s32 value;
    if (loopCharacterCount > 1) {
        line->mNumberMgr.mMarkedColor = 0x3e0;
    } else {
        line->mNumberMgr.mMarkedColor = 0x25f;
    }
    if (character->func_02043e38() != 0) {
        if (line->mType == 1 && character->GetCapturePercent() < 100) {
            line->mNumberMgr.mColor = 0x51df;
        } else {
            line->mNumberMgr.mColor = 0x7dc0;
        }
        ShowCaptureNumber(&line->mNumberMgr, character);
    }
    slot = -1;
    ignored = character->IgnoresLoops();
    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != 0) {
            if (IsCharacterHandleValid(entry) != 0) {
                value = (s32) entry->mCharacter.mCharacter;
            } else {
                value = noCharacter;
            }
            if ((s32) character == value) {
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
            if (IsCharacterHandleValid(freeEntry) == 0) {
                SetCharacterHandle(&freeEntry->mCharacter, (Unk02003260A *) character);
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
            character->SetCaptureRoll(0);
            character->mCaptureOrder = slot + 1;
            ShowCaptureOk(&line->mNumberMgr, character);
            character->mJointCaptureCount = 1;
            Map *map = gMapMgr->mCurrentMap;
            map->AddCapture((Unk02003260A *) character, 1);
            SetCharacterHandle(&line->mLoopedCharacters[slot].mCharacter, cleared);
            value = 53;
        }
        if (*loopFgm < value) {
            *loopFgm = value;
        }
    }
    if (character->IsCapturedInstantly() != 0) {
        LineCharacter *loopedEntry = &line->mLoopedCharacters[slot];
        if (IsCharacterHandleValid(loopedEntry) != 0) {
            character->mCaptureOrder = slot + 1;
            SetCharacterHandle(&loopedEntry->mCharacter, cleared);
            if (*loopFgm < 53) {
                *loopFgm = 53;
            }
        }
    }
}

s32 GetLoopFgm(CaptureLine *line, s32 loopIndex, s32 neededIndex) {
    s32 remaining = neededIndex - loopIndex;
    if (remaining >= 5) {
        return 48;
    }
    if (neededIndex >= 6) {
        if (remaining >= 0) {
            return 53 - remaining;
        }
        return 48 + (-1 - remaining) % 5;
    }
    if (loopIndex == neededIndex) {
        return 53;
    }
    if (loopIndex >= 6) {
        loopIndex = (loopIndex - 1) % 5;
    }
    return 48 + loopIndex;
}

void UpdateRepeatLoops(CaptureLine *line) {
    s32 looped = 0;
    s32 i;
    s32 noCharacter = 0;
    Unk02003260A *cleared = 0;
    s32 isDrawnLoop = 0;
    s32 one = 1;
    s32 loopFgm = -1;
    u8 *entry;
    u8 *timer;
    LineCharacter *handle;
    for (i = 0; i < 10; i++) {
        s32 offset = i * 12;
        handle = &line->mRepeatLoopCharacters[i];
        if (IsCharacterHandleValid(handle) != 0) {
            entry = (u8 *) line + offset;
            timer = entry + 0x4d38;
            if (entry[0x4d38] != 0) {
                *timer = entry[0x4d38] - 1;
                if (*timer == 0) {
                    Pokemon *character;
                    if (IsCharacterHandleValid(handle) != 0) {
                        character = (Pokemon *) handle->mCharacter.mCharacter;
                    } else {
                        character = (Pokemon *) noCharacter;
                    }
                    if ((character->mCharacterFlags & 16) != 0 && (character->mFlags & COLLISION_FLAG_ENABLED) != 0 &&
                        character->mCaptureStarted == 0 && character->IsCapturableNow() != 0) {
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
        if (IsCharacterHandleValid(entry) == 0) {
            enum Unk02020ea8A { Unk02020ea8A_0 };
            Unk02020ea8A type = (Unk02020ea8A) character->mRecord->mTypeIndex;
            u8 *typeLines = gPokemonDataTable->mTypeLines;
            s32 totalLoops = (typeLines + type)[20];
            s32 hitRate = character->GetHitRate(1);
            if (totalLoops >= 2 && hitRate >= 100) {
                SetCharacterHandle(&entry->mCharacter, (Unk02003260A *) character);
                line->mRepeatLoopCharacters[i].mLoopCountOrTimer = 15;
                line->mRepeatLoopCharacters[i].mRepeatsRemaining = totalLoops - 1;
                line->mRepeatLoopCharacters[i].mLoopCharacterCount = loopCharacterCount;
            }
            break;
        }
    }
}
