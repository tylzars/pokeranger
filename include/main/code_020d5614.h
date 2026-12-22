#pragma once

#include "types.h"
#include "code_020d2b04.h"
#include "code_020c6d70.h"

typedef void (*SignalHandler)(s32 a);

#define SIGNAL_ABORT 1
#define SIGNAL_MAX 7
#define SIGNAL_HANDLER_IGNORE ((SignalHandler) 1)
extern OSMutex data_020fa040[];

s32 func_020d5614(s32 signalNo);
