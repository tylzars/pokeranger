#include "main/code_020d8fd8.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void SwiCall24(void);

void ExitBySwi(void) {
    SwiCall24();
}
