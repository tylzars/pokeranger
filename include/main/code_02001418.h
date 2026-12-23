#pragma once

#include "types.h"

struct Game;
struct SaveFileMgr;
namespace HSN {
class ControllerStd;
}
class UnkStruct_020f18c8;

void func_0201e8d0(UnkStruct_020f18c8 *a);

s32 func_02001434(Game *a);
s32 func_02001464(Game *a);
void func_02001494(Game *a);
s32 func_020014c0(Game *a);

extern HSN::ControllerStd *data_020f1874;
extern SaveFileMgr *gSaveFileMgr;
