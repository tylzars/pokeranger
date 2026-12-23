#include "main/code_020a6d18.h"
#include "main/code_020a8684.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020148d4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02001650.h"
#include "main/code_02047210.h"
#include "main/code_0206fd84.h"
#include "main/code_02007818.h"
#include "main/code_02003260G.h"
#include "main/code_02048acc.h"
#include "main/code_0201dba4.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_0209abc0.h"
#include "main/code_020a604c.h"
#include "main/code_0203f27c.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a7828.h"

#pragma thumb on

void StartTrial(Trial *trial) {
    TrialCommand *command = trial->mCommands;
    while (command->mKind != TRIAL_COMMAND_ACTION) {
        if (command->mKind == TRIAL_COMMAND_MAP) {
            break;
        }
        command++;
    }
    if (command->mVariant == TRIAL_MAP_FIELD) {
        if (gModeMgr->IsSoundGroupLoadedBelowKind3(GROUP_FIELD_FGM) == FALSE) {
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
        }
        SkipTrialMapSetup(trial);
    } else if (command->mVariant == TRIAL_MAP_CAPTURE) {
        if (gModeMgr->IsSoundGroupLoadedBelowKind3(GROUP_CAPTURE_FGM) == FALSE) {
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_CAPTURE_FGM);
        }
        SetupTrialMap(trial);
    }
}

void ResetTrial(Trial *trial) {
    if (trial->mMap != NULL) {
        ReleaseLoadedMap(gMapMgr, trial->mMap);
        trial->mMap = NULL;
    }
    trial->mNextCommand = trial->mCommands;
    trial->mUseTimer = FALSE;
    trial->mTimeCountsUp = FALSE;
    trial->mUseHp = FALSE;
    trial->mIcon19Allowed = FALSE;
    trial->mSucceeded = FALSE;
    trial->mFailed = FALSE;
    trial->mEndRequested = FALSE;
    trial->mStartPending = FALSE;
    trial->mStartEffectArg = 0;
    trial->mStartTimer = 0;
    trial->mHoldTimer = 0;
    trial->mHeld = FALSE;
    trial->mCommandTimer = 0;
}

s32 PickGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count) {
    u8 taken[32];
    s32 i;
    s32 j;
    s32 roll;
    s32 pickIndex;
    s32 weightLeft;
    if (count >= group->mEntryCount) {
        // when every entry is asked for, take them all and draw the rest
        for (i = 0; i < group->mEntryCount; i++) {
            picks[i].mSpecies = group->mEntries[i].mSpecies;
            picks[i].mScore = group->mEntries[i].mScore;
            picks[i].mTimeBonusSeconds = group->mEntries[i].mTimeBonusSeconds;
        }
        PickGroupEntries(trial, group, picks + group->mEntryCount, count - group->mEntryCount);
    } else {
        for (i = 0; i < 32; i++) {
            taken[i] = 0;
        }
        weightLeft = group->mTotalWeight;
        for (pickIndex = 0; pickIndex < count; pickIndex++) {
            TrialGroupEntry *entries;
            roll = RandomBelow(&trial->mRandom, weightLeft);
            entries = group->mEntries;
            for (j = 0; roll > 0; j++) {
                if (taken[j] == 0) {
                    roll -= entries[j].mWeight;
                    if (roll <= 0) {
                        break;
                    }
                }
            }
            picks[pickIndex].mSpecies = entries[j].mSpecies;
            picks[pickIndex].mScore = entries[j].mScore;
            picks[pickIndex].mTimeBonusSeconds = entries[j].mTimeBonusSeconds;
            taken[j] = TRUE;
            weightLeft -= entries[j].mWeight;
        }
    }
    return count;
}

