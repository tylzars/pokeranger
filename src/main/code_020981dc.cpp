#include "main/code_020981dc.h"
#include "main/code_02003260.h"
#include "main/code_0201c21c.h"
#include "main/code_02098084.h"
#include "main/code_0209814c.h"
#include "main/code_02098814.h"

#pragma thumb on

u16 *func_020981dc(void *a, u16 *b, u16 *c, ...) {
    u16 *d = b;
    s32 e = 1;
    s32 f;
    s32 g;
    u16 *h;
    while (*c != 0) {
        switch (*c) {
            case 0xff27:
                h = c;
                c += 2;
                f = func_0201c21c(data_020f18b8, h[1] | 0x100000);
                break;
            case 0xff20:
                c++;
                break;
            default:
                if (func_0209814c(a, *c, 0, 0, 0) != 0) {
                    h = c;
                    c++;
                    g = *h;
                    c++;
                    if (func_0209814c(a, g, f, h[1], e) != 0) {
                        if (func_0209814c(a, *c, 0, 0, 0) == 0) {
                            func_020980fc(a, &b, &c);
                        }
                    } else {
                        func_02098084(a, &c);
                    }
                } else {
                    g = func_02098814(a, *c);
                    while (g-- != 0) {
                        *b++ = *c++;
                    }
                }
                break;
        }
    }
    *b = *c;
    return d;
}
