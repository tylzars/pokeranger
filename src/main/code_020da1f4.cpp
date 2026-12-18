#include "main/code_020da1f4.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da5a4.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off

static inline u8 func_020da1f4_inline(u8 *p) {
    return *p & 0x1f;
}

// non-matching: size: the first byte load and the ands at +0x1c use r1 and r0, not r0 and r1; the loop at the end keeps
// the pointer in r2 and uses it for the add and ldrb, with no reload into r0; 4 bytes smaller
u8 func_020da1f4(Unk020da588E *a) {
    Unk020da588D *d;
    u8 r;
    u8 *q;
    u8 c;
    Unk020da1f4B w;

    d = &a->mUnk_18;
    for (;;) {
        q = a->mUnk_00.mUnk_08;
        if (q == 0 || (c = *q, (c & 0x80) != 0)) {
            func_020da5a4(func_020d9150(d, &a->mUnk_00), &a->mUnk_00);
            if (a->mUnk_00.mUnk_04 == 0) {
                func_020da9a4();
            }
            func_020d90b0(d, &a->mUnk_00);
            if (a->mUnk_00.mUnk_08 == 0) {
                continue;
            }
            break;
        }
        switch (c & 0x1f) {
            case 2:
                q = func_020d931c(q + 1, &w.mUnk_00);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 3:
                q = func_020d931c(q + 1, &w.mUnk_04);
                q = func_020d931c(q, &w.mUnk_08);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 4:
                q = func_020d931c(q + 1, &w.mUnk_0c);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 5:
                q = func_020d931c(q + 1, &w.mUnk_10);
                q = func_020d9284(q, &w.mUnk_14);
                q = func_020d9284(q, &w.mUnk_18);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 6:
                q = func_020d931c(q + 1, &w.mUnk_1c);
                q = func_020d931c(q, &w.mUnk_20);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 7:
                q = func_020d931c(q + 1, &w.mUnk_24);
                q = func_020d931c(q, &w.mUnk_28);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 8:
                q = func_020d931c(q + 1, &w.mUnk_2c);
                q = func_020d931c(q, &w.mUnk_30);
                q = func_020d931c(q, &w.mUnk_34);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 9:
                q = func_020d931c(q + 1, &w.mUnk_38);
                q = func_020d931c(q, &w.mUnk_3c);
                q = func_020d9284(q, &w.mUnk_40);
                q = func_020d9284(q, &w.mUnk_44);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 10:
                q = func_020d931c(q + 1, &w.mUnk_48);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 11:
                q = func_020d931c(q + 1, &w.mUnk_4c);
                q = func_020d931c(q, &w.mUnk_50);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 12:
                q = func_020d9284(q + 5, &w.mUnk_54);
                q = func_020d931c(q, &w.mUnk_58);
                a->mUnk_00.mUnk_08 = q;
                break;
            case 13:
                q = func_020d931c(q + 1, &w.mUnk_5c);
                a->mUnk_00.mUnk_08 = q;
                break;
            case 15:
                q = func_020d9284(q + 1, &w.mUnk_60);
                q = func_020d9284(q, &w.mUnk_64);
                q = func_020d931c(q, &w.mUnk_68);
                a->mUnk_00.mUnk_08 = q + w.mUnk_60 * 4;
                break;
            case 16:
                q = func_020d931c(q + 1, &w.mUnk_6c);
                q = func_020d931c(q, &w.mUnk_70);
                w.mUnk_78 = q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24);
                q = func_020d931c(q + 4, &w.mUnk_74);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 17:
                q = func_020d931c(q + 1, &w.mUnk_7c);
                q = func_020d931c(q, &w.mUnk_84);
                q = func_020d931c(q + 1, &w.mUnk_80);
                q = func_020d931c(q, &w.mUnk_88);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 18:
                q = func_020d931c(q + 1, &w.mUnk_8c);
                q = func_020d931c(q + 1, &w.mUnk_90);
                q = func_020d9284(q, &w.mUnk_94);
                a->mUnk_00.mUnk_08 = q + 4;
                break;
            case 19:
                q = func_020d931c(q + 1, &w.mUnk_98);
                a->mUnk_00.mUnk_08 = q;
                break;
            default:
                func_020da9a4();
                break;
        }
        break;
    }
    while ((r = func_020da1f4_inline(a->mUnk_00.mUnk_08)) == 1) {
        func_020d931c(a->mUnk_00.mUnk_08 + 1, &w.mUnk_9c);
        a->mUnk_00.mUnk_08 += w.mUnk_9c;
    }
    return r;
}
