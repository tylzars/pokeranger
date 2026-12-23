#pragma once

#include "types.h"

extern void (*__sinit__[])(void);

void RunGlobalDestructors(void);
void __call_static_initializers(void);
