#include "code_020c5d5c.h"

extern u16 OSi_IrqThreadQueue;

void ClearThreadWakeBits(void) {
    OSi_IrqThreadQueue = 0;
}
