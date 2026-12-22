#include "main/code_020a6d18.h"
#include "main/code_020a8684.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020194b0.h"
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
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_0209abc0.h"
#include "main/code_020a604c.h"

#pragma thumb on

void func_020a77a8(UnkStruct_020a7828 *trial) {
    Unk020a7828C *command = trial->mUnk_014;
    while (command->mUnk_00 != 6) {
        if (command->mUnk_00 == 1) {
            break;
        }
        command++;
    }
    if (command->mUnk_02 == 1) {
        if (func_0201e7cc(&data_020f18c8->mUnk_08, 6) == 0) {
            func_0201e6f0(&data_020f18c8->mUnk_08);
            func_0201e584(&data_020f18c8->mUnk_08, 6);
        }
        SkipTrialMapSetup(trial);
    } else if (command->mUnk_02 == 2) {
        if (func_0201e7cc(&data_020f18c8->mUnk_08, 10) == 0) {
            func_0201e6f0(&data_020f18c8->mUnk_08);
            func_0201e584(&data_020f18c8->mUnk_08, 10);
        }
        func_020a7828(trial);
    }
}

void func_020a7714(UnkStruct_020a7828 *trial) {
    if (trial->mUnk_318 != NULL) {
        func_020476d4(data_020f44bc, (Unk02003260C *) trial->mUnk_318);
        trial->mUnk_318 = NULL;
    }
    trial->mUnk_018 = trial->mUnk_014;
    trial->mUnk_2eb = FALSE;
    trial->mUnk_2ec = FALSE;
    trial->mUnk_2ed = FALSE;
    trial->mUnk_2ee = FALSE;
    trial->mUnk_2ef = FALSE;
    trial->mUnk_2f0 = FALSE;
    trial->mUnk_2f1 = FALSE;
    trial->mUnk_2f4 = FALSE;
    trial->mUnk_324 = 0;
    trial->mUnk_328 = 0;
    trial->mUnk_330 = 0;
    trial->mUnk_332 = FALSE;
    trial->mUnk_336 = 0;
}

s32 PickGroupEntries(UnkStruct_020a7828 *trial, Unk020f4fbcC *group, Unk020a7828D *picks, s32 count) {
    u8 taken[32];
    s32 i;
    s32 j;
    s32 roll;
    s32 pickIndex;
    s32 weightLeft;
    if (count >= group->mUnk_06) {
// when every entry is asked for, take them all and draw the rest
        for (i = 0; i < group->mUnk_06; i++) {
            picks[i].mUnk_00 = group->mUnk_00[i].mUnk_02;
            picks[i].mUnk_04 = group->mUnk_00[i].mUnk_0a;
            picks[i].mUnk_08 = group->mUnk_00[i].mUnk_08;
        }
        PickGroupEntries(trial, group, picks + group->mUnk_06, count - group->mUnk_06);
    } else {
        for (i = 0; i < 32; i++) {
            taken[i] = 0;
        }
        weightLeft = group->mUnk_04;
        for (pickIndex = 0; pickIndex < count; pickIndex++) {
            Unk020f4fbcD *entries;
            roll = func_020b2bd4(&trial->mUnk_004, weightLeft);
            entries = group->mUnk_00;
            for (j = 0; roll > 0; j++) {
                if (taken[j] == 0) {
                    roll -= entries[j].mUnk_06;
                    if (roll <= 0) {
                        break;
                    }
                }
            }
            picks[pickIndex].mUnk_00 = entries[j].mUnk_02;
            picks[pickIndex].mUnk_04 = entries[j].mUnk_0a;
            picks[pickIndex].mUnk_08 = entries[j].mUnk_08;
            taken[j] = 1;
            weightLeft -= entries[j].mUnk_06;
        }
    }
    return count;
}

