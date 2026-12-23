#pragma once

#include "types.h"

struct Game;
struct SaveFileMgr;
namespace HSN {
class ControllerStd;
}
class ModeMgr;

BOOL IsSleepAllowed(Game *system);
BOOL IsResetAllowed(Game *system);
void DrawGameSystem(Game *system);
s32 UpdateGameSystem(Game *input);

extern HSN::ControllerStd *gController;
extern SaveFileMgr *gSaveFileMgr;
