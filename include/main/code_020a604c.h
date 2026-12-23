#pragma once

#include "types.h"

struct Unk02003260A;
struct StreamSound;
class UnkStruct_0204774c;
struct Trial;
class UnkStruct_020346f0;

void InitStreamHeap(StreamSound *stream);
StreamSound *InitStreamSound(StreamSound *stream);
void StopSharedStream(void *owner, s32 fadeFrames);
s32 IsSharedStreamPlaying(void *owner);
void PlaySharedStream(void *owner, s32 number, s32 isStreamNo);
UnkStruct_0204774c *GetTrialMap(Trial *trial);
void UpdateHpRecovery(Trial *trial);
void AddRemovedRecord(Trial *trial, Unk02003260A *character, u8 flag);
void ClearRemovedRecords(Trial *trial);
void RemoveInactiveCharacters(Trial *trial);
void DrawTrialArrow(Trial *trial);
s32 UpdateTrial(Trial *trial);
u8 UpdateQuitPrompt(Trial *trial);
s32 UpdateTrialEnd(Trial *trial);
void StartTrialFailure(Trial *trial);
void StartTrialSuccess(Trial *trial);
s32 func_020a693c(Trial *trial);
s32 func_020a6954(Trial *trial, UnkStruct_020346f0 *b);
s32 GetTrialTime(Trial *trial);
u8 IsTrialTimed(Trial *trial);
BOOL UpdateTrialStart(Trial *trial);
s32 CanOpenQuitPrompt(Trial *trial);
BOOL IsTrialQuitAllowed(Trial *trial);
s32 GetMetConditionKind(Trial *trial);
void UpdateTrialCommands(Trial *trial);
BOOL ApplyTrialConditions(Trial *trial);
