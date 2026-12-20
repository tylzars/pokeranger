#include "code_020d2b04.h"
#include "code_020d2df0.h"
#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "main/unk_c_types.h"

extern Unk020f699c data_020f699c;
extern Unk020f9f98 data_020f9f98[];
extern s32 data_020f9f74;
extern s32 data_020f9e48;
extern void (*data_020f9e50[])(void);
extern void (*data_020f9e40)(void);
extern void (*data_020f9e44)(void);
extern FILE data_020f11f0[];
void func_020d8fd8(void);
void func_020da718(void);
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
        func_020da718();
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
        data_020f9f74 = 1;
    } else if (data_020f9f50.mUnk_00 == data_020f699c.mUnk_04B->mId) {
        data_020f9f74++;
    } else {
        func_020c6ea4(&data_020f9f98[0].mUnk_00);
        data_020f9f50.mUnk_00 = data_020f699c.mUnk_04B->mId;
        data_020f9f74 = 1;
    }
    while (data_020f9e48 > 0) {
        data_020f9e50[--data_020f9e48]();
    }
    if (--data_020f9f74 == 0) {
        func_020c6e34(&data_020f9f98[0].mUnk_00);
    }
    if (data_020f9e40 != 0) {
        data_020f9e40();
        data_020f9e40 = 0;
    }
    func_020d31f0(0);
    func_020d8fd8();
}
