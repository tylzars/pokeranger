#include "main/code_020a604c.h"
#include "main/code_020a5df4.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a86a0.h"
#include "main/code_020a7f7c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ccc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02007484.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201f8d4.h"
#include "main/code_02062000.h"
#include "main/code_020621d8.h"
#include "main/code_02066774.h"
#include "main/code_02070808.h"
#include "main/code_020707e8.h"
#include "main/code_0209abc0.h"
#include "main/code_02053f40.h"
#include "main/code_02074ad4.h"
#include "code_020cbe2c.h"
#include "code_020be510.h"
#include "code_020c0f94.h"
#include "file_archive_access_7.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_02007bc4.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_020147d4.h"
#include "main/code_020701e4.h"
#include "code_020c10a8.h"

#pragma thumb on

void func_020a604c(Unk020f4fb4 *a) {
    a->mUnk_08 = func_020b20e8(0x20e0);
    a->mUnk_04 = NNS_SndHeapCreate((void *) (((u32) a->mUnk_08 + 31) & ~31), 0x20c0);
    func_020c1204(10, a->mUnk_04);
    func_020c0fac((NNSSndStrmPlayer **) a);
    a->mUnk_0c = 0;
}

static inline s32 func_020a6084_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk020f4fb4 *func_020a6084(Unk020f4fb4 *a) {
    FSFile f;
    func_020cbe2c(&f);
    data_020f4fb4 = a;
    a->mUnk_0c = -1;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0x7f;
    a->mUnk_04 = 0;
    func_020a604c(a);
    if (func_020a6084_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

void func_020a60cc(void *a, s32 b) {
    func_020a5f58(data_020f4fb4, b);
}

s32 func_020a60dc(void *a) {
    return func_020a5f7c(data_020f4fb4);
}

void func_020a60ec(void *a, s32 b, s32 c) {
    func_020a5fa8(data_020f4fb4, b, c);
}

UnkStruct_0204774c *func_020a60fc(UnkStruct_020a7828 *a) {
    return a->mUnk_318;
}

void func_020a6108(UnkStruct_020a7828 *a) {
    s32 r = 0;
    if (a->mUnk_34a > 0) {
        if (a->mUnk_34c != 0) {
            a->mUnk_34c--;
        } else {
            Unk020f4724 *d = data_020f4724;
            if (d->mUnk_204 == d->mUnk_0b4.mUnk_104) {
                a->mUnk_34a = 0;
                a->mUnk_34c = 0;
                r = 1;
            } else {
                func_02070838(data_020f4724);
                a->mUnk_350.func_v2(0x3a);
                a->mUnk_34a--;
                a->mUnk_34c = 10;
                r = 1;
            }
        }
    }
    if (r != 0) {
        if (a->mUnk_34a > 0) {
            if (a->mUnk_34d == 0) {
                func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                a->mUnk_34d = 1;
            }
        } else if (a->mUnk_34d != 0) {
            func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
            a->mUnk_34d = 0;
        }
    }
}

void func_020a61c0(UnkStruct_020a7828 *a, Unk02003260A *b, u8 c) {
    a->mUnk_5b0[a->mUnk_5ac].mUnk_00 = b->vfunc_10();
    a->mUnk_5b0[a->mUnk_5ac].mUnk_04 = b->vfunc_1c();
    a->mUnk_5b0[a->mUnk_5ac].mUnk_08 = c;
    a->mUnk_5ac++;
    if (a->mUnk_5ac == 32) {
        a->mUnk_5ac = 0;
    }
}

void func_020a6224(UnkStruct_020a7828 *a) {
    s32 i;
    a->mUnk_5ac = 0;
    for (i = 0; i < 32; i++) {
        a->mUnk_5b0[i].mUnk_00 = 0;
        a->mUnk_5b0[i].mUnk_04 = 0;
    }
}

void func_020a6254(UnkStruct_020a7828 *a) {
    Unk02003260A *p = *a->mUnk_318->func_v10();
    Unk02003260A *n;
    while (p != 0) {
        n = (Unk02003260A *) p->mUnk_490;
        if ((p->mUnk_418 & 0x10) == 0 && p->mUnk_4a0 != 3) {
            if (p->vfunc_90() != 0) {
                func_020a61c0(a, p, 1);
                a->mUnk_36c++;
                a->mUnk_308++;
                a->mUnk_370++;
                if (a->mUnk_2e5 != 0 && p->vfunc_44() == 7) {
                    s32 k = p->mUnk_728 - 1;
                    if (k > 0) {
                        if (k > 10) {
                            k = 10;
                        }
                        a->mUnk_34a += k;
                    }
                }
            } else {
                func_020a61c0(a, p, 0);
            }
            if (a->mUnk_2e4 != 0) {
                func_0201a3d8(data_020f18b0, 0x11000006, p->mUnk_71c);
            }
            a->mUnk_318->func_v81(p);
            if (p != 0) {
                p->vfunc_04();
            }
        }
        p = n;
    }
}

void func_020a6364(UnkStruct_020a7828 *a) {
    if (a->mUnk_318 != 0) {
        UnkStruct_02053f40 *p = (UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18;
        if (p != 0) {
            if (p->func_02053b5c((UnkStruct_020519cc *) a->mUnk_318) != 0) {
                s32 *t = a->mUnk_01c.vfunc_08();
                func_02007484(&a->mUnk_01c, t[2], 3);
                p->func_02053b44();
            }
        }
    }
}

s32 func_020a63b8(UnkStruct_020a7828 *a) {
    s32 r7 = 0;
    s32 r4 = 0;
    s32 r6 = 0;
    s32 v1 = func_020a6594(a);
    if (v1 == 1) {
        r6 = 1;
    } else if (v1 == 2) {
        r4 = 1;
    }
    func_020a8bf0(a);
    if (a->mUnk_2ef == 0 && a->mUnk_2f0 == 0 && a->mUnk_2f1 == 0 && r6 == 0) {
        func_020a6be0(a);
    }
    if (r6 == 0) {
        if (func_020a6d18(a) != 0 && func_020a6c20(a) != 0 && a->mUnk_2ea != 0) {
            a->mUnk_318->func_v35();
        }
        if (a->mUnk_2f8 == 0 && a->mUnk_2f7 == 0) {
            if (a->mUnk_2ef != 0) {
                func_020a68a0(a);
            } else if (a->mUnk_2f0 != 0) {
                func_020a6830(a);
            }
        }
        if (a->mUnk_2f7 != 0) {
            func_020a67ac(a);
        }
        if (func_020a69a8(a) != 0) {
            r7 = 1;
        }
    }
    if (a->mUnk_2ed == 0) {
        func_02070884(data_020f4724, 10);
        func_02070878(data_020f4724, 10);
        func_020707e8((Unk020707e8 *) data_020f4724);
    }
    if (func_0209abc0(6) == 0) {
        r7 = 1;
    }
    if (a->mUnk_332 != 0) {
        r4 = 1;
    }
    if (a->mUnk_330 != 0) {
        a->mUnk_330--;
        r4 = 1;
    }
    if (r4 == 0 && r6 == 0) {
        func_020a7268(a);
    }
    if (r4 == 0) {
        a->mUnk_304++;
    }
    func_020a6254(a);
    func_020a6108(a);
    if (a->mUnk_2e7 != 0) {
        UnkStruct_020f1878 *s = data_020f1878;
        s->mUnk_b1 = (r4 != 0 || r7 != 0) ? 1 : 0;
    }
    func_02066a68(&a->mUnk_01c);
    func_020a8e64(a);
    if (a->mUnk_2ef != 0 && a->mUnk_2f8 != 0) {
        return 4;
    }
    if (a->mUnk_2f0 != 0 && a->mUnk_2f8 != 0) {
        return 5;
    }
    if (a->mUnk_2f1 != 0) {
        return 6;
    }
    if (r4 != 0) {
        return 3;
    }
    if (r7 != 0) {
        return 2;
    }
    return 1;
}

// non-matching: regs: at each of the four stores to +0x54 and +0x55 of the data_020f1878 object, the loaded pointer
// is in r2 and the pointer plus 0x54 in r1 where r1 and r2 (the store at +1 goes through r1, the load through r2)
u8 func_020a6594(UnkStruct_020a7828 *a) {
    u8 r = 0;
    switch (a->mUnk_333) {
        case 0:
            return r;
        case 1:
            if (func_020a6b20(a) == 0) {
                r = 0;
                a->mUnk_333 = 0;
                break;
            }
            a->mUnk_318->func_v79();
            r = 1;
            data_020f1878->mUnk_54.mUnk_01 = 1;
            a->mUnk_334 = 0;
            a->mUnk_333 = 2;
            break;
        case 2:
            if (func_020a6b20(a) == 0) {
                UnkStruct_020f1878 *s = data_020f1878;
                Unk02001af4 *q = &s->mUnk_54;
                r = 0;
                s->mUnk_54.mUnk_00 = r;
                q->mUnk_01 = s->mUnk_54.mUnk_00;
                a->mUnk_333 = r;
                break;
            }
            if (a->mUnk_334++ > 10) {
                UnkStruct_0209a610 *t = func_0209ac38(3, 0xda0015, 0, 0, 0, 0);
                t->mUnk_f4 = 0;
                t->mUnk_f6 = 0;
                func_02070aac(data_020f4724, 7, 0x80, 0x60, 0);
                func_0201ff94(data_020f18c8, 30);
                a->mUnk_333 = 3;
                r = 2;
            } else {
                r = 1;
            }
            break;
        case 3:
            if (func_020a6b20(a) == 0) {
                Unk02001af4 *q;
                UnkStruct_020f1878 *s;
                func_0209abe0(3);
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(15);
                }
                func_0201ff94(data_020f18c8, 127);
                s = data_020f1878;
                q = &s->mUnk_54;
                r = 0;
                s->mUnk_54.mUnk_00 = r;
                q->mUnk_01 = s->mUnk_54.mUnk_00;
                a->mUnk_333 = r;
                break;
            } else {
                s32 v;
                if (data_020f4724->mUnk_09c != 0) {
                    v = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    v = -1;
                }
                if (v == 0) {
                    func_0209abe0(3);
                    a->mUnk_334 = 0;
                    a->mUnk_333 = 10;
                } else if (v == 1) {
                    func_0209abe0(3);
                    a->mUnk_334 = 0;
                    a->mUnk_333 = 20;
                }
                r = 2;
            }
            break;
        case 10:
            if (a->mUnk_334++ > 60) {
                a->mUnk_333 = 11;
            }
            r = 2;
            break;
        case 11: {
            UnkStruct_020f1878 *s = data_020f1878;
            Unk02001af4 *q = &s->mUnk_54;
            s->mUnk_54.mUnk_00 = r;
            q->mUnk_01 = s->mUnk_54.mUnk_00;
            a->mUnk_2f1 = 1;
            r = 2;
            break;
        }
        case 20:
            if (a->mUnk_334++ > 60) {
                Unk02001af4 *q;
                UnkStruct_020f1878 *s;
                func_0201ff94(data_020f18c8, 127);
                s = data_020f1878;
                q = &s->mUnk_54;
                s->mUnk_54.mUnk_00 = 0;
                q->mUnk_01 = s->mUnk_54.mUnk_00;
                a->mUnk_333 = 0;
            }
            r = 2;
            break;
    }
    return r;
}

s32 func_020a67ac(UnkStruct_020a7828 *a) {
    if (a->mUnk_30e > 0) {
        a->mUnk_30e--;
        if (a->mUnk_30e == 0 && a->mUnk_2e9 != 0) {
            data_020f18c8->vfunc_92(a->mUnk_310, 0);
        }
    } else if (a->mUnk_30c > 0) {
        a->mUnk_30c--;
    } else if (a->mUnk_2f8 == 0) {
        if (data_020f18c8->vfunc_93() == 0) {
            a->mUnk_2f8 = 1;
        }
    }
    return 0;
}

void func_020a6830(UnkStruct_020a7828 *a) {
    a->mUnk_2f7 = 1;
    a->mUnk_30e = 0x78;
    a->mUnk_30c = 0x78;
    if (a->mUnk_2e9 != 0) {
        if (func_020a6b8c(a) == 1) {
            a->mUnk_310 = 10;
        } else {
            a->mUnk_310 = 11;
        }
    } else {
        a->mUnk_30e = 30;
        a->mUnk_30c = 30;
    }
    if (func_020a6b8c(a) == 2) {
        a->mUnk_318->func_v44();
    }
}

void func_020a68a0(UnkStruct_020a7828 *a) {
    a->mUnk_2f7 = 1;
    a->mUnk_30e = 0x78;
    a->mUnk_30c = 0x78;
    if (a->mUnk_2e9 != 0) {
        if (func_020a6b8c(a) == 1) {
            a->mUnk_310 = 5;
        } else {
            a->mUnk_310 = 12;
            data_020f18c8->vfunc_84(0x91001, 0);
        }
    } else {
        a->mUnk_30e = 30;
        a->mUnk_30c = 30;
    }
    a->mUnk_318->func_v79();
    data_020f1878->mUnk_1c.mUnk_01 = 1;
    data_020f1878->mUnk_54.mUnk_01 = 1;
}

s32 func_020a693c(UnkStruct_020a7828 *a) {
    return a->mUnk_318->func_v22();
}

s32 func_020a6954(UnkStruct_020a7828 *a, s32 b) {
    return a->mUnk_318->func_v21(b);
}

s32 func_020a696c(UnkStruct_020a7828 *a) {
    if (func_020a699c(a) == 0) {
        return 0;
    }
    if (a->mUnk_2ea != 0) {
        return a->mUnk_318->func_v29();
    }
    return 0;
}

u8 func_020a699c(UnkStruct_020a7828 *a) {
    return a->mUnk_2eb;
}

s32 func_020a69a8(UnkStruct_020a7828 *a) {
    s32 r = 0;
    if (a->mUnk_2f4 != 0) {
        if (a->mUnk_32c != 0) {
            func_020707c8(data_020f4724);
            a->mUnk_318->func_v52(1);
            a->mUnk_318->func_v54(1);
            data_020f18c8->vfunc_92(a->mUnk_32c, a->mUnk_324);
            a->mUnk_326 = 1;
            a->mUnk_328 = 10;
        } else {
            a->mUnk_326 = r;
            r = 1;
        }
        a->mUnk_2f4 = 0;
    }
    if (a->mUnk_326 == 1) {
        if (data_020f18c8->vfunc_93() == 0) {
            if (a->mUnk_328 != 0) {
                a->mUnk_328--;
            } else {
                data_020f18c8->vfunc_92(0, 0);
                a->mUnk_32c = 0;
                a->mUnk_326 = 0;
                r = 1;
            }
        }
    }
    if (r != 0 && a->mUnk_2ea != 0) {
        if (a->mUnk_2eb != 0) {
            a->mUnk_318->func_v26(1);
        }
        if (a->mUnk_2f3 == 0) {
            if (a->mUnk_2ed != 0) {
                func_020707e8((Unk020707e8 *) data_020f4724);
            }
            data_020f18c8->vfunc_42(a->mUnk_000);
            a->mUnk_2f3 = 1;
        }
        a->mUnk_318->func_v33();
    }
    if (a->mUnk_326 != 0 || a->mUnk_328 != 0) {
        return 1;
    }
    return 0;
}

s32 func_020a6afc(UnkStruct_020a7828 *a) {
    if (func_020a6b20(a) == 0) {
        return 0;
    }
    if (a->mUnk_333 == 0) {
        return 1;
    }
    return 0;
}

s32 func_020a6b20(UnkStruct_020a7828 *a) {
    if (a->mUnk_2e5 == 0) {
        return 0;
    }
    if (a->mUnk_318 == 0) {
        return 0;
    }
    if (a->mUnk_318->func_v78() == 0) {
        return 0;
    }
    if (a->mUnk_2f2 != 0) {
        return 0;
    }
    if (a->mUnk_2f7 != 0) {
        return 0;
    }
    if (a->mUnk_32c == 0) {
        return 1;
    }
    return 0;
}

s32 func_020a6b8c(UnkStruct_020a7828 *a) {
    s32 i;
    for (i = 0; i < 16; i++) {
        u8 *e = (u8 *) a + i * 24;
        if (e[0x42c] != 0 && e[0x42d] != 0) {
            u16 t = *(u16 *) (e + 0x436);
            if (t == 0x34) {
                return 1;
            }
            if (t == 0x35) {
                return 2;
            }
            if (t == 0x27) {
                return 3;
            }
        }
    }
    return 0;
}

void func_020a6be0(UnkStruct_020a7828 *a) {
    Unk020a7828C *p;
    if (a->mUnk_336 != 0) {
        a->mUnk_336--;
    } else {
        while (a->mUnk_336 == 0) {
            p = func_020a86a0(a, a->mUnk_018);
            if (a->mUnk_018 == p) {
                p = func_020a7f7c(a, a->mUnk_018);
            }
            if (a->mUnk_018 == p) {
                return;
            }
            a->mUnk_018 = p;
        }
    }
}

s32 func_020a6c20(UnkStruct_020a7828 *a) {
    s32 f9 = 0;
    s32 f10 = 0;
    s32 f11 = 0;
    s32 f12 = 0;
    Unk020a7828H *e;
    s32 i;
    for (e = a->mUnk_42c, i = 0; i < 16; e++, i++) {
        if (e->mUnk_00 != 0 && e->mUnk_01 != 0) {
            s32 t = e->mUnk_04;
            if (t == 9) {
                f9 = 1;
            } else if (t == 10) {
                f10 = 1;
            } else if (t == 11) {
                f11 = 1;
            } else if (t == 12) {
                f12 = 1;
            }
        }
    }
    if (f10 != 0) {
        a->mUnk_2f0 = 1;
        return 1;
    }
    if (f9 != 0) {
        a->mUnk_2ef = 1;
        return 1;
    }
    if (f12 != 0) {
        a->mUnk_2f1 = 1;
        return 1;
    }
    if (f11 != 0) {
        while (a->mUnk_018->mUnk_00 != 9 && a->mUnk_018->mUnk_00 != 6) {
            a->mUnk_018++;
        }
        if (a->mUnk_018->mUnk_00 == 9) {
            if (a->mUnk_018->mUnk_02 == 14) {
                s32 j;
                Unk020a7828H *g;
                for (g = a->mUnk_42c, j = 0; j < 16; g++, j++) {
                    if (g->mUnk_00 != 0) {
                        g->mUnk_00 = 0;
                    }
                }
            } else if (a->mUnk_018->mUnk_02 == 15) {
                s32 j;
                Unk020a7828H *g;
                for (g = a->mUnk_42c, j = 0; j < 16; g++, j++) {
                    if (g->mUnk_00 != 0 && g->mUnk_01 != 0) {
                        g->mUnk_00 = 0;
                    }
                }
            }
            a->mUnk_018++;
            a->mUnk_336 = 0;
        }
        return 0;
    }
    return 0;
}
