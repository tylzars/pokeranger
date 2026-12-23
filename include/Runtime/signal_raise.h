#pragma once

#include "types.h"
#include "program_exit_and_flush_all.h"
#include "reentrant_thread_mutex.h"

typedef void (*SignalHandler)(s32 signalNo);

#define SIGNAL_ABORT 1
#define SIGNAL_MAX 7
#define SIGNAL_HANDLER_IGNORE ((SignalHandler) 1)
extern OSMutex gSignalMutex[];

s32 raise(s32 signalNo);
