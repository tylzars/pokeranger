#include "ov008/code_020fcb78.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c54f0.h"
#include "code_020c5678.h"
#include "vram_load_3d_graphics.h"
#include "file_archive_access_7.h"

extern char data_ov008_020fd2a4[];
extern char data_ov008_020fd2c0[];
extern char data_ov008_020fd2dc[];
extern char data_ov008_020fd2f8[];

#pragma thumb on

static inline s32 func_ov008_020fcb78_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void *func_ov008_020fcb78(void *a) {
    FSFile f1;
    FSFile f2;
    FSFile f3;
    FSFile f4;
    u8 *p;
    u16 *q;
    u32 i;
    u8 *r;
    u32 n;
    u32 k = 1;
    func_020b46d8(&f1, data_ov008_020fd2a4);
    p = (u8 *) func_020b20e8(func_020b4554(&f1) * k);
    func_020b44a0(&f1, p, 0);
    func_020b46d8(&f2, data_ov008_020fd2c0);
    q = (u16 *) func_020b20e8(((func_020b4554(&f2) >> 1) + 1) << 1);
    func_020b44a0(&f2, q, 0);
    for (i = 0; i < func_020b4554(&f1); i++) {
        r = p + i;
        n = p[i];
        if (n < func_020b4554(&f2)) {
            s32 v = q[*r];
            *r = ((v & 0x3c0) >> 2) | ((v & 0x1e) >> 1);
        }
    }
    func_020b20b0(q);
    DC_FlushRange(p, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(p, 0x10000, func_020b4554(&f1));
    GX_EndLoadTex();
    func_020b20b0(p);
    if (func_ov008_020fcb78_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov008_020fcb78_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    func_020b46d8(&f3, data_ov008_020fd2dc);
    p = (u8 *) func_020b20e8(func_020b4554(&f3) * k);
    func_020b44a0(&f3, p, 0);
    DC_FlushRange(p, func_020b4554(&f3));
    GX_BeginLoadTex();
    GX_LoadTex(p, 0x14000, func_020b4554(&f3));
    GX_EndLoadTex();
    func_020b20b0(p);
    func_020b46d8(&f4, data_ov008_020fd2f8);
    q = (u16 *) func_020b20e8(((func_020b4554(&f4) >> 1) + 1) << 1);
    func_020b44a0(&f4, q, 0);
    DC_FlushRange(q, func_020b4554(&f4));
    GX_BeginLoadTexPltt();
    func_020c5548(q, 0x1200, ((func_020b4554(&f4) >> 1) + 1) << 1);
    func_020c54f0();
    func_020b20b0(q);
    if (func_ov008_020fcb78_inline(&f4) != 0) {
        FS_CloseFile(&f4);
    }
    if (func_ov008_020fcb78_inline(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    return a;
}
