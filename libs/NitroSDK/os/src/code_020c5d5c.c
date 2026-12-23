#include "code_020c5d5c.h"

extern u16 data_027c0000;

void ClearThreadWakeBits(void) {
    data_027c0000 = 0;
}
