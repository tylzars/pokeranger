#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk020f4fb4;
class UnkStruct_0204774c;
struct UnkStruct_020a7828;

void InitStreamHeap(Unk020f4fb4 *stream);
Unk020f4fb4 *func_020a6084(Unk020f4fb4 *stream);
void func_020a60cc(void *owner, s32 fadeFrames);
s32 func_020a60dc(void *owner);
void func_020a60ec(void *owner, s32 number, s32 isStreamNo);
UnkStruct_0204774c *func_020a60fc(UnkStruct_020a7828 *trial);
void UpdateHpRecovery(UnkStruct_020a7828 *trial);
void AddRemovedRecord(UnkStruct_020a7828 *trial, Unk02003260A *character, u8 flag);
void func_020a6224(UnkStruct_020a7828 *trial);
void RemoveInactiveCharacters(UnkStruct_020a7828 *trial);
void func_020a6364(UnkStruct_020a7828 *trial);
s32 func_020a63b8(UnkStruct_020a7828 *trial);
u8 UpdateQuitPrompt(UnkStruct_020a7828 *trial);
s32 UpdateTrialEnd(UnkStruct_020a7828 *trial);
void StartTrialFailure(UnkStruct_020a7828 *trial);
void StartTrialSuccess(UnkStruct_020a7828 *trial);
s32 func_020a693c(UnkStruct_020a7828 *trial);
s32 func_020a6954(UnkStruct_020a7828 *trial, s32 b);
s32 func_020a696c(UnkStruct_020a7828 *trial);
u8 func_020a699c(UnkStruct_020a7828 *trial);
BOOL UpdateTrialStart(UnkStruct_020a7828 *trial);
s32 func_020a6afc(UnkStruct_020a7828 *trial);
BOOL IsTrialQuitAllowed(UnkStruct_020a7828 *trial);
s32 GetMetConditionKind(UnkStruct_020a7828 *trial);
void UpdateTrialCommands(UnkStruct_020a7828 *trial);
BOOL ApplyTrialConditions(UnkStruct_020a7828 *trial);