// Picks entries of a group by weight, without a repeat until another group is asked for.
s32 PickUnusedGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count) {
    s32 unused[16];
    TrialGroupEntry *entries;
    s32 countOrRoll;
    s32 i;
    s32 j;
    s32 weightSum;
    s32 entryCount;
    s32 flagIndex;
    if (trial->mLastPickGroup != group) {
        trial->mLastPickGroup = group;
        for (flagIndex = 0; flagIndex < 16; flagIndex++) {
            trial->mUsedEntries[flagIndex] = FALSE;
        }
    }
    entries = group->mEntries;
    countOrRoll = 0;
    weightSum = 0;
    i = 0;
    entryCount = group->mEntryCount;
    for (; i < entryCount; i++) {
        if (trial->mUsedEntries[i] == 0) {
            unused[countOrRoll] = i;
            weightSum += entries[i].mWeight;
            countOrRoll++;
        }
    }

    if (count > countOrRoll) {
        count = countOrRoll;
    }
    // When the whole group is asked for, all its entries are simply taken.
    if (count >= entryCount) {
        count = 0;
        for (j = 0; j < group->mEntryCount; j++) {
            if (trial->mUsedEntries[unused[j]] == 0) {
                trial->mUsedEntries[unused[j]] = TRUE;
                picks[count].mSpecies = entries[j].mSpecies;
                picks[count].mScore = entries[j].mScore;
                picks[count].mTimeBonusSeconds = entries[j].mTimeBonusSeconds;
                count++;
            }
        }

    } else {
        for (i = 0; i < count; i++) {
            TrialGroupEntry *entry;
            countOrRoll = RandomBelow(&trial->mRandom, weightSum);
            for (j = 0; countOrRoll > 0; j++) {
                countOrRoll -= entries[unused[j]].mWeight;
                if (countOrRoll <= 0) {
                    break;
                }
            }

            entryCount = unused[j];
            entry = &entries[entryCount];
            picks[i].mSpecies = entry->mSpecies;
            picks[i].mScore = entry->mScore;
            picks[i].mTimeBonusSeconds = entry->mTimeBonusSeconds;
            weightSum -= entry->mWeight;
            trial->mUsedEntries[entryCount] = TRUE;
        }
    }
    return count;
}

s32 PickTrialSpawns(Trial *trial, u16 variant, s32 spawnId, TrialSpawnPick *picks, s32 count) {
    s32 i;
    if (count > 32) {
        count = 32;
    }
    // 236 is the partner's species, other ids below 1000 are one species, from 1000 on a weighted group
    if (spawnId == 236) {
        for (i = 0; i < count; i++) {
            picks[i].mSpecies =
                GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[trial->mPlayerIndex]);
            picks[i].mScore = 0;
            picks[i].mTimeBonusSeconds = 0;
        }
    } else if (spawnId < FIRST_SPAWN_GROUP_ID) {
        for (i = 0; i < count; i++) {
            picks[i].mSpecies = spawnId;
            picks[i].mScore = 0;
            picks[i].mTimeBonusSeconds = 0;
        }
    } else if (variant == TRIAL_SPAWN_NEAR_MIDDLE_NO_REPEAT) {
        PickUnusedGroupEntries(trial, gTrialData->mGroups + (spawnId - FIRST_SPAWN_GROUP_ID), picks, count);
    } else {
        PickGroupEntries(trial, gTrialData->mGroups + (spawnId - FIRST_SPAWN_GROUP_ID), picks, count);
    }
    return count;
}

