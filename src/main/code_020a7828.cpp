#include "main/code_020a7828.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020a86a0.h"
#include "main/code_020b2bb8.h"
#include "main/code_02001650.h"
#include "main/code_02002e00.h"
#include "main/code_02007818.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"

#pragma thumb on

void func_020a7828(UnkStruct_020a7828 *a) {
    Unk020a7828B s;
    Unk020a7828D b[32];
    Unk020a7828D d[32];
    Unk020a7828C *c;
    Unk02003260A *q;
    Unk020a7828C *n2;
    Unk02001af4 *t;
    UnkStruct_020f1878 *d2;
    s32 v;
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    u32 e;
    Unk02001af4 *f;
    a->mUnk_2ea = TRUE;
    v = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d4));
    for (i = 0; i < 8; i++) {
        a->mUnk_378[i].mUnk_09 = FALSE;
    }

    s.mUnk_000 = 2;
    s.mUnk_008 = 2;
    s.mUnk_00c[0] = 0;
    s.mUnk_00c[1] = 0;
    s.mUnk_00c[2] = 0;
    s.mUnk_00c[3] = 0;
    s.mUnk_01c = 60;
    s.mUnk_014 = a->mUnk_000;
    s.mUnk_02e = 0;
    s.mUnk_030 = 0;
    s.mUnk_020[1] = 0;
    s.mUnk_020[2] = 0;
    s.mUnk_020[3] = 0;
    s.mUnk_020[4] = 0;
    s.mUnk_020[5] = 0;
    s.mUnk_020[6] = 0;
    s.mUnk_020[7] = 0;
    s.mUnk_020[8] = 0;
    s.mUnk_020[9] = 0;
    s.mUnk_020[10] = 0;
    s.mUnk_020[11] = 1;
    s.mUnk_020[13] = a->mUnk_2e4;
    s.mUnk_018 = 0;
    s.mUnk_020[12] = 0;
    if (a->mUnk_00c == 20 || a->mUnk_00c == 21 || a->mUnk_00c == 23) {
        s.mUnk_020[10] = 1;
    }
    func_02070884(data_020f4724,
                  *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d0)));
    func_02070878(data_020f4724,
                  *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d0)));
    func_0207082c(data_020f4724, 0);
    func_02070820(data_020f4724, 0);
    func_02070814(data_020f4724, 0);
    c = a->mUnk_014;
    while (c->mUnk_00 != 3) {
// runs the set-up commands up to the start command, then creates the map
        switch (c->mUnk_00) {
            case 1:
                s.mUnk_000 = c->mUnk_04;
                c++;
                break;

            case 21:
                if (c->mUnk_02 == 17) {
                    data_020f1878->mUnk_1c.mUnk_00 = 1;
                    data_020f1878->mUnk_54.mUnk_00 = 1;
                } else if (c->mUnk_02 == 16) {
                    d2 = data_020f1878;
                    t = &d2->mUnk_1c;
                    t->mUnk_01 = (d2->mUnk_1c.mUnk_00 = 0);
                    d2 = data_020f1878;
                    f = &d2->mUnk_54;
                    t = f;
                    t->mUnk_01 = (f->mUnk_00 = 0);
                } else if (c->mUnk_02 == 80) {
                    data_020f1878->mUnk_1c.mUnk_01 = 1;
                    data_020f1878->mUnk_54.mUnk_01 = 1;
                }
                c++;
                break;

            case 28:
                if (c->mUnk_02 == 77) {
                    a->mUnk_2e0 = c->mUnk_08;
                } else if (c->mUnk_02 == 78) {
                    a->mUnk_2e0 = 0x11000;
                }
                c++;
                break;

            case 11:
                if (c->mUnk_02 == 16) {
                    a->mUnk_2eb = TRUE;
                    a->mUnk_2ec = FALSE;
                    s.mUnk_01c = c->mUnk_04 * 60;
                } else if (c->mUnk_02 == 17) {
                    a->mUnk_2eb = FALSE;
                    a->mUnk_2ec = FALSE;
                    s.mUnk_01c = 0x1734;
                } else if (c->mUnk_02 == 62) {
                    a->mUnk_2eb = TRUE;
                    a->mUnk_2ec = TRUE;
                    s.mUnk_01c = c->mUnk_04 * 60;
                    s.mUnk_020[1] = 1;
                }
                c++;
                break;

            case 27:
                if (c->mUnk_02 == 16) {
                    s.mUnk_020[3] = 1;
                } else {
                    s.mUnk_020[3] = 0;
                }
                c++;
                break;

            case 15:
                if (c->mUnk_02 == 16) {
                    a->mUnk_2ed = TRUE;
                    k = c->mUnk_04;
                    if (k <= 0) {
                        k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d8));
                    }
                    func_0207089c(data_020f4724, k, k);
                } else if (c->mUnk_02 == 17) {
                    a->mUnk_2ed = FALSE;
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
                break;

            case 16:
                if (c->mUnk_02 == 16) {
                    s.mUnk_020[6] = 1;
                    a->mUnk_2ee = TRUE;
                } else if (c->mUnk_02 == 17) {
                    s.mUnk_020[6] = 0;
                    a->mUnk_2ee = FALSE;
                }
                c++;
                break;

            case 12:
                if (c->mUnk_02 == 2 || c->mUnk_02 == 35) {
                    n = PickTrialSpawns(a, c->mUnk_02, c->mUnk_04, b, c->mUnk_0c);
                    for (j = 0; j < n; j++) {
                        if (s.mUnk_02e < 8) {
                            s.mUnk_034[s.mUnk_02e].mUnk_00 = b[j].mUnk_00;
                            s.mUnk_034[s.mUnk_02e].mUnk_18 = b[j].mUnk_04;
                            s.mUnk_034[s.mUnk_02e].mUnk_1a = b[j].mUnk_08 * 60;
                            s.mUnk_034[s.mUnk_02e].mUnk_04 = 0;
                            s.mUnk_034[s.mUnk_02e].mUnk_08 = func_020b2bb8(&a->mUnk_004, 96) << 9;
                            s.mUnk_034[s.mUnk_02e].mUnk_0c = 0;
                            s.mUnk_034[s.mUnk_02e].mUnk_10 = func_020b2bb8(&a->mUnk_004, 64) << 9;
                            s.mUnk_034[s.mUnk_02e].mUnk_14 = 0x3244;
                            s.mUnk_034[s.mUnk_02e].mUnk_1c = 0;
                            s.mUnk_02e++;
                        }
                    }

                } else if (c->mUnk_02 == 52) {
                    if (c->mUnk_08 > 0) {
                        a->mUnk_33c = data_020f4fbc->mUnk_14 + (c->mUnk_04 - 1000);
                        a->mUnk_340 = 0;
                        a->mUnk_342 = c->mUnk_08;
                    } else {
                        a->mUnk_33c = NULL;
                    }
                } else if (c->mUnk_02 == 37) {
                    if (c->mUnk_08 > 0) {
                        e = c->mUnk_04;
                        a->mUnk_360 = data_020f4fbc->mUnk_14 + (e - 1000);
                        a->mUnk_364 = c->mUnk_08;
                        a->mUnk_366 = c->mUnk_0c;
                    } else {
                        a->mUnk_360 = NULL;
                    }
                } else if (c->mUnk_02 == 30) {
                    n = PickTrialSpawns(a, c->mUnk_02, c->mUnk_04, d, c->mUnk_0c);
                    for (j = 0; j < n; j++) {
                        if (s.mUnk_02e < 32) {
                            s.mUnk_134[s.mUnk_030].mUnk_00 = d[j].mUnk_00;
                            s.mUnk_134[s.mUnk_030].mUnk_04 = (c->mUnk_04 == 236) ? (1) : (0);
                            s.mUnk_134[s.mUnk_030].mUnk_06 = -1;
                            s.mUnk_030++;
                        }
                    }

                } else if (c->mUnk_02 == 31) {
                    if (s.mUnk_02e != 0) {
                        s.mUnk_034[s.mUnk_02e - 1].mUnk_08 = c->mUnk_04 << 9;
                        s.mUnk_034[s.mUnk_02e - 1].mUnk_0c = c->mUnk_08 << 9;
                        s.mUnk_034[s.mUnk_02e - 1].mUnk_10 = -c->mUnk_0c << 9;
                    }
                } else if (c->mUnk_02 == 32) {
                } else if (c->mUnk_02 == 33) {
                    a->mUnk_344 = c->mUnk_04;
                    a->mUnk_346 = c->mUnk_08;
                    a->mUnk_348 = c->mUnk_0c;
                    a->mUnk_370 = 0;
                } else if (c->mUnk_02 == 38) {
                    a->mUnk_338 = c->mUnk_04;
                }
                c++;
                break;

            case 17:
                if (c->mUnk_02 == 16) {
                    s.mUnk_020[5] = 1;
                } else if (c->mUnk_02 == 17) {
                    s.mUnk_020[5] = 0;
                }
                c++;
                break;

            case 25:
                if (c->mUnk_02 == 70) {
                    if (c->mUnk_04 > 0) {
                        v = c->mUnk_04;
                    }
                } else if (c->mUnk_02 == 74) {
                    s.mUnk_020[4] = 1;
                } else if (c->mUnk_02 == 75) {
                    s.mUnk_020[4] = 0;
                } else if (c->mUnk_02 == 71) {
                    func_0207082c(data_020f4724, c->mUnk_04);
                    func_02070820(data_020f4724, c->mUnk_08);
                } else if (c->mUnk_02 == 72) {
                    func_02070814(data_020f4724, c->mUnk_04);
                }
                c++;
                break;

            case 26:
                if (c->mUnk_02 == 53) {
                    s.mUnk_020[2] = 0;
                } else if (c->mUnk_04 == 52) {
                    s.mUnk_020[2] = 1;
                }
                c++;
                break;

            case 23:

            case 24:
                i = c->mUnk_00 - 22;
                if (c->mUnk_02 == 66) {
                    a->mUnk_378[i - 1].mUnk_09 = TRUE;
                }
                c++;
                break;

            default:
                n2 = ExecTrialCommand(a, c);
                if (c != n2) {
                    c = n2;
                } else {
                    n2 = ExecTrialMapCommands(a, c);
                    if (c != n2) {
                        c = n2;
                    } else {
                        c++;
                    }
                }
                break;
        }
    }

    a->mUnk_018 = c;
    if (a->mUnk_2fc != -1) {
        func_02070884(data_020f4724, a->mUnk_2fc);
    }
    if (a->mUnk_300 != -1) {
        s.mUnk_01c = a->mUnk_300;
    }
    a->mUnk_318 = (UnkStruct_0204774c *) func_0204774c(data_020f44bc, (Unk0204efa8A *) &s);
    a->mUnk_318->func_v46(v);
    a->mUnk_374 = s.mUnk_02e;
    j = 0;
    q = *a->mUnk_318->func_v10();
    while (q != NULL) {
        k = a->mUnk_374 - j - 1;
        SetCharacterHandle(&a->mUnk_378[k].mUnk_00, q);
        a->mUnk_378[k].mUnk_08 = FALSE;
        if (a->mUnk_378[k].mUnk_09 != 0) {
            func_02002e00(data_020f1884, q);
            a->mUnk_378[k].mUnk_0c = q->vfunc_130()->x;
            a->mUnk_378[k].mUnk_10 = q->vfunc_130()->z;
        }
        j++;
        q = (Unk02003260A *) q->mUnk_490;
    }

    a->mUnk_2f5 = TRUE;
}

#pragma thumb off
