#include "main/code_020b0aa8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"

#pragma thumb off

void func_020b0bdc(Unk020b0aa8A *a, u8 *b, s32 c) {
    a->mUnk_00 = b;
    a->mUnk_04 = c;
}

s32 func_020b0bb0(Unk020b0aa8A *a) {
    Unk020b0aa8B *p = (Unk020b0aa8B *) (a->mUnk_00 + 0x80);
    s32 i = 0;
    for (; p->mUnk_00 != 0;) {
        p++;
        i++;
    }
    return i - 1;
}

s32 func_020b0b78(Unk020b0aa8A *a, s32 b) {
    Unk020b0aa8B *p = (Unk020b0aa8B *) (a->mUnk_00 + 0x80);
    Unk020b0aa8B *e = &p[b + 1];
    s32 n = e[1].mUnk_00;
    if (n == 0) {
        return a->mUnk_04 - e->mUnk_00 - 0x80;
    }
    return n - e->mUnk_00;
}

u8 *func_020b0b58(Unk020b0aa8A *a, s32 b) {
    Unk020b0aa8B *p = (Unk020b0aa8B *) (a->mUnk_00 + 0x80);
    s32 d = p[b + 1].mUnk_00;
    return (u8 *) d + (s32) p;
}

const char *func_020b0b3c(Unk020b0aa8A *a, s32 b) {
    Unk020b0aa8B *p = (Unk020b0aa8B *) (a->mUnk_00 + 0x80);
    return (const char *) &p[b + 1].pad_04[0];
}

u16 *func_020b0b28(Unk020b0aa8A *a) {
    u8 *p = a->mUnk_00 + 0x80;
    return (u16 *) (p + *(s32 *) p);
}

s32 func_020b0b0c(Unk020b0aa8A *a) {
    return func_020b0aa8(a->mUnk_00 + 0x80, a->mUnk_04 - 0x80, a->mUnk_00);
}

void *func_020b0b00(u32 a) {
    return func_020b20e8(a);
}

void func_020b0af4(void *a) {
    func_020b20b0(a);
}

s32 func_020b0aa8(u8 *a, s32 b, u8 *c) {
    func_020b7f44(func_020b0b00, func_020b0af4);
    return func_020b7ff0(a, b, c, data_020df4b8) != 0;
}