// Keeps adding Pokemon to the trial's map at an interval, up to its limit of targets.
void UpdateTrialSpawns(Trial *trial) {
    TrialSpawnPick pick;
    MapCreateParams params;
    s32 number;
    s32 unused;
    if (trial->mSpawnGroup == NULL) {
        return;
    }
    if (trial->mMap->IsTimerRunning() == FALSE) {
        return;
    }
    number = trial->mMap->CountTargets();
    if (number == 0) {
        trial->mSpawnTimer = 0;
    }
    if (number < trial->mSpawnLimit) {
        if (trial->mSpawnTimer != 0) {
            trial->mSpawnTimer--;
        } else {
            TrialGroup *extraGroup;
            trial->mSpawnTimer = trial->mSpawnInterval;
            extraGroup = trial->mExtraGroup;
            // Every so many spawns one comes from the extra group instead.
            if (extraGroup != NULL && trial->mExtraRemaining != 0 &&
                (trial->mSpawnCount + 1) % trial->mExtraInterval == 0) {
                number = PickGroupEntries(trial, extraGroup, &pick, 1);
                if (number > 0) {
                    trial->mExtraRemaining--;
                }
            } else {
                number = PickGroupEntries(trial, trial->mSpawnGroup, &pick, 1);
            }
            if (number > 0) {
                params.mSpawnCount = 0;
                params.mSecondSpawnCount = 0;
                params.mStartsDarkTinted = 0;
                params.mStartsGrayTinted = 0;
                params.mAddsTargetsToLineup = 0;
                params.mExperienceEnabled = 0;
                params.mSpawns[params.mSpawnCount].mSpecies = pick.mSpecies;
                params.mSpawns[params.mSpawnCount].mScore = pick.mScore;
                params.mSpawns[params.mSpawnCount].mTimeBonus = pick.mTimeBonusSeconds * 60;
                params.mSpawns[params.mSpawnCount].mPokemonFlags = 0;
                params.mSpawns[params.mSpawnCount].mPosX = RandomSigned(&trial->mRandom, 96) << 9;
                params.mSpawns[params.mSpawnCount].mPosY = 0;
                params.mSpawns[params.mSpawnCount].mPosZ = RandomSigned(&trial->mRandom, 64) << 9;
                params.mSpawns[params.mSpawnCount].mHeading = RADIANS_HALF_TURN;
                params.mSpawnCount++;
                trial->mMap->AddCaptureSpawns(&params);
                trial->mSpawnCount += params.mSpawnCount;
            }
        }
    }
    // Each batch of captures shortens the interval, down to a minimum.
    if (trial->mRemovedPerCut != 0) {
        if (trial->mCapturedSinceCutCount >= trial->mRemovedPerCut) {
            trial->mCapturedSinceCutCount -= trial->mRemovedPerCut;
            trial->mSpawnInterval -= trial->mIntervalCut;
            if (trial->mSpawnInterval < trial->mMinSpawnInterval) {
                trial->mSpawnInterval = trial->mMinSpawnInterval;
            }
        }
    }
}

// A condition whose command is already in use is not added again; a full list drops a new one.
void AddTrialCondition(Trial *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3) {
    TrialCondition condition;
    s32 i;
    condition.mAction = 0;
    condition.mCommand.mKind = kind;
    condition.mCommand.mVariant = variant;
    condition.mCommand.mArg1 = arg1;
    condition.mCommand.mArg2 = arg2;
    condition.mCommand.mArg3 = arg3;
    u16 newKind = condition.mCommand.mKind;
    u16 newVariant = condition.mCommand.mVariant;
    for (i = 0; i < 16; i++) {
        if (trial->mConditions[i].mUsed == 1 && newKind == trial->mConditions[i].mCommand.mKind &&
            newVariant == trial->mConditions[i].mCommand.mVariant &&
            condition.mCommand.mArg1 == trial->mConditions[i].mCommand.mArg1 &&
            condition.mCommand.mArg2 == trial->mConditions[i].mCommand.mArg2 &&
            condition.mCommand.mArg3 == trial->mConditions[i].mCommand.mArg3) {
            return;
        }
    }
    for (i = 0; i < 16; i++) {
        if (trial->mConditions[i].mUsed == 0) {
            trial->mConditions[i].mUsed = TRUE;
            trial->mConditions[i].mMet = FALSE;
            trial->mConditions[i].mAction = condition.mAction;
            *(TrialCommandView *) &trial->mConditions[i].mCommand = *(TrialCommandView *) &condition.mCommand;
            return;
        }
    }
}

static inline PokemonDataEntry *GetTrialPokemonDataEntry(EnumInt index) {
    return &gPokemonDataTable->mEntries[index];
}

