#include "main/code_020901d4.h"
#include "main/code_0209026c.h"
#include "main/code_020d93b4.h"

#pragma thumb on

s32 func_020901d4(s32 a, u16 *b, s32 c, s32 d, u8 e, u8 f) {
    u16 g[10];
    int i;
    func_020d93b4(g, 20);
    if (d < 1) {
        d = 1;
    }
    for (i = d - 1; i >= 0; i--) {
        g[i] = c % 10 + 0x30;
        c = c / 10;
    }
    if (e == 0) {
        for (i = 0; i < d - 1; i++) {
            if (g[i] != 0x30) {
                break;
            }
            g[i] = 0x20;
        }
    }
    return func_0209026c(a, b, g, f);
}
