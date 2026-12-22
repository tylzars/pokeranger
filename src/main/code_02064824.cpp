#include "main/code_02064824.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d5948.h"
#include "main/code_020568dc.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_020648bc_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02064824B *func_02064824(Unk02064824 *a) {
    Unk02064824B *p = a->mUnk_00;
    while (p != 0) {
        Unk02064824B *q = p->mUnk_24;
        if (q == 0) {
            return p;
        }
        p = q;
    }
    return 0;
}

Unk02064824B *func_02064838(Unk02064824 *a, const char *b) {
    Unk02064824B *p = a->mUnk_00;
    u32 c = 0x20;
    s32 d = 0;
    while (p != 0) {
        if (p->mUnk_00[d] != 0 && func_020d57d8((const u8 *) p, b, c) == 0) {
            return p;
        }
        p = p->mUnk_24;
    }
    return 0;
}

Unk02064824B *func_0206486c(Unk02064824 *a) {
    Unk02064824B *p = a->mUnk_00;
    s32 d = 0;
    if (p->mUnk_00[d] != 0) {
        u32 c = a->mUnk_08;
        if (c + 0x28 >= a->mUnk_04) {
            return (Unk02064824B *) d;
        }
        p = (Unk02064824B *) ((u8 *) p + c);
        a->mUnk_08 = a->mUnk_08 + 0x28;
    }
    return p;
}

void *func_02064898(Unk02064824 *a, u32 b) {
    u32 c = a->mUnk_08;
    u32 d = c + b;
    if (d >= a->mUnk_04) {
        return 0;
    }
    void *p = (u8 *) a->mUnk_00 + c;
    a->mUnk_08 = d;
    return p;
}

void func_020648b0(Unk02064824 *a, Unk02064824B *b) {
    b->mUnk_00[0] = 0;
    b->mUnk_20 = 0;
    b->mUnk_24 = 0;
}

Unk02007048B *func_020648bc(Unk02064824 *a, const char *b) {
    FSFile f;
    Unk020b4f84 g;
    Unk02064824B *e = func_02064838(a, b);
    Unk02064824B *l;
    u32 s;
    u8 *v1;
    Unk02007048B *r;
    if (e != 0) {
        return e->mUnk_20;
    }
    e = func_0206486c(a);
    if (e != 0) {
        func_020648b0(a, e);
        l = func_02064824(a);
        if (l != e) {
            l->mUnk_24 = e;
        }
        func_020d5948((u8 *) e, (const u8 *) b, 0x20);
        func_020b46d8(&f, b);
        s = ((func_020b4554(&f) >> 2) + 1) << 2;
        v1 = (u8 *) func_02064898(a, s);
        if (v1 != 0 && func_020b44a0(&f, v1, 0) != 0) {
            DC_FlushRange(v1, func_020b4554(&f));
            s = func_020b4554(&f);
            func_020b5124(&g);
            func_020b5148(&g, v1, s);
            e->mUnk_20 = (Unk02007048B *) func_020b4f84(&g, 0);
            r = e->mUnk_20;
            if (func_020648bc_inline(&f)) {
                FS_CloseFile(&f);
            }
            return r;
        }
        if (func_020648bc_inline(&f)) {
            FS_CloseFile(&f);
        }
    }
    return 0;
}

void func_02064998(Unk02064824 *a) {
    a->mUnk_08 = 0x28;
    func_020648b0(a, a->mUnk_00);
}

Unk02064824 *func_020649a8(Unk02064824 *a, Unk02064824B *b, u32 c) {
    a->mUnk_00 = b;
    a->mUnk_04 = c;
    func_02064998(a);
    return a;
}

#pragma thumb off
