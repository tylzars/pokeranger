#include "startup_hooks_that_do_nothing.h"

s32 NopStartupReturnZero(void) {
    return 0;
}

void NopStartup(void) {}
