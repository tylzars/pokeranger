#pragma once

#include "types.h"

extern void (*__sinit__[])(void);

void RunGlobalDestructors(void);
void func_020da768(void);