s32 PickUnusedGroupEntries(UnkStruct_020a7828 *trial, Unk020f4fbcC *group, Unk020a7828D *picks, s32 count) {
    s32 unused[16];
    Unk020f4fbcD *entries;
    s32 countOrRoll;
    s32 i;
    s32 j;
    s32 weightSum;
    s32 entryCount;
    s32 flagIndex;
    if (trial->mUnk_418 != group) {
        trial->mUnk_418 = group;
        for (flagIndex = 0; flagIndex < 16; flagIndex++) {
            trial->mUnk_41c[flagIndex] = 0;
        }
    }
    entries = group->mUnk_00;
    countOrRoll = 0;
    weightSum = 0;
    i = 0;
    entryCount = group->mUnk_06;
    for (; i < entryCount; i++) {
        if (trial->mUnk_41c[i] == 0) {
            unused[countOrRoll] = i;
            weightSum += entries[i].mUnk_06;
            countOrRoll++;
        }
    }

    if (count > countOrRoll) {
        count = countOrRoll;
    }
    if (count >= entryCount) {
        count = 0;
        for (j = 0; j < group->mUnk_06; j++) {
            if (trial->mUnk_41c[unused[j]] == 0) {
                trial->mUnk_41c[unused[j]] = 1;
                picks[count].mUnk_00 = entries[j].mUnk_02;
                picks[count].mUnk_04 = entries[j].mUnk_0a;
                picks[count].mUnk_08 = entries[j].mUnk_08;
                count++;
            }
        }

    } else {
        for (i = 0; i < count; i++) {
            Unk020f4fbcD *entry;
            countOrRoll = func_020b2bd4(&trial->mUnk_004, weightSum);
            for (j = 0; countOrRoll > 0; j++) {
                countOrRoll -= entries[unused[j]].mUnk_06;
                if (countOrRoll <= 0) {
                    break;
                }
            }

            entryCount = unused[j];
            entry = &entries[entryCount];
            picks[i].mUnk_00 = entry->mUnk_02;
            picks[i].mUnk_04 = entry->mUnk_0a;
            picks[i].mUnk_08 = entry->mUnk_08;
            weightSum -= entry->mUnk_06;
            trial->mUnk_41c[entryCount] = 1;
        }
    }
    return count;
}

s32 PickTrialSpawns(UnkStruct_020a7828 *trial, u16 variant, s32 spawnId, Unk020a7828D *picks, s32 count) {
    s32 i;
    if (count > 32) {
        count = 32;
    }
// 236 is the partner's species, other ids below 1000 are one species, from 1000 on a weighted group
    if (spawnId == 236) {
        for (i = 0; i < count; i++) {
            picks[i].mUnk_00 = func_020194f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[trial->mUnk_000]);
            picks[i].mUnk_04 = 0;
            picks[i].mUnk_08 = 0;
        }
    } else if (spawnId < 1000) {
        for (i = 0; i < count; i++) {
            picks[i].mUnk_00 = spawnId;
            picks[i].mUnk_04 = 0;
            picks[i].mUnk_08 = 0;
        }
    } else if (variant == 35) {
        PickUnusedGroupEntries(trial, data_020f4fbc->mUnk_14 + (spawnId - 1000), picks, count);
    } else {
        PickGroupEntries(trial, data_020f4fbc->mUnk_14 + (spawnId - 1000), picks, count);
    }
    return count;
}

void UpdateTrialSpawns(UnkStruct_020a7828 *trial) {
    Unk020a7828D pick;
    Unk020a7828B params;
    s32 number;
    s32 n;
    if (trial->mUnk_33c == NULL) {
        return;
    }
    if (trial->mUnk_318->func_v77() == 0) {
        return;
    }
    number = trial->mUnk_318->func_v41();
    if (number == 0) {
        trial->mUnk_340 = 0;
    }
    if (number < trial->mUnk_338) {
        if (trial->mUnk_340 != 0) {
            trial->mUnk_340--;
        } else {
            Unk020f4fbcC *extraGroup;
            trial->mUnk_340 = trial->mUnk_342;
            extraGroup = trial->mUnk_360;
            if (extraGroup != NULL && trial->mUnk_366 != 0 && (trial->mUnk_368 + 1) % trial->mUnk_364 == 0) {
                number = PickGroupEntries(trial, extraGroup, &pick, 1);
                if (number > 0) {
                    trial->mUnk_366--;
                }
            } else {
                number = PickGroupEntries(trial, trial->mUnk_33c, &pick, 1);
            }
            if (number > 0) {
                params.mUnk_02e = 0;
                params.mUnk_030 = 0;
                params.mUnk_020[8] = 0;
                params.mUnk_020[7] = 0;
                params.mUnk_020[9] = 0;
                params.mUnk_020[10] = 0;
                params.mUnk_034[params.mUnk_02e].mUnk_00 = pick.mUnk_00;
                params.mUnk_034[params.mUnk_02e].mUnk_18 = pick.mUnk_04;
                params.mUnk_034[params.mUnk_02e].mUnk_1a = pick.mUnk_08 * 60;
                params.mUnk_034[params.mUnk_02e].mUnk_04 = 0;
                params.mUnk_034[params.mUnk_02e].mUnk_08 = func_020b2bb8(&trial->mUnk_004, 96) << 9;
                params.mUnk_034[params.mUnk_02e].mUnk_0c = 0;
                params.mUnk_034[params.mUnk_02e].mUnk_10 = func_020b2bb8(&trial->mUnk_004, 64) << 9;
                params.mUnk_034[params.mUnk_02e].mUnk_14 = 0x3244;
                params.mUnk_02e++;
                trial->mUnk_318->func_v43(&params);
                trial->mUnk_368 += params.mUnk_02e;
            }
        }
    }
    if (trial->mUnk_344 != 0) {
        if (trial->mUnk_370 >= trial->mUnk_344) {
            trial->mUnk_370 -= trial->mUnk_344;
            trial->mUnk_342 -= trial->mUnk_346;
            if (trial->mUnk_342 < trial->mUnk_348) {
                trial->mUnk_342 = trial->mUnk_348;
            }
        }
    }
}

