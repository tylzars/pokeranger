#pragma once

#include "types.h"

#define LINE_SCROLL_STATE_IDLE 0
#define LINE_SCROLL_STATE_STARTING 1
#define LINE_SCROLL_STATE_RUNNING 2
#define LINE_SCROLL_STATE_DONE 3
#define LINE_SCROLL_STATE_ENDING 4
struct Unk020f458c;

s32 CanStartLineScroll(Unk020f458c *mgr, s32 layer, u32 priority);
void func_02065b6c(s32 mgr, u32 layerMask, s32 type);
void func_02065bc8(Unk020f458c *mgr, u32 layerMask);
void func_02066540(s32 a);
