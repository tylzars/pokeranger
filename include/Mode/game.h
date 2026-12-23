#pragma once

#include "types.h"
#include "Runtime/hsn_templates.h"

struct Game;
struct SaveFileMgr;
namespace HSN {
class ControllerStd;
}
class ModeMgr;

BOOL IsSleepAllowed(Game *system);
BOOL IsResetAllowed(Game *system);
void DrawGameSystem(Game *system);
BOOL UpdateGameSystem(Game *input);

extern HSN::ControllerStd *gController;
extern SaveFileMgr *gSaveFileMgr;
extern HSN::MainLoop<Game> *gMainLoop;