void func_020a71a4(UnkStruct_020a7828 *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3) {
    Unk020a7828H condition;
    s32 i;
    condition.mUnk_04 = 0;
    condition.mUnk_08.mUnk_00 = kind;
    condition.mUnk_08.mUnk_02 = variant;
    condition.mUnk_08.mUnk_04 = arg1;
    condition.mUnk_08.mUnk_08 = arg2;
    condition.mUnk_08.mUnk_0c = arg3;
    u16 j = condition.mUnk_08.mUnk_00;
    u16 k = condition.mUnk_08.mUnk_02;
    for (i = 0; i < 16; i++) {
        if (trial->mUnk_42c[i].mUnk_00 == 1 && j == trial->mUnk_42c[i].mUnk_08.mUnk_00 &&
            k == trial->mUnk_42c[i].mUnk_08.mUnk_02 &&
            condition.mUnk_08.mUnk_04 == trial->mUnk_42c[i].mUnk_08.mUnk_04 &&
            condition.mUnk_08.mUnk_08 == trial->mUnk_42c[i].mUnk_08.mUnk_08 &&
            condition.mUnk_08.mUnk_0c == trial->mUnk_42c[i].mUnk_08.mUnk_0c) {
            return;
        }
    }
    for (i = 0; i < 16; i++) {
        if (trial->mUnk_42c[i].mUnk_00 == 0) {
            trial->mUnk_42c[i].mUnk_00 = TRUE;
            trial->mUnk_42c[i].mUnk_01 = FALSE;
            trial->mUnk_42c[i].mUnk_04 = condition.mUnk_04;
            *(Unk020a7828J *) &trial->mUnk_42c[i].mUnk_08 = *(Unk020a7828J *) &condition.mUnk_08;
            return;
        }
    }
}

enum Unk020a6d18E { Unk020a6d18E_0, Unk020a6d18E_1, Unk020a6d18E_2 };

static inline Unk020f398cB *func_020a6d18_inline(Unk020a6d18E i) {
    return &data_020f398c->mUnk_00[i];
}

