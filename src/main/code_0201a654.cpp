#include "main/code_0201a654.h"
#include "main/code_0201a000.h"
#include "main/code_0201b854.h"
#include "main/code_02053f70.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "cpu_copy_fill_2.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"
#include "main/code_02092d04.h"
#include "main/code_02012ef4.h"
#include "main/code_0201c424.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0201950c.h"

#pragma explicit_zero_data on
static char data_020e5220[] = "";
#pragma explicit_zero_data reset
static char data_020e5224[] = "mission/";

s32 func_0201b088(Unk0201b174 *a) {
    Unk020f18b4 *g;
    s32 c;
    u8 *p;

    func_0201b8c0(a);
    a->mUnk_000 = a->mUnk_002;
    if (a->mUnk_000 != -1) {
        if (a->mUnk_000 >= 0x1000) {
            if (a->mUnk_000 < 0x1039 || a->mUnk_000 > 0x103f) {
                g = data_020f18b4;
                c = a->mUnk_000 - 0x1000;
                if (c < 0) {
                    c = 0;
                }
                p = g->mUnk_144 + c * 100;
                func_020d59ac(a->mUnk_164, data_020e5224);
                func_020d5918(a->mUnk_164, (const char *) p + 0x2c);
                func_020d59ac(a->mUnk_1a4, "mission/script_");
                func_020d5918(a->mUnk_1a4, (const char *) p + 0x2c);
                func_020d59ac(a->mUnk_1e4, "mission/param_");
                func_020d5918(a->mUnk_1e4, (const char *) p + 0x2c);
            } else {
                g = data_020f18b4;
                c = a->mUnk_000 - 0x1000;
                if (c < 0) {
                    c = 0;
                }
                p = g->mUnk_144 + c * 100;
                func_020d59ac(a->mUnk_164, data_020e5224);
                func_020d5918(a->mUnk_164, (const char *) p + 0x2c);
            }
        }
        return func_0201b174(a);
    }
    return 0;
}

void func_0201afe4(Unk0201b174 *a, s32 b, s32 c) {
    char d[64];
    char e[64];
    char f[64];

    func_0201b8c0(a);
    a->mUnk_000 = 0x1000;
    func_0201a904(data_020f18b4, b, c, d, e, f);
    if (strlen((const u8 *) d) != 0) {
        func_020d59ac(a->mUnk_164, data_020e5224);
        func_020d5918(a->mUnk_164, d);
    }
    if (strlen((const u8 *) e) != 0) {
        func_020d59ac(a->mUnk_1a4, data_020e5224);
        func_020d5918(a->mUnk_1a4, e);
    }
    if (strlen((const u8 *) f) != 0) {
        func_020d59ac(a->mUnk_1e4, data_020e5224);
        func_020d5918(a->mUnk_1e4, f);
    }
    func_0201b174(a);
}

s32 func_0201af48(Unk020f18b4 *a, s32 b, s32 c, u32 *d) {
    Unk0201a654C *p;
    s32 i;

    if (a->mUnk_134 != 0 && a->mUnk_134->mUnk_2a != 0) {
        p = a->mUnk_134->mUnk_04;
        for (i = 0; i < a->mUnk_134->mUnk_2a; i++, p++) {
            if (p->mUnk_00 == b && (p->mUnk_04 == -2 || p->mUnk_04 == c) && func_0201c184(data_020f18b8, &p->mUnk_0c) &&
                func_0201c184(data_020f18b8, &p->mUnk_18) && func_0201c184(data_020f18b8, &p->mUnk_24) &&
                func_0201c184(data_020f18b8, &p->mUnk_30)) {
                *d = p->mUnk_02;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_0201ae9c(Unk020f18b4 *a, s32 b, s32 c, u32 *d, u8 *e) {
    Unk0201a654C *p;
    s32 i;

    if (a->mUnk_134 != 0 && a->mUnk_134->mUnk_2a != 0) {
        p = a->mUnk_134->mUnk_04;
        for (i = 0; i < a->mUnk_134->mUnk_2a; i++, p++) {
            if (p->mUnk_00 == b && (p->mUnk_06 == -2 || p->mUnk_06 == c) && func_0201c184(data_020f18b8, &p->mUnk_0c) &&
                func_0201c184(data_020f18b8, &p->mUnk_18) && func_0201c184(data_020f18b8, &p->mUnk_24) &&
                func_0201c184(data_020f18b8, &p->mUnk_30)) {
                *d = p->mUnk_02;
                *e = p->mUnk_08 != 0 ? 1 : 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_0201ad40(Unk020f18b4 *a, Unk02003260A *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_08 == 0) {
                continue;
            }
            t = b->mUnk_2f8 != 0 ? b->mUnk_2f8->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->vfunc_08() == 3 || b->vfunc_08() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->vfunc_10() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->vfunc_08() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->vfunc_10() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (func_0201c184(data_020f18b8, &e->mUnk_10) && func_0201c184(data_020f18b8, &e->mUnk_1c) &&
                func_0201c184(data_020f18b8, &e->mUnk_28) && func_0201c184(data_020f18b8, &e->mUnk_34)) {
                return e->mUnk_08;
            }
        }
    }
    return 0;
}

s32 func_0201abe4(Unk020f18b4 *a, Character *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_06 == 0) {
                continue;
            }
            t = b->UnkStruct_020e421c::mUnk_00 != 0 ? b->UnkStruct_020e421c::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (func_0201c184(data_020f18b8, &e->mUnk_10) && func_0201c184(data_020f18b8, &e->mUnk_1c) &&
                func_0201c184(data_020f18b8, &e->mUnk_28) && func_0201c184(data_020f18b8, &e->mUnk_34)) {
                return e->mUnk_06;
            }
        }
    }
    return 0;
}

s32 func_0201aa88(Unk020f18b4 *a, Character *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_0a == 0) {
                continue;
            }
            t = b->UnkStruct_020e421c::mUnk_00 != 0 ? b->UnkStruct_020e421c::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (func_0201c184(data_020f18b8, &e->mUnk_10) && func_0201c184(data_020f18b8, &e->mUnk_1c) &&
                func_0201c184(data_020f18b8, &e->mUnk_28) && func_0201c184(data_020f18b8, &e->mUnk_34)) {
                return e->mUnk_0a;
            }
        }
    }
    return 0;
}

