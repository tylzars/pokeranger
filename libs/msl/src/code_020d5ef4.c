#include "code_020d5ef4.h"

void func_020d5fb0(Unk020d5ef4 *a);
void func_020d68a4(Unk020d5ef4 *a, s32 b);

void func_020d5ef4(Unk020d5ef4B *a, s32 b, s32 c, Unk020d5ef4 *d) {
    s32 n;
    s32 i;

    n = a->mUnk_02;
    func_020d5fb0(d);
    if (d->mUnk_05[0] > 9) {
        return;
    }
    if (n > 32) {
        n = 32;
    }
    func_020d68a4(d, n);
    while (d->mUnk_04 < n) {
        d->mUnk_05[d->mUnk_04++] = 0;
    }
    d->mUnk_02 = d->mUnk_02 - (d->mUnk_04 - 1);
    for (i = 0; i < d->mUnk_04; i++) {
        d->mUnk_05[i] += 0x30;
    }
}
