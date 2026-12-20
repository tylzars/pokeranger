#include "code_020c713c.h"
#include "code_020c6950.h"
extern void *OSi_MainExArenaEnabled;

extern char data_027c0000[];

// non-matching: size: the value compared in the case 4 arm is a pool word of 0 with no relocation, a number here (its
// compares fold); 0x38 bytes smaller
void *func_020c7224(s32 a) {
    s32 c = 0;

    switch (a) {
        case 0:
            return (void *) 0x023e0000;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2700000;
        case 3:
            return (void *) 0x2000000;
        case 4:
            if (c == 0) {
                u32 b = (u32) data_027c0000;

                if (b < 0x027c0060) {
                    b = 0x027c0060;
                }
                return (void *) b;
            }
            if (c < 0) {
                return (void *) ((u32) data_027c0000 - c);
            }
            return (void *) ((u32) data_027c0000 + 0x3f80 - 0x400 - c);
        case 5:
            return (void *) 0x027ff680;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}

void *func_020c713c(u32 a) {
    switch (a) {
        case 0:
            return (void *) 0x0210cac0;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2400000;
        case 3:
            return (void *) 0x01fff760;
        case 4:
            return (void *) 0x027c0060;
        case 5:
            return (void *) 0x027ff000;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}
