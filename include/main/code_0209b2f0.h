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
void JumpThreadToScript(ScriptThread *thread, s32 scriptId);
BOOL IsThreadAtScriptEnd(ScriptThread *thread);
BOOL IsThreadAtScriptStart(ScriptThread *thread);
void SetThreadOwnerAndExec(ScriptThread *thread, Character *owner);
void ExecScriptMgrThread(ScriptThread *thread);

s32 GetEightWayHeading(s32 direction);
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId);
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 species);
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

// Operations of the idle and delayed script command
#define SCRIPT_IDLE_OP_SET_IDLE 0
#define SCRIPT_IDLE_OP_HAS_IDLE 1
#define SCRIPT_IDLE_OP_SET_DELAYED 2
#define SCRIPT_IDLE_OP_HAS_DELAYED 3
// Operations of the capture result command
#define CAPTURE_RESULT_POKEMON_COUNT 0
#define CAPTURE_RESULT_TIME_LIMIT 1
#define CAPTURE_RESULT_TIME_REMAINING 2
#define CAPTURE_RESULT_SPECIES_APPEARED 3
#define CAPTURE_RESULT_CAPTURED_COUNT 4
#define CAPTURE_RESULT_SPECIES_CAPTURED 5
#define CAPTURE_RESULT_MAX_AT_ONCE 6
// Operations of the capture command
#define SCRIPT_CAPTURE_ADD_POKEMON 0
#define SCRIPT_CAPTURE_START 1
#define SCRIPT_CAPTURE_ADD_FLAGS 2
#define SCRIPT_CAPTURE_ADD_SPECIES 3
#define SCRIPT_CAPTURE_ENCOUNT_TEXT 4
#define SCRIPT_CAPTURE_ENCOUNT_SPECIES 5
#define SCRIPT_CAPTURE_SEQ_ID 6
#define SCRIPT_CAPTURE_ENCOUNT_KIND 7
#define SCRIPT_CAPTURE_BLOCK_SCRIPT 8
#define SCRIPT_CAPTURE_CLEAR_MESSAGE 9
// Operations of the character script command
#define SCRIPT_CHARACTER_OP_YAKUMONO_HELP 0
#define SCRIPT_CHARACTER_OP_HELP_DONE 1
#define SCRIPT_CHARACTER_OP_TALK 2
#define SCRIPT_CHARACTER_OP_REMOVE 3
#define SCRIPT_CHARACTER_OP_WAIT 4
#define SCRIPT_CHARACTER_OP_SET 5
typedef void (ScriptThread::*ScriptOpcodeFunc)();
typedef s32 (ScriptThread::*ScriptStepFunc)(s32 step);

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
