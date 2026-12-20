#include "main/code_020a7f7c.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02007010.h"
#include "main/code_01ff8000.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"

#pragma thumb on

// non-matching: size, frame: the frame is 16 bytes smaller; 10 constant 1 words are stored to stack slots before the
// loop where 19 are, and the four add r1, sp, #N addresses of the Vec3 locals are loaded from stack slots at +28..+40;
// r1/r2 swapped at the virtual calls
Unk020a7828C *func_020a7f7c(UnkStruct_020a7828 *a, Unk020a7828C *c) {
    Unk020a7828B s;
    Unk020a7828D b[32];
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    s32 v;
    s32 n;
    s32 j;
    s32 k;
    s32 m;
    s32 l;

    v = 1;
    s.mUnk_02e = 0;
    s.mUnk_030 = 0;
    s.mUnk_020[0] = v;
    s.mUnk_020[4] = 0;
    s.mUnk_020[8] = 0;
    s.mUnk_020[7] = 0;
    s.mUnk_020[9] = 0;
    s.mUnk_020[10] = 0;
    s.mUnk_018 = 0;
    s.mUnk_020[12] = 0;
    while (v) {
        switch (c->mUnk_00) {
            case 12:
                if (c->mUnk_02 == 2 || c->mUnk_02 == 35) {
                    n = func_020a7420(a, c->mUnk_02, c->mUnk_04, b, c->mUnk_0c);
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
                        a->mUnk_33c = 0;
                    }
                } else if (c->mUnk_02 == 37) {
                    if (c->mUnk_08 > 0) {
                        a->mUnk_360 = data_020f4fbc->mUnk_14 + (c->mUnk_04 - 1000);
                        a->mUnk_364 = c->mUnk_08;
                        a->mUnk_366 = c->mUnk_0c;
                    } else {
                        a->mUnk_360 = 0;
                    }
                } else if (c->mUnk_02 == 30) {
                    m = func_020a7420(a, c->mUnk_02, c->mUnk_04, b, c->mUnk_0c);
                    for (j = 0; j < m; j++) {
                        if (s.mUnk_02e < 32) {
                            s.mUnk_134[s.mUnk_030].mUnk_00 = b[j].mUnk_00;
                            s.mUnk_134[s.mUnk_030].mUnk_04 = c->mUnk_04 == 236 ? 1 : 0;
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
                } else if (c->mUnk_02 == 34) {
                    if (c->mUnk_04 == 0) {
                        a->mUnk_318->func_v20();
                    } else {
                        a->mUnk_318->func_v19();
                    }
                } else if (c->mUnk_02 == 38) {
                    a->mUnk_338 = c->mUnk_04;
                }
                c++;
                break;
            case 22:
                if (c->mUnk_02 == 62) {
                    v0 = a->mUnk_318->mUnk_19ec;
                    v0.x += (c->mUnk_04 + 128) << 9;
                    v0.z += (96 - c->mUnk_08) << 9;
                    func_0200702c(&a->mUnk_01c, &v0);
                    a->mUnk_01c.mUnk_80 = 0;
                    a->mUnk_01c.mUnk_84 &= ~1;
                    func_02007088(&a->mUnk_01c);
                    func_01ff8b04(&a->mUnk_01c);
                    a->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    a->mUnk_2d8 = 60;
                } else if (c->mUnk_02 == 63) {
                    v1 = a->mUnk_318->mUnk_19ec;
                    v1.x += (c->mUnk_04 + 128) << 9;
                    v1.z += (96 - c->mUnk_08) << 9;
                    func_0200702c(&a->mUnk_01c, &v1);
                    a->mUnk_01c.mUnk_80 = -0x8000;
                    a->mUnk_01c.mUnk_84 &= ~1;
                    func_02007088(&a->mUnk_01c);
                    func_01ff8b04(&a->mUnk_01c);
                    a->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    a->mUnk_2d8 = 60;
                } else if (c->mUnk_02 == 64) {
                    v2 = a->mUnk_318->mUnk_19ec;
                    v2.x += (c->mUnk_04 + 128) << 9;
                    v2.z += (96 - c->mUnk_08) << 9;
                    func_0200702c(&a->mUnk_01c, &v2);
                    a->mUnk_01c.mUnk_80 = 0x4000;
                    a->mUnk_01c.mUnk_84 &= ~1;
                    func_02007088(&a->mUnk_01c);
                    func_01ff8b04(&a->mUnk_01c);
                    a->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    a->mUnk_2d8 = 60;
                } else if (c->mUnk_02 == 65) {
                    v3 = a->mUnk_318->mUnk_19ec;
                    v3.x += (c->mUnk_04 + 128) << 9;
                    v3.z += (96 - c->mUnk_08) << 9;
                    func_0200702c(&a->mUnk_01c, &v3);
                    a->mUnk_01c.mUnk_80 = -0x4000;
                    a->mUnk_01c.mUnk_84 &= ~1;
                    func_02007088(&a->mUnk_01c);
                    func_01ff8b04(&a->mUnk_01c);
                    a->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    a->mUnk_2d8 = 60;
                } else if (c->mUnk_02 == 17) {
                    a->mUnk_01c.mUnk_84 |= 1;
                }
                c++;
                break;
            case 17:
                if (c->mUnk_02 == 16) {
                    a->mUnk_318->func_v45(1);
                    a->mUnk_318->func_v54(0);
                } else if (c->mUnk_02 == 17) {
                    a->mUnk_318->func_v45(0);
                    a->mUnk_318->func_v54(1);
                }
                c++;
                break;
            case 25:
                if (c->mUnk_02 == 70) {
                    l = c->mUnk_04;
                    if (l == 0) {
                        l = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_000] * 0x9f0 + 0x60d4);
                    }
                    a->mUnk_318->func_v46(l);
                } else if (c->mUnk_02 == 74) {
                    a->mUnk_318->func_v49(1);
                } else if (c->mUnk_02 == 75) {
                    a->mUnk_318->func_v49(0);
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
                    a->mUnk_318->func_v47(0);
                } else if (c->mUnk_02 == 52) {
                    a->mUnk_318->func_v47(1);
                }
                c++;
                break;
            case 30:
                if (c->mUnk_02 == 81) {
                    if (a->mUnk_2f2 == 0) {
                        a->mUnk_318->func_v65();
                        a->mUnk_2f2 = 1;
                        v = 0;
                    } else if (a->mUnk_318->func_v66() != 0) {
                        a->mUnk_336 = 1;
                        v = 0;
                    } else {
                        a->mUnk_2f2 = 0;
                        c++;
                    }
                } else if (c->mUnk_02 == 5 || c->mUnk_02 == 82) {
                    if (a->mUnk_2f2 == 0) {
                        if (c->mUnk_02 == 5) {
                            k = 13;
                        } else if (c->mUnk_02 == 82) {
                            k = 14;
                        }
                        a->mUnk_318->func_v67(k);
                        a->mUnk_2f2 = 1;
                        v = 0;
                    } else if (a->mUnk_318->func_v68() != 0) {
                        a->mUnk_336 = 1;
                        v = 0;
                    } else {
                        a->mUnk_2f2 = 0;
                        c++;
                    }
                }
                break;
            default:
                v = 0;
                break;
        }
    }
    if (s.mUnk_02e != 0 || s.mUnk_030 != 0) {
        a->mUnk_318->func_v43(&s);
        a->mUnk_368 += s.mUnk_02e;
    }
    return c;
}

#pragma thumb off
