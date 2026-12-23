#pragma once

#include "types.h"

class Character;
struct StreamSound;
class Map;
struct Trial;
#define ACTION_SUCCEED 9
#define ACTION_FAIL 10
#define ACTION_SKIP 11
#define ACTION_END 12
#define MET_TIME 1
#define MET_HP 2
#define MET_REMOVED 3
#define QUIT_STATE_NONE 0
#define QUIT_STATE_REQUESTED 1
#define QUIT_STATE_OPENING 2
#define QUIT_STATE_ASKING 3
#define QUIT_STATE_QUIT_WAIT 10
#define QUIT_STATE_QUIT 11
#define QUIT_STATE_RESUME_WAIT 20
#define QUIT_PROMPT_OPENING 1
#define QUIT_PROMPT_ASKED 2
class Pokemon;

void InitStreamHeap(StreamSound *stream);
StreamSound *InitStreamSound(StreamSound *stream);
void StopSharedStream(void *owner, s32 fadeFrames);
BOOL IsSharedStreamPlaying(void *owner);
void PlaySharedStream(void *owner, s32 number, s32 isStreamNo);
Map *GetTrialMap(Trial *trial);
void UpdateHpRecovery(Trial *trial);
void AddRemovedRecord(Trial *trial, Pokemon *character, u8 flag);
void ClearRemovedRecords(Trial *trial);
void RemoveInactiveCharacters(Trial *trial);
void DrawTrialArrow(Trial *trial);
s32 UpdateTrial(Trial *trial);
u8 UpdateQuitPrompt(Trial *trial);
s32 UpdateTrialEnd(Trial *trial);
void StartTrialFailure(Trial *trial);
void StartTrialSuccess(Trial *trial);
void RequestTrialLineupToggle(Trial *trial);
s32 PickTrialPokemon(Trial *trial, Pokemon *pokemon);
s32 GetTrialTime(Trial *trial);
u8 IsTrialTimed(Trial *trial);
BOOL UpdateTrialStart(Trial *trial);
BOOL CanOpenQuitPrompt(Trial *trial);
BOOL IsTrialQuitAllowed(Trial *trial);
s32 GetMetConditionKind(Trial *trial);
void UpdateTrialCommands(Trial *trial);
BOOL ApplyTrialConditions(Trial *trial);
