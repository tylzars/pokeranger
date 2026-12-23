#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02005fe8.h"
// First opcode of the opcode table, and the opcode that runs a command named by the next byte
#define SCRIPT_OPCODE_BASE 0x80
#define SCRIPT_OPCODE_COMMAND 0x9a

struct ScriptThread;

typedef void (ScriptThread::*Unk020a410cC)();
typedef s32 (ScriptThread::*ScriptStepFunc)(s32 a);

s32 CallScriptCommand(ScriptThread *thread, s32 step);
u32 ReadScriptWord(ScriptThread *thread);
u32 ReadScriptHalf(ScriptThread *thread);
u32 ReadScriptByte(ScriptThread *thread);
void ExecScriptThread(ScriptThread *thread);
void ExecScriptThreadWrapper(ScriptThread *thread);
s32 GetEighthTurnHeading(s32 eighth);
void func_020a5320(s32 party, s32 enable);
s32 GetScriptPlayStat(s32 stat);
void RequestScriptMode(s32 request, s32 party);
void StartPartyMapColorFade(s32 party, s32 color, s32 frames);
s32 GetListYakumonoIndex(s32 listIndex);
s32 GetSpeciesNo(s32 pokemonId);
