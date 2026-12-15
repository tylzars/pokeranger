#include "main/code_02005214.h"
#include "main/code_02005290.h"

s32 func_02005214(u32 a, s32 b, u32 c) {
    s32 r = 0;
    switch (c) {
        case 1:
            r = func_02005290(b);
            break;
        case 2:
            r = func_020052ec(b);
            break;
        case 3:
            r = func_020052b0(b);
            break;
        case 4:
            r = func_02005344(a, b);
            break;
        case 5:
            if (b == 0 || b == 0x3244 || b == -0x3244) {
                if (a == 1) {
                    r = 1;
                } else {
                    r = 0;
                }
            } else if (b <= 0) {
                r = 1;
            }
            break;
        case 6:
            break;
    }
    return r;
}
