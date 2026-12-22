#include "code_020c713c.h"
#include "code_020c6950.h"
extern void *OSi_MainExArenaEnabled;

extern char data_027c0000[];
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void *GetInitArenaHi(s32 a) {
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
        case 4: {
            u32 t = (u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE;
            s32 c = (s32) SDK_SYS_STACKSIZE;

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
            return (void *) (t - c);
        }
        case 5:
            return (void *) 0x027ff680;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}

void *GetInitArenaLo(u32 a) {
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
