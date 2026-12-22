#include "main/code_020b45b8.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020d5758.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"

static char data_020f1134[] = ".cat";

#pragma thumb on
#pragma optimization_level 0

static inline s32 func_020b45b8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline void *func_020b45b8_inline2(u32 n, u32 s) {
    return func_020b20e8(n * s);
}

u32 func_020b45b8(FSFile *a, const char *b, ...) {
    u8 *c;
    s8 *d;
    u32 e;

    if (func_020b45b8_inline(a) != 0) {
        FS_CloseFile(a);
    }
    c = (u8 *) func_020b45b8_inline2(strlen(*(const u8 **) (&a + 1)) + 5, 1);
    func_020d59ac((char *) c, *(const char **) (&a + 1));
    d = (s8 *) func_020d5758((char *) c, 46);
    if (d == 0) {
        d = (s8 *) (c + strlen(c));
    }
    if (d[0] == 0) {
        func_020d59ac((char *) d, data_020f1134);
        if (*&(e = FS_OpenFile(a, c)) != 0) {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 1;
        } else {
            func_020d59ac((char *) d, ".dat");
            if (*&(e = FS_OpenFile(a, c)) != 0) {
                ((Unk020b45b8 *) a)->mUnk_44_0 = 0;
            }
        }
    } else {
        if (func_020d580c((char *) d, data_020f1134) == 0 || func_020d580c((char *) d, ".usc") == 0) {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 1;
        } else {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 0;
        }
        e = FS_OpenFile(a, c);
    }
    func_020b20b0(c);
    return e != 0 ? 1 : 0;
}