// Marks the conditions met this call and gives each its action; TRUE when there is any.
BOOL UpdateTrialConditions(Trial *trial) {
    s32 newlyMet = FALSE;
    TrialCondition *condition = trial->mConditions;
    s32 i;
    for (i = 0; i < 16; condition++, i++) {
        s32 negated;
        s32 speciesNo;
        s32 indexOrYakumonoId;
        s32 count;
        s32 otherSpeciesNo;
        s32 removedCount;
        s32 removedSpeciesNo;
        s32 activeCount;
        s32 met;
        Pokemon *character;
        Yakumono *yakumono;
        if (condition->mUsed == 0 || condition->mMet != 0) {
            continue;
        }
        // kind 8 conditions are met when the test fails; the time and HP tests then compare with <=
        negated = condition->mCommand.mKind == TRIAL_COMMAND_CONDITION_NOT ? 1 : 0;
        switch (condition->mCommand.mVariant - TRIAL_CONDITION_FIRST) {
            case TRIAL_CONDITION_SPECIES_CAPTURED:
                for (speciesNo = GetTrialPokemonDataEntry((EnumInt) condition->mCommand.mArg1)->mRecord->mSpeciesNo,
                    indexOrYakumonoId = 0;
                     indexOrYakumonoId < 32; indexOrYakumonoId++) {
                    if (speciesNo == trial->mRemovedRecords[indexOrYakumonoId].mSpeciesNo &&
                        (negated ^ trial->mRemovedRecords[indexOrYakumonoId].mCaptured) != 0) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                        break;
                    }
                }
                break;
            case TRIAL_CONDITION_SPECIES_CAPTURING:
                otherSpeciesNo =
                    gPokemonDataTable->mEntries[GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)]
                        .mRecord->mSpeciesNo;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST && otherSpeciesNo == character->GetNoInKind()) {
                        met = (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0 &&
                                      character->mCaptureStarted != 0
                                  ? 1
                                  : 0;
                        if ((negated ^ met) != 0) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                            break;
                        }
                    }
                }
                break;
            case TRIAL_CONDITION_CAPTURE_COUNT:
                met = trial->mTrialCaptureCount >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_CAPTURING_COUNT:
                count = 0;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST && character->mCaptureStarted != 0) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_SPECIES_CAPTURE_COUNT:
                removedCount = 0;
                removedSpeciesNo = GetTrialPokemonDataEntry((EnumInt) condition->mCommand.mArg1)->mRecord->mSpeciesNo;
                for (indexOrYakumonoId = 0; indexOrYakumonoId < 32; indexOrYakumonoId++) {
                    if (removedSpeciesNo == trial->mRemovedRecords[indexOrYakumonoId].mSpeciesNo &&
                        trial->mRemovedRecords[indexOrYakumonoId].mCaptured != 0) {
                        removedCount++;
                    }
                }
                met = removedCount >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg3;
                }
                break;
            case TRIAL_CONDITION_IN_PLAY_COUNT:
                count = 0;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST &&
                        (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_SPECIES_IN_PLAY_COUNT:
                activeCount = 0;
                speciesNo = gPokemonDataTable->mEntries[GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)]
                                .mRecord->mSpeciesNo;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST &&
                        (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                        speciesNo == character->GetNoInKind()) {
                        activeCount++;
                    }
                }
                met = activeCount >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg3;
                }
                break;
            case TRIAL_CONDITION_YAKUMONO_COUNT:
                count = 0;
                for (yakumono = trial->mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
                    count++;
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_YAKUMONO_ID_COUNT:
                count = 0;
                for (yakumono = trial->mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
                    indexOrYakumonoId = yakumono->GetCharacterId();
                    if (indexOrYakumonoId == GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_TIME:
                if (trial->mMap->CountPendingScores() == 0) {
                    if (negated == 0) {
                        if (GetTrialTime(trial) >= condition->mCommand.mArg1 * 60) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                        }
                    } else {
                        if (GetTrialTime(trial) <= condition->mCommand.mArg1 * 60) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                        }
                    }
                }
                break;
            case TRIAL_CONDITION_HP:
                count = trial->mPendingHp + gMenuMgr->mHp;
                if (negated == 0) {
                    if (count >= condition->mCommand.mArg1) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                    }
                } else {
                    if (count <= condition->mCommand.mArg1) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                    }
                }
                break;
            case TRIAL_CONDITION_DEMO_PEN_FINISHED:
                met = IsDemoPenFinished(gInputMgr);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
            case TRIAL_CONDITION_MESSAGE_CLOSED:
                met = IsMessageWindowBusy(6) == FALSE ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
            case TRIAL_CONDITION_NONE_LEAVING:
                met = IsNoCharacterLeaving(trial, trial->mMap);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
        }
    }
    return newlyMet;
}