s32 func_0201a92c(Unk020f18b4 *a, Yakumono *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_0c == 0) {
                continue;
            }
            t = b->UnkStruct_020e421c::mUnk_00 != 0 ? b->UnkStruct_020e421c::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (func_0201c184(data_020f18b8, &e->mUnk_10) && func_0201c184(data_020f18b8, &e->mUnk_1c) &&
                func_0201c184(data_020f18b8, &e->mUnk_28) && func_0201c184(data_020f18b8, &e->mUnk_34)) {
                return e->mUnk_0c;
            }
        }
    }
    return 0;
}

s32 func_0201a904(Unk020f18b4 *a, s32 b, s32 c, char *d, char *e, char *f) {
    func_020d59ac(d, data_020e5220);
    func_020d59ac(e, data_020e5220);
    func_020d59ac(f, data_020e5220);
    return 1;
}

s32 func_0201a8a8(Unk020f18b4 *a, s32 b, s32 c, s32 d) {
    char e[64];
    char f[64];
    char g[64];
    char h[64];
    char i[64];
    char j[64];

    func_0201a904(a, b, c, e, f, g);
    func_0201a904(a, b, d, h, i, j);
    return func_020d580c(e, h) != 0 || func_020d580c(f, i) != 0 || func_020d580c(g, j) != 0;
}

void func_0201a7d8(Unk020f18b4 *a) {
    Unk020f18acC *p = data_020f18ac->mUnk_0018.mUnk_00;
    s32 i;
    for (i = 0; i < 7; i++) {
        *(Unk0201a654A *) (a->mUnk_144 + (i + 57) * 100) = *(Unk0201a654A *) &p[i];
    }
}

s32 func_0201a7b0(s64 a) {
    s64 b = (a >> 9) / 32;
    if ((u64) b > 0x7fffffff) {
        return 0x7fffffff;
    }
    return b;
}

s32 func_0201a788(s64 a) {
    s64 b = (a >> 9) / 48;
    if ((u64) b > 0x7fffffff) {
        return 0x7fffffff;
    }
    return b;
}

s32 func_0201a764(s64 a) {
    return (u64) ((a >> 12) * 62) / 0xa00;
}

void func_0201a74c(Unk02014c24M *a) {
    MI_CpuFill8(a, 0, 0x4fc);
    a->mUnk_000 = 0;
}

void func_0201a6cc(Unk0201a5c8 *a, Unk02014c24 *b) {
    func_0201a08c(a);
    b->mUnk_07bc.mUnk_000 = 1;
    MI_CpuCopy8(a, &b->mUnk_07bc.mUnk_004, 0xac);
    MI_CpuCopy8(a->mUnk_ac, &b->mUnk_07bc.mUnk_0b0, 0x4c);
    MI_CpuCopy8(a->mUnk_f8, &b->mUnk_07bc.mUnk_0fc, 0x358);
    MI_CpuCopy8(a->mUnk_450, &b->mUnk_07bc.mUnk_454, 0x74);
    MI_CpuCopy8(a->mUnk_4c4, &b->mUnk_07bc.mUnk_4c8, 0x31);
}

void func_0201a654(Unk0201a5c8 *a, Unk02014c24 *b) {
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_004, a, 0xac);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_0b0, a->mUnk_ac, 0x4c);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_0fc, a->mUnk_f8, 0x358);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_454, a->mUnk_450, 0x74);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_4c8, a->mUnk_4c4, 0x31);
    func_0201a08c(a);
}
