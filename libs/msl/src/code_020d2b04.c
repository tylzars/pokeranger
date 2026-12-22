#include "code_020d2b04.h"
#include "code_020d2df0.h"
#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

static s32 data_020f9e48;
static s32 data_020f9e4c;
static void (*data_020f9e44)(void);
static void (*data_020f9e40)(void);
static void (*data_020f9e50[64])(void);

extern u8 data_020fa070[];
extern u8 data_020fa170[];
extern u8 data_020fa270[];

int _Z11ReadSwiLineiPhPj(s32 fileHandle, u8 *buffer, u32 *countPtr);
int _Z13WriteSwiBytesiPhPj(s32 fileHandle, u8 *buffer, u32 *countPtr);
int _Z14CloseSwiStreamv(void);

FILE data_020f1288 = {
    2,
    0,
    FILE_MODE_WRITE,
    FILE_BUFFER_MODE_NONE,
    FILE_KIND_WITH_WRITE_HOOK,
    0,
    0,
    0,
    FILE_STATE_IDLE,
    0,
    0,
    0,
    {0},
    0,
    data_020fa070,
    0x100,
    data_020fa070,
    0,
    0,
    0,
    0,
    0,
    (FileReadFunc) _Z11ReadSwiLineiPhPj,
    (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
    (FileCloseFunc) _Z14CloseSwiStreamv,
    0,
};
FILE data_020f123c = {
    1,
    0,
    FILE_MODE_WRITE,
    FILE_BUFFER_MODE_LINE,
    FILE_KIND_WITH_WRITE_HOOK,
    0,
    0,
    0,
    FILE_STATE_IDLE,
    0,
    0,
    0,
    {0},
    0,
    data_020fa170,
    0x100,
    data_020fa170,
    0,
    0,
    0,
    0,
    0,
    (FileReadFunc) _Z11ReadSwiLineiPhPj,
    (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
    (FileCloseFunc) _Z14CloseSwiStreamv,
    0,
};
FILE data_020f11f0[1] = {{
    0,
    0,
    FILE_MODE_READ,
    FILE_BUFFER_MODE_LINE,
    FILE_KIND_WITH_WRITE_HOOK,
    0,
    0,
    0,
    FILE_STATE_IDLE,
    0,
    0,
    0,
    {0},
    0,
    data_020fa270,
    0x100,
    data_020fa270,
    0,
    0,
    0,
    0,
    0,
    (FileReadFunc) _Z11ReadSwiLineiPhPj,
    (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
    (FileCloseFunc) _Z14CloseSwiStreamv,
    0,
}};

void ExitBySwi(void);
void RunGlobalDestructors(void);
s32 func_020d5614(s32 a);

s32 func_020d2cb0(void) {
    s32 r;
    s32 i;
    FILE *p;

    r = 0;
    i = 1;
    p = data_020f11f0;
    do {
        if (p->mKind != 0) {
            if (func_020d31f0(p) != 0) {
                r = -1;
            }
        }
        p = (i < 3) ? &data_020f11f0[i++] : 0;
    } while (p != 0);
    return r;
}

void func_020d2c84(void) {
    func_020d5614(1);
    data_020f9e4c = 1;
    func_020d2c34(1);
}

void func_020d2c34(s32 a) {
    if (data_020f9e4c == 0) {
        RunGlobalDestructors();
        if (data_020f9e44 != 0) {
            data_020f9e44();
            data_020f9e44 = 0;
        }
    }
    func_020d2b04(a);
}

void func_020d2b04(s32 a) {
    if (func_020c6d70(&data_020f9f98[0].mUnk_00) == 0) {
        data_020f9f50.mUnk_00 = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_00 = 1;
    } else if (data_020f9f50.mUnk_00 == data_020f699c.mUnk_04B->mId) {
        data_020f9f74.mUnk_00++;
    } else {
        func_020c6ea4(&data_020f9f98[0].mUnk_00);
        data_020f9f50.mUnk_00 = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_00 = 1;
    }
    while (data_020f9e48 > 0) {
        data_020f9e50[--data_020f9e48]();
    }
    if (--data_020f9f74.mUnk_00 == 0) {
        func_020c6e34(&data_020f9f98[0].mUnk_00);
    }
    if (data_020f9e40 != 0) {
        data_020f9e40();
        data_020f9e40 = 0;
    }
    func_020d31f0(0);
    ExitBySwi();
}
