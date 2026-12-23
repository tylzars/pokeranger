#include "main/code_0201c21c.h"
#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"

enum Unk0201c324A { Unk0201c324A_0 };

void SetVariable(void *missionState, u32 variableId, u32 value) {
    u32 scope = variableId & VARIABLE_SCOPE_MASK;
    u32 index = variableId & 0xffff;
    if (scope == 0) {
        return;
    }
    if (scope == 0x01000000) {
        return;
    }
    if (scope == VARIABLE_SCOPE_MISSION) {
        gMissionData->mVariables[index & 0xffff] = value;
    } else if (scope == VARIABLE_SCOPE_PLAYER) {
        gMissionData->mPlayerVariables[0][index & 0xffff] = value;
    } else if (scope == VARIABLE_SCOPE_FIRST_PLAYER) {
        gMissionData->mPlayerVariables[0][index & 0xffff] = value;
    } else if (scope == 0x00080000) {
        Unk0201c324A offset = (Unk0201c324A) ((index & 0xffff) * 4);
        *(u32 *) ((s32) offset + (u32) gMissionData + 0x84) = value;
    } else if (scope == VARIABLE_SCOPE_RECORD) {
        gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex]]
            .mVariables[index & 0xffff] = value;
    } else if (scope == VARIABLE_SCOPE_SECONDARY) {
        (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex])
            ->SetItemFlag(variableId, value);
    }
}

s32 GetVariable(void *missionState, u32 variableId) {
    u32 scope = variableId & VARIABLE_SCOPE_MASK;
    u32 index = variableId & 0xffff;
    if (scope == 0) {
        return 0;
    }
    if (scope == 0x01000000) {
        return 0;
    }
    if (scope == VARIABLE_SCOPE_MISSION) {
        return gMissionData->mVariables[index & 0xffff];
    }
    if (scope == VARIABLE_SCOPE_PLAYER) {
        return gMissionData->mPlayerVariables[gGameData->mLocalPlayerIndex][index & 0xffff];
    }
    if (scope == VARIABLE_SCOPE_FIRST_PLAYER) {
        return gMissionData->mPlayerVariables[0][index & 0xffff];
    }
    if (scope == 0x00080000) {
        return 0;
    }
    if (scope == VARIABLE_SCOPE_RECORD) {
        return gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex]]
            .mVariables[index & 0xffff];
    }
    if (scope == VARIABLE_SCOPE_SECONDARY) {
        return (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex])
            ->GetItemFlag(variableId);
    }
    return 0;
}
