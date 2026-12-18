#include "code_020c141c.h"

#pragma thumb on
// non-matching: order: stores are str r1,[r0]; str r2,[r0,#12]; str r1,[r0,#4]; str r1,[r0,#8] instead of stmia
// r0!,{r1}; str r2,[r0,#8]; stmia r0!,{r1,r2}
void func_020c141c(s32 *a, s32 b, s32 c) {
    a[0] = b;
    a[3] = c;
    a[1] = 0;
    a[2] = 0;
}
#pragma thumb off
