#include "Runtime/program_exit_call.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void SwiCall24(void);

void ExitBySwi(void) {
    SwiCall24();
}
