#include "main/code_02098084.h"
#include "main/code_0209814c.h"
#include "main/code_02098814.h"

#pragma thumb on

void func_02098084(void *a, u16 **b) {
    s32 d = 0;
    s32 z = d;
    while (d == 0) {
        if (func_0209814c(a, **b, z, z, z)) {
            u16 v = **b;
            switch (v) {
                case 0xff27:
                    *b += 4;
                    break;
                case 0:
                case 0xff20:
                    d = 1;
                    break;
                default:
                    *b += 2;
                    break;
            }
        } else {
            d = 1;
        }
    }
    d = 0;
    while (!func_0209814c(a, **b, d, d, d)) {
        *b += 1;
    }
}

void func_020980fc(void *a, u16 **b, u16 **c) {
    s32 z = 0;
    while (!func_0209814c(a, **c, z, z, z)) {
        s32 i;
        s32 n;
        n = func_02098814(a, **c);
        for (i = z; i < n; i++) {
            **b = **c;
            *b += 1;
            *c += 1;
        }
    }
}
