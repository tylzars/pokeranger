#pragma once

#include "types.h"

class ModeCommu;

struct Unk021075d0 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
};

extern Unk021075d0 data_ov013_021075d0[];
extern Unk021075d0 data_ov013_021075d4[];

void func_ov013_021000f4(ModeCommu *a, s32 b);
void func_ov013_020fff18(ModeCommu *a, s32 b, s32 c);
void func_ov013_020fff18(ModeCommu *a, s32 b, s32 c);
void func_ov013_020ffc40(ModeCommu *a, s32 b);
void func_ov013_020ffc40(ModeCommu *a, s32 b);
void func_ov013_020ffaec(ModeCommu *a);
void func_ov013_020ffaec(ModeCommu *a);
s32 func_ov013_020ffa98(ModeCommu *a, s32 b, s32 c);
s32 func_ov013_020ffa38(ModeCommu *a, s32 b, s32 c);
s32 func_ov013_020ffa38(ModeCommu *a, s32 b, s32 c);

#include "main/code_020878ac.h"
#include "main/code_02096248.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "file_archive_access_7.h"
#include "main/code_0207208c.h"
#include "main/code_02003260.h"

extern UnkStruct_020e89dc data_ov013_0210718c[];

static inline s32 func_ov013_02100398_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_ov013_02100398_inline() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov013_0210718c;
        for (i = 0; i < 1; i++) {
            h = &data_ov013_0210718c[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_ov013_02100398_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

class ModeCommu;

void func_ov013_02100858(ModeCommu *a, u16 *b);
void func_ov013_02100858(ModeCommu *a, u16 *b);
void func_ov013_02100648(ModeCommu *a, s32 b);
void func_ov013_02100648(ModeCommu *a, s32 b);
void func_ov013_021004f0(ModeCommu *a, u16 *b);
void func_ov013_021004f0(ModeCommu *a, u16 *b);

class ModeCommu;

void func_ov013_02100b00(ModeCommu *a, u16 *b);
void func_ov013_02100b00(ModeCommu *a, u16 *b);

struct Unk021033d4D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u32 **mUnk_20;
};

struct Unk021033d4C {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ Unk021033d4D *mUnk_1c;
};

class ModeCommu;

void func_ov013_02100cc0(ModeCommu *a);
