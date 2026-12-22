#include "main/code_020b5bec.h"
#include "main/code_020b5504.h"
#include "main/code_020621d8.h"
#include "main/code_020b6508.h"
#include "code_020c833c.h"
#include "code_020c52ec.h"
#include "main/code_020b62ac.h"
#include "main/code_020b60f8.h"
#include "main/code_02001184.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020b603c(Unk020b6494 *a, Unk020b5504B *b, const void *c, u32 d) {
    u32 e;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (d > 0x80) {
            d = 0x80;
        }
    }
    e = b->mUnk_04->mUnk_00;
    if ((a->mUnk_00 & 0x10) == 0) {
        func_020b6750(data_020f5008, 0x88);
        func_020b6674(data_020f5008, 0x89, (s32) c, e, d);
        func_020b6750(data_020f5008, 0x8a);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTexPltt();
        LoadTexPltt(c, e, d);
        EndLoadTexPltt();
        a->mUnk_00 |= 8;
    }
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5fcc(Unk020b6494 *a, s32 b, const void *c, u32 d, Unk020b60f8B *e, s32 f) {
    if ((a->mUnk_00 & 2) != 0) {
        return func_020b5c34(a, b, c, d, e, f);
    } else if ((a->mUnk_00 & 1) != 0) {
        return func_020b5ec0(a, b, c, d, e, f);
    } else {
        return func_020b5d48(a, b, c, d, e, f);
    }
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

u32 func_020b5f7c(Unk020b6494 *a, const void *b, u32 c) {
    u32 d = a->mUnk_00;

    if ((d & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    if ((d & 2) != 0) {
        return func_020b5bec(a, b, c);
    }
    if ((d & 1) != 0) {
        return func_020b5e04(a, b, c);
    }
    return func_020b5c8c(a, b, c);
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

static inline Unk020b5504B *func_020b5ec0_inline(Unk020b567c *const *l, const void *b) {
    Unk020b5504B *n = (*l)->mUnk_0000;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_0c;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5ec0(Unk020b6494 *a, s32 b, const void *c, u32 d, Unk020b60f8B *e, s32 f) {
    Unk020b5504B *n;
    func_020b641c(a);
    n = func_020b5ec0_inline(&data_020f5004, c);
    if (n == 0) {
        n = func_020b5958(data_020f5004, d);
        if (n == 0) {
            return 0;
        }
        func_020b60f8(a, n, b, c, d, e, f);
    }
    n->mUnk_10 = c;
    func_020b64cc(n);
    a->mUnk_04 = n;
    return n->mUnk_04->mUnk_00;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline Unk020b5504B *func_020b5e04_inline(Unk020b567c *const *l, const void *b) {
    Unk020b5504B *n = (*l)->mUnk_0004;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_0c;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5e04(Unk020b6494 *a, const void *b, u32 c) {
    Unk020b5504B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b63d0(a);
    n = func_020b5e04_inline(&data_020f5004, b);
    if (n == 0) {
        n = func_020b578c(data_020f5004, c);
        if (n == 0) {
            return 0;
        }
        func_020b603c(a, n, b, c);
    }
    n->mUnk_10 = b;
    func_020b64cc(n);
    a->mUnk_08 = n;
    return n->mUnk_04->mUnk_00;
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

static inline Unk020b5504B *func_020b5d48_inline(Unk020b567c *const *l, const void *b) {
    Unk020b5504B *n = (*l)->mUnk_0000;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_08;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5d48(Unk020b6494 *a, s32 b, const void *c, u32 d, Unk020b60f8B *e, s32 f) {
    Unk020b5504B *n;
    func_020b641c(a);
    n = func_020b5d48_inline(&data_020f5004, c);
    if (n == 0) {
        n = func_020b589c(data_020f5004, d);
        if (n == 0) {
            return 0;
        }
        func_020b60f8(a, n, b, c, d, e, f);
    }
    n->mUnk_10 = c;
    func_020b64cc(n);
    a->mUnk_04 = n;
    return n->mUnk_04->mUnk_00;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline Unk020b5504B *func_020b5c8c_inline(Unk020b567c *const *l, const void *b) {
    Unk020b5504B *n = (*l)->mUnk_0004;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_08;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5c8c(Unk020b6494 *a, const void *b, u32 c) {
    Unk020b5504B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b63d0(a);
    n = func_020b5c8c_inline(&data_020f5004, b);
    if (n == 0) {
        n = func_020b56d0(data_020f5004, c);
        if (n == 0) {
            return 0;
        }
        func_020b603c(a, n, b, c);
    }
    n->mUnk_10 = b;
    func_020b64cc(n);
    a->mUnk_08 = n;
    return n->mUnk_04->mUnk_00;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5c34(Unk020b6494 *a, s32 b, const void *c, u32 d, Unk020b60f8B *e, s32 f) {
    Unk020b5504B *g = a->mUnk_04;
    if (g == 0) {
        return 0;
    }
    func_020b60f8(a, g, b, c, d, e, f);
    return g->mUnk_04->mUnk_00;
}
#pragma thumb on

#pragma thumb off

u32 func_020b5bec(Unk020b6494 *a, const void *b, u32 c) {
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    Unk020b5504B *d = a->mUnk_08;
    if (d == 0) {
        return 0;
    }
    func_020b603c(a, d, b, c);
    return d->mUnk_04->mUnk_00;
}
#pragma thumb on
