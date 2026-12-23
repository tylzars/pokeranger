#pragma once

#include "types.h"
#include "main/code_020a2fb4.h"
#include "main/code_0209af3c.h"
#include "main/code_02092d04.h"
#include "main/code_02098a3c.h"
#include "code_020d339c.h"

class Character;
struct ScriptMgr;
struct ScriptThread;

s32 StartPartyScriptThread(ScriptMgr *mgr, s32 scriptId, s32 partyIndex, Character *owner);
void ExecNewScriptThreads(ScriptMgr *mgr);
void ExecScriptThreads(ScriptMgr *mgr);
ScriptMgr *ReleaseScriptMgr(ScriptMgr *mgr);
ScriptMgr *InitScriptMgr(ScriptMgr *mgr, s32 threadCount, s32 missionId);
void JumpThreadToScript(ScriptThread *thread, s32 scriptId);
BOOL IsThreadAtScriptEnd(ScriptThread *thread);
BOOL IsThreadAtScriptStart(ScriptThread *thread);
void SetThreadOwnerAndExec(ScriptThread *thread, Character *owner);
void ExecScriptMgrThread(ScriptThread *thread);

s32 GetEightWayHeading(s32 direction);
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId);
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 speciesNo);
void RequestListedCapture(ScriptMgr *mgr, s32 partyIndex, s32 captureMapId, s32 captureSeqId);

#include "main/code_02040018.h"

void ReloadSoundForBaseSeq(s32 partyIndex, s32 seqId, s32 fadeFrames);

#include "main/code_020346f0.h"
#include "main/code_0206a390.h"
#include "main/code_020148d4.h"
#include "main/code_0205f778.h"
#include "main/code_02002e00.h"
#include "main/code_02002708.h"
#include "main/code_02002770.h"
#include "main/code_0206576c.h"
#include "main/code_02065784.h"
#include "main/code_02053a20.h"
#include "main/code_02053f40.h"
#include "main/code_02007818.h"
#include "main/code_020a5c54.h"

#include "main/code_020027b8.h"
#include "main/code_02005fe8.h"

struct ScriptThread;

// First opcode of the opcode table, and the opcode that runs a command named by the next byte
#define SCRIPT_OPCODE_BASE 0x80
#define SCRIPT_OPCODE_COMMAND 0x9a

typedef void (ScriptThread::*ScriptOpcodeFunc)();
typedef s32 (ScriptThread::*ScriptStepFunc)(s32 a);

extern ScriptOpcodeFunc gScriptOpcodeTable[32];
extern ScriptStepFunc gScriptCommandTable[234];

s32 CallScriptCommand(ScriptThread *thread, s32 step);
u32 ReadScriptWord(ScriptThread *thread);
u32 ReadScriptHalf(ScriptThread *thread);
u32 ReadScriptByte(ScriptThread *thread);
void ExecScriptThread(ScriptThread *thread);
void ExecScriptThreadWrapper(ScriptThread *thread);
s32 GetEighthTurnHeading(s32 eighth);
void SetPartyMembersFlag(s32 party, s32 enable);
s32 GetScriptPlayStat(s32 stat);
void RequestScriptMode(s32 request, s32 party);
void StartPartyMapColorFade(s32 party, s32 color, s32 frames);
s32 GetListYakumonoIndex(s32 listIndex);
s32 GetSpeciesNo(s32 pokemonId);

#include "main/code_020a5584.h"
