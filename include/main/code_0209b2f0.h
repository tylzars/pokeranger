#pragma once

#include "types.h"
#include "main/code_0209af3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02092d04.h"
#include "main/code_02098a3c.h"
#include "code_020d339c.h"

struct Unk02003260A;
struct ScriptMgr;
struct ScriptThread;

s32 StartPartyScriptThread(ScriptMgr *mgr, s32 scriptId, s32 partyIndex, Unk02003260A *owner);
void ExecNewScriptThreads(ScriptMgr *mgr);
void ExecScriptThreads(ScriptMgr *mgr);
ScriptMgr *ReleaseScriptMgr(ScriptMgr *mgr);
ScriptMgr *InitScriptMgr(ScriptMgr *a, s32 b, s32 c);
void JumpThreadToScript(ScriptThread *thread, s32 scriptId);
BOOL IsThreadAtScriptEnd(ScriptThread *thread);
BOOL IsThreadAtScriptStart(ScriptThread *thread);
void SetThreadOwnerAndExec(ScriptThread *thread, Unk02003260A *owner);
void ExecScriptMgrThread(ScriptThread *thread);

s32 GetEightWayHeading(s32 direction);
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId);
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 speciesNo);
void RequestListedCapture(ScriptMgr *mgr, s32 partyIndex, s32 c, s32 d);
