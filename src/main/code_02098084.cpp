#include "main/code_02098084.h"
#include "main/code_0209814c.h"
#include "main/code_02098814.h"

#pragma thumb on

// non-matching: order: the block with movs r4, #1 for the zero and 0xff20 cases comes after the add #8 block and before
// the add #4 block; the branches at +0x28, +0x2e and +0x34 go to other offsets
void func_02098084(void *a, u16 **b) {
    s32 d = 0;
    s32 z = d;
    while (d == 0) {
        if (func_0209814c(a, **b, z, z, z)) {
            u16 v = **b;
            if (v != 0 && v != 0xff20) {
                if (v == 0xff27) {
                    *b += 4;
                } else {
                    *b += 2;
                }
            } else {
                d = 1;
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
