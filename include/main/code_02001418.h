#pragma once

#include "types.h"

struct GameSystem;
struct SaveFileMgr;
namespace HSN {
class ControllerStd;
}
class UnkStruct_020f18c8;

void func_0201e8d0(UnkStruct_020f18c8 *a);

s32 func_02001434(GameSystem *a);
s32 func_02001464(GameSystem *a);
void func_02001494(GameSystem *a);
s32 func_020014c0(GameSystem *a);

extern HSN::ControllerStd *data_020f1874;
extern SaveFileMgr *gSaveFileMgr;
