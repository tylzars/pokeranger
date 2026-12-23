#pragma once

#include "types.h"

struct Game;
struct SaveFileMgr;
namespace HSN {
class ControllerStd;
}
class UnkStruct_020f18c8;

void Update(UnkStruct_020f18c8 *a);

BOOL IsSleepAllowed(Game *system);
BOOL IsResetAllowed(Game *system);
void DrawGameSystem(Game *system);
s32 UpdateGameSystem(Game *input);

extern HSN::ControllerStd *gController;
extern SaveFileMgr *gSaveFileMgr;
