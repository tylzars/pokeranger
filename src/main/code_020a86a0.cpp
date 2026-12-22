#include "main/code_020a86a0.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_02001650.h"
#include "main/code_02088c34.h"
#include "main/code_02074ad4.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_02098a3c.h"
#include "main/code_02001afc.h"
#include "main/code_02070808.h"
#include "main/code_0209abc0.h"

#pragma thumb on

Unk020a7828C *func_020a86a0(UnkStruct_020a7828 *a, Unk020a7828C *c) {
    s32 k;
    s32 i;
    UnkStruct_0204774c *q;
    UnkStruct_020f1878 *d;
    Unk02001af4 *t;
    Unk02001af4 *b;
    Unk02001af4 *e;
    Unk02001af4 *f;
    switch (c->mUnk_00) {
        case 3:
            a->mUnk_2f4 = 1;
            if (c->mUnk_02 == 3) {
                a->mUnk_32c = 8;
                a->mUnk_324 = c->mUnk_04;
            } else if (c->mUnk_02 == 79) {
                a->mUnk_32c = 9;
                a->mUnk_324 = 0;
            } else if (c->mUnk_02 == 4) {
                a->mUnk_32c = 1;
                a->mUnk_324 = 0;
            } else {
                a->mUnk_32c = 0;
            }
            a->mUnk_330 = 0;
            c++;
            break;

        case 4:
            if (c->mUnk_02 == 7) {
                a->mUnk_330 = c->mUnk_04;
                a->mUnk_332 = 0;
            } else if (c->mUnk_02 == 8) {
                a->mUnk_330 = 0;
                a->mUnk_332 = 1;
            } else if (c->mUnk_02 == 17) {
                a->mUnk_330 = 0;
                a->mUnk_332 = 0;
            }
            c++;
            break;

        case 5:
            a->mUnk_336 = c->mUnk_04;
            c++;
            break;

        case 6:
            if (c->mUnk_02 == 9) {
                a->mUnk_2ef = 1;
            } else if (c->mUnk_02 == 10) {
                a->mUnk_2f0 = 1;
            } else if (c->mUnk_02 == 13) {
                a->mUnk_010 = c->mUnk_04;
                a->mUnk_2f1 = 1;
            } else if (c->mUnk_02 == 12) {
                a->mUnk_2f1 = 1;
            }
            break;

        case 7:

        case 8:
            func_020a71a4(a, c->mUnk_00, c->mUnk_02, c->mUnk_04, c->mUnk_08, c->mUnk_0c);
            c++;
            break;

        case 10:
            c++;
            break;

        case 11:
            if (c->mUnk_02 == 16) {
                a->mUnk_2eb = 1;
                a->mUnk_2ec = 0;
                a->mUnk_318->func_v31(c->mUnk_04 * 60);
                a->mUnk_318->func_v27(0);
            } else if (c->mUnk_02 == 17) {
                a->mUnk_2eb = 0;
                a->mUnk_2ec = 0;
            } else if (c->mUnk_02 == 62) {
                a->mUnk_2eb = 0;
                a->mUnk_2ec = 1;
                a->mUnk_318->func_v31(c->mUnk_04 * 60);
                a->mUnk_318->func_v27(1);
            }
            c++;
            break;

        case 15:
            if (c->mUnk_02 == 16) {
                a->mUnk_2ed = 1;
                k = c->mUnk_04;
                if (k <= 0) {
                    k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d8));
                }
                func_02070884(data_020f4724, k);
                func_02070878(data_020f4724, k);
            } else if (c->mUnk_02 == 17) {
                a->mUnk_2ed = 0;
            } else if (c->mUnk_02 == 91) {
                k = c->mUnk_04;
                if (k == 0) {
                    k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d8));
                }
                func_02070878(data_020f4724, k);
            } else if (c->mUnk_02 == 76) {
                k = c->mUnk_04;
                if (k == 0) {
                    k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d0));
                }
                func_02070884(data_020f4724, k);
            }
            c++;

        case 2:
            if (c->mUnk_02 != 21 && c->mUnk_02 != 9 && c->mUnk_02 != 10) {
                if (c->mUnk_02 == 22) {
                    func_0209ac38(6, c->mUnk_04, 0, 0, 0, 0);
                    q = a->mUnk_318;
                    q->mUnk_1a1c = 3;
                    q->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(a->mUnk_000, 0);
                    data_020f18c8->vfunc_44(a->mUnk_000, 0);
                } else if (c->mUnk_02 == 23) {
                    func_0209abe0(6);
                    q = a->mUnk_318;
                    q->mUnk_1a1c = 1;
                    q->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(a->mUnk_000, 1);
                    data_020f18c8->vfunc_44(a->mUnk_000, 1);
                }
            }
            c++;
            break;

        case 23:

        case 24:
            i = c->mUnk_00 - 22;
            if (c->mUnk_02 == 66) {
                func_020a8df0(a, a->mUnk_318, i);
            } else if (c->mUnk_02 == 67) {
                func_020a8d60(a, a->mUnk_318, i, c->mUnk_04, c->mUnk_08, c->mUnk_0c);
            } else if (c->mUnk_02 == 68) {
                func_020a8d10(a, a->mUnk_318, i);
            } else if (c->mUnk_02 == 69) {
                func_020a8cb4(a, a->mUnk_318, i, c->mUnk_04);
            }
            c++;
            break;

        case 21:
            if (c->mUnk_02 == 17) {
                data_020f1878->mUnk_1c.mUnk_00 = 1;
                data_020f1878->mUnk_54.mUnk_00 = 1;
            } else if (c->mUnk_02 == 16) {
                d = data_020f1878;
                t = &d->mUnk_1c;
                t->mUnk_01 = (d->mUnk_1c.mUnk_00 = 0);
                d = data_020f1878;
                t = &d->mUnk_54;
                f = t;
                t->mUnk_01 = (f->mUnk_00 = 0);
            } else if (c->mUnk_02 == 80) {
                data_020f1878->mUnk_1c.mUnk_01 = 1;
                data_020f1878->mUnk_54.mUnk_01 = 1;
            } else if (c->mUnk_02 == 60) {
                a->mUnk_2e7 = 0;
                func_0200188c(data_020f1878, 0);
                d = data_020f1878;
                t = &d->mUnk_1c;
                t->mUnk_01 = (d->mUnk_1c.mUnk_00 = 0);
                d = data_020f1878;
                t = &d->mUnk_54;
                e = t;
                t->mUnk_01 = (e->mUnk_00 = 0);
            } else if (c->mUnk_02 == 61) {
                a->mUnk_2e7 = 1;
                a->mUnk_2e8 = 1;
                func_0200188c(data_020f1878, 1);
                func_02001870(data_020f1878, c->mUnk_04);
                d = data_020f1878;
                t = &d->mUnk_1c;
                t->mUnk_01 = (d->mUnk_1c.mUnk_00 = 0);
                d = data_020f1878;
                t = &d->mUnk_54;
                b = t;
                t->mUnk_01 = (b->mUnk_00 = 0);
            }
            c++;
            break;

        case 28:
            if (c->mUnk_02 == 77) {
                data_020f18c8->vfunc_84(c->mUnk_08, c->mUnk_0c);
            } else if (c->mUnk_02 == 78) {
                data_020f18c8->vfunc_85(c->mUnk_04);
            }
            c++;
            break;

        case 29:
            if (c->mUnk_02 == 79) {
                while ((c - 1)->mUnk_00 != 3) {
                    c--;
                }
            }
            break;

        case 31:
            if (c->mUnk_02 == 16) {
                a->mUnk_318->func_v72(0);
            } else if (c->mUnk_02 == 17) {
                a->mUnk_318->func_v72(1);
            }
            c++;
            break;

        case 32:
            if (c->mUnk_02 == 16) {
                a->mUnk_318->func_v76(1);
            } else if (c->mUnk_02 == 17) {
                a->mUnk_318->func_v76(0);
            }
            c++;
            break;
    }

    return c;
}

#pragma thumb off
