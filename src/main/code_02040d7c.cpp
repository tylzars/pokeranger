#include "main/code_02040d7c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"

// non-matching: size, frame: push {r4, r5, lr} vs push {r4, lr}; sub sp #28 vs #24; the first parameter in r5 vs r4;
// the stack address in r4 vs add r2, sp, #0 near the end; 4 bytes larger
void func_02040d7c(Vec3 *o, UnkStruct_020346f0 *a) {
    Vec3 b;
    Vec3 c;
    Vec3 *p;

    p = &b;
    if (a->mUnk_4a0 == 0) {
        b = *func_02044934();
    } else {
        c = func_0205683c(&a->mUnk_2f8);
        b = c;
        b.x = b.x + 0x10000;
        b.z = b.z + 0xc000;
    }
    *o = *p;
}
