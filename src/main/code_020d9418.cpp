#include "main/code_020d9418.h"
#include "main/code_020d91e8.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *func_020d9828(Unk020da588D *a, Unk020da588B *b) {
    Unk020da588E c;
    s32 d;
    u8 *e;
    u32 *f;
    u8 g;

    c.mUnk_00 = *b;
    c.mUnk_18 = *a;
    g = GetCurrentCode(&c);
    while (1) {
        switch (g) {
            case 13:
                goto done;
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 15:
            case 16:
            case 17:
            case 18:
                break;
            case 1:
            case 14:
            default:
                func_020da9a4();
                goto done;
        }
        g = func_020da1f4(&c);
    }
done:
    func_020d931c(c.mUnk_00.mUnk_08 + 1, &d);
    e = (u8 *) c.mUnk_18.mUnk_18 + d;
    f = (u32 *) e;
    a->mUnk_00 = f[1];
    a->mUnk_04 = f[0];
    a->mUnk_08 = 0;
    a->mUnk_0c = (u32) e;
    return e;
}

s32 func_020d97a4(u32 a, Unk020d9560 *b) {
    Unk020d97a4 c;
    u8 *f;
    u32 d;

    f = b->mUnk_0c;
    for (d = 0; d < b->mUnk_00; d++) {
        c.mUnk_00 = f[0] | f[1] << 8 | f[2] << 16 | f[3] << 24;
        if (func_020da798((const u8 *) a, (const u8 *) c.mUnk_00, &c.mUnk_04) != 0) {
            return 1;
        }
        f += 4;
    }
    return 0;
}

void func_020d973c(Unk020da588D *a, Unk020da588B *b, Unk020d9560 *c, u8 *d) {
    u32 *e;

    func_020d9978(a, b, d);
    e = (u32 *) ((u8 *) a->mUnk_18 + c->mUnk_08);
    e[0] = a->mUnk_04;
    e[1] = a->mUnk_00;
    e[2] = a->mUnk_08;
    e[5] = (u32) d;
    RestoreSavedRegistersAndJump(a, b, b->mUnk_00 + c->mUnk_04);
}

// non-matching: size, frame: the adds forming local addresses before the loop come in the order sp+12, 16, 20, 4, 8,
// not sp+4, 8, 12, 16, 20; the case bodies end in a different branch layout; 12 bytes larger
u8 *func_020d9560(Unk020da588D *a, Unk020da588B *b, u32 *c) {
    u8 *k;
    Unk020da588 e;
    Unk020d9560 h;
    Unk020da588E d;
    u8 g;

    d.mUnk_00 = *b;
    d.mUnk_18 = *a;
    g = GetCurrentCode(&d);
    while (1) {
        switch (g) {
            case 12:
                k = d.mUnk_00.mUnk_08;
                e.mUnk_00 = k[1] | k[2] << 8 | k[3] << 16 | k[4] << 24;
                func_020d931c(func_020d9284(k + 5, &e.mUnk_04), (s32 *) &e.mUnk_08);
                if (func_020da798((const u8 *) a->mUnk_00, (const u8 *) e.mUnk_00, c) != 0) {
                    return d.mUnk_00.mUnk_08;
                }
                break;
            case 15:
                h.mUnk_0c = func_020d931c(func_020d9284(func_020d9284(d.mUnk_00.mUnk_08 + 1, &h.mUnk_00), &h.mUnk_04),
                                          (s32 *) &h.mUnk_08);
                if (func_020d97a4(a->mUnk_00, &h) == 0) {
                    func_020d973c(a, b, &h, d.mUnk_00.mUnk_08);
                }
                break;
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 13:
            case 16:
            case 17:
            case 18:
            case 19:
                break;
            case 1:
            case 14:
            default:
                func_020da9a4();
                return d.mUnk_00.mUnk_08;
        }
        g = func_020da1f4(&d);
    }
}

void func_020d94f8(Unk020da588D *a, s32 b, u32 c) {
    u8 *d;
    u32 *e;

    d = (u8 *) a->mUnk_18;
    e = (u32 *) (d + b);
    *(u32 *) (d + b) = a->mUnk_04;
    e[1] = a->mUnk_00;
    e[2] = a->mUnk_08;
    if (*(u8 *) a->mUnk_00 != '*') {
        e[3] = a->mUnk_04 + c;
        return;
    }
    e[3] = (u32) (e + 4);
    e[4] = *(u32 *) a->mUnk_04 + c;
}

void func_020d9418(Unk020da588D *a) {
    Unk020da588B b;
    Unk020da588 c;
    u32 d;
    u8 *e;

    func_020da5a4(a->mUnk_10, &b);
    if (b.mUnk_04 == 0) {
        func_020da9a4();
    }
    func_020d90b0(a, &b);
    if (a->mUnk_00 != 0) {
        a->mUnk_0c = 0;
    } else {
        a->mUnk_0c = (u32) func_020d9828(a, &b);
    }
    e = func_020d9560(a, &b, &d);
    c.mUnk_00 = e[1] | e[2] << 8 | e[3] << 16 | e[4] << 24;
    func_020d931c(func_020d9284(e + 5, &c.mUnk_04), (s32 *) &c.mUnk_08);
    func_020d9978(a, &b, e);
    func_020d94f8(a, c.mUnk_08, d);
    RestoreSavedRegistersAndJump(a, &b, (u32) b.mUnk_00 + c.mUnk_04);
}