BOOL UpdateTrialConditions(UnkStruct_020a7828 *trial) {
    s32 newlyMet = FALSE;
    Unk020a7828H *condition = trial->mUnk_42c;
    s32 i;
    for (i = 0; i < 16; condition++, i++) {
        s32 negated;
        s32 species;
        s32 indexOrSpecies;
        s32 count;
        s32 otherSpecies;
        s32 removedCount;
        s32 removedSpecies;
        s32 activeCount;
        s32 met;
        UnkStruct_020346f0 *character;
        if (condition->mUnk_00 == 0 || condition->mUnk_01 != 0) {
            continue;
        }
// kind 8 conditions are met when the test fails; the time and HP tests then compare with <=
        negated = condition->mUnk_08.mUnk_00 == 8 ? 1 : 0;
        switch (condition->mUnk_08.mUnk_02 - 39) {
            case 0:
                for (species = func_020a6d18_inline((Unk020a6d18E) condition->mUnk_08.mUnk_04)->mUnk_00->mUnk_22,
                    indexOrSpecies = 0;
                     indexOrSpecies < 32; indexOrSpecies++) {
                    if (species == trial->mUnk_5b0[indexOrSpecies].mUnk_04 &&
                        (negated ^ trial->mUnk_5b0[indexOrSpecies].mUnk_08) != 0) {
                        newlyMet = TRUE;
                        condition->mUnk_01 = TRUE;
                        condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                        break;
                    }
                }
                break;
            case 1:
                otherSpecies =
                    data_020f398c->mUnk_00[func_020a8bb4(trial, condition->mUnk_08.mUnk_04)].mUnk_00->mUnk_22;
                character = (UnkStruct_020346f0 *) *trial->mUnk_318->func_v10();
                for (; character != NULL; character = character->mUnk_490) {
                    if (character->mKind != 3 && otherSpecies == character->vfunc_7()) {
                        met = (character->mUnk_418 & 0x10) == 0 && character->mUnk_636 != 0 ? 1 : 0;
                        if ((negated ^ met) != 0) {
                            newlyMet = TRUE;
                            condition->mUnk_01 = TRUE;
                            condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                            break;
                        }
                    }
                }
                break;
            case 2:
                met = trial->mUnk_36c >= condition->mUnk_08.mUnk_04 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                }
                break;
            case 3:
                count = 0;
                character = (UnkStruct_020346f0 *) *trial->mUnk_318->func_v10();
                for (; character != NULL; character = character->mUnk_490) {
                    if (character->mKind != 3 && character->mUnk_636 != 0) {
                        count++;
                    }
                }
                met = count >= condition->mUnk_08.mUnk_04 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                }
                break;
            case 4:
                removedCount = 0;
                removedSpecies = func_020a6d18_inline((Unk020a6d18E) condition->mUnk_08.mUnk_04)->mUnk_00->mUnk_22;
                for (indexOrSpecies = 0; indexOrSpecies < 32; indexOrSpecies++) {
                    if (removedSpecies == trial->mUnk_5b0[indexOrSpecies].mUnk_04 &&
                        trial->mUnk_5b0[indexOrSpecies].mUnk_08 != 0) {
                        removedCount++;
                    }
                }
                met = removedCount >= condition->mUnk_08.mUnk_08 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_0c;
                }
                break;
            case 8:
                count = 0;
                character = (UnkStruct_020346f0 *) *trial->mUnk_318->func_v10();
                for (; character != NULL; character = character->mUnk_490) {
                    if (character->mKind != 3 && (character->mUnk_418 & 0x10) != 0) {
                        count++;
                    }
                }
                met = count >= condition->mUnk_08.mUnk_04 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                }
                break;
            case 9:
                activeCount = 0;
                species = data_020f398c->mUnk_00[func_020a8bb4(trial, condition->mUnk_08.mUnk_04)].mUnk_00->mUnk_22;
                character = (UnkStruct_020346f0 *) *trial->mUnk_318->func_v10();
                for (; character != NULL; character = character->mUnk_490) {
                    if (character->mKind != 3 && (character->mUnk_418 & 0x10) != 0 && species == character->vfunc_7()) {
                        activeCount++;
                    }
                }
                met = activeCount >= condition->mUnk_08.mUnk_08 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_0c;
                }
                break;
            case 11:
                count = 0;
                for (character = trial->mUnk_318->mUnk_19a0; character != NULL; character = character->mUnk_488) {
                    count++;
                }
                met = count >= condition->mUnk_08.mUnk_04 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                }
                break;
            case 12:
                count = 0;
                for (character = trial->mUnk_318->mUnk_19a0; character != NULL; character = character->mUnk_488) {
                    indexOrSpecies = character->vfunc_4();
                    if (indexOrSpecies == func_020a8bb4(trial, condition->mUnk_08.mUnk_04)) {
                        count++;
                    }
                }
                met = count >= condition->mUnk_08.mUnk_08 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                }
                break;
            case 13:
                if (trial->mUnk_318->func_v40() == 0) {
                    if (negated == 0) {
                        if (func_020a696c(trial) >= condition->mUnk_08.mUnk_04 * 60) {
                            newlyMet = TRUE;
                            condition->mUnk_01 = TRUE;
                            condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                        }
                    } else {
                        if (func_020a696c(trial) <= condition->mUnk_08.mUnk_04 * 60) {
                            newlyMet = TRUE;
                            condition->mUnk_01 = TRUE;
                            condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                        }
                    }
                }
                break;
            case 14:
                count = trial->mUnk_34a + data_020f4724->mUnk_204;
                if (negated == 0) {
                    if (count >= condition->mUnk_08.mUnk_04) {
                        newlyMet = TRUE;
                        condition->mUnk_01 = TRUE;
                        condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                    }
                } else {
                    if (count <= condition->mUnk_08.mUnk_04) {
                        newlyMet = TRUE;
                        condition->mUnk_01 = TRUE;
                        condition->mUnk_04 = condition->mUnk_08.mUnk_08;
                    }
                }
                break;
            case 19:
                met = func_02001850(data_020f1878);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_04;
                }
                break;
            case 20:
                met = func_0209ac08(6) == 0 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_04;
                }
                break;
            case 10:
                met = func_020a8c6c(trial, trial->mUnk_318);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mUnk_01 = TRUE;
                    condition->mUnk_04 = condition->mUnk_08.mUnk_04;
                }
                break;
        }
    }
    return newlyMet;
}
