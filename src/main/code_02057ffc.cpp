#include "main/code_02057ffc.h"
#include "main/code_020b132c.h"

#pragma thumb off

// non-matching: size, frame: sub sp, sp, #40 in place of #48; the Vec3 locals sit at other offsets and the word loads
// and stores of the first copy come in a different order; 4 bytes smaller
void func_02057ffc(s32 *a, Unk02040018E *b, Vec3 *c) {
    s32 g;
    s32 h;
    Vec3 d;
    Vec3 f;
    Vec3 e = b->mUnk_19ec;

    d = *c;
    f = e;
    func_020b141c(&d, &f);
    g = d.x >> 12;
    h = d.z >> 12;
    a[0] = g;
    a[1] = h;
}
