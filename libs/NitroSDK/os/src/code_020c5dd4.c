#include "code_020c5dd4.h"

void OS_SpinWait(u32 a);

void OSi_WaitByLoop(void) {
    OS_SpinWait(0x1000u);
}
