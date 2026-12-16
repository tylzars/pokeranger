#include "main/code_0208f0e8.h"
#include "main/code_02029640.h"
#include "main/code_02029e68.h"
#include "main/code_02029ee4.h"
#include "main/code_0209026c.h"
#include "main/code_020d93b4.h"
#include "main/code_020878ac.h"
#include "main/code_0208f724.h"
#include "main/code_0208f75c.h"
#include "main/code_0208f7e8.h"
#include "main/code_0208f830.h"
#include "main/code_0208f878.h"
#include "main/code_0208fbcc.h"

#pragma thumb on

int func_0208f0e8(UnkStruct_0208fbf8 *a) {
    s32 e = a->mUnk_0cb4;
    s32 v[4];
    s32 b;
    s32 c;
    s32 d;
    if (e != 0) {
        b = a->mUnk_0cb0;
        c = a->mUnk_0cac;
        if ((c > b && c + e <= b) || (c < b && c + e >= b)) {
            a->mUnk_0cac = b;
            a->mUnk_0cb0 = a->mUnk_0cb4 = 0;
        } else {
            a->mUnk_0cac += e;
        }
        func_020d93b4(v, 16);
        v[0] = a->mUnk_0cac;
        v[3] = a->mUnk_0cac;
        func_02029640(&a->mUnk_0c24);
        func_0202967c(&a->mUnk_0c24, v);
        if (a->mUnk_0c94 != 0) {
            func_02029640(a->mUnk_0c94);
            func_0202967c(a->mUnk_0c94, v);
        }
    }
    switch (a->mUnk_0ca0) {
        case 1:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cbc, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cbe, a->mUnk_0ca8);
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                if (a->mUnk_0ca8 == 0) {
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 2;
                    }
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    if (a->mUnk_0c98 == 16 && func_02029e68(&a->mUnk_0c24) == 1) {
                    } else if (func_02029e68(&a->mUnk_0c24) == 0) {
                        func_0208f848((Unk0208f830 *) a, 0);
                    }
                    return 1;
                }
                a->mUnk_0ca8 -= 1;
            }
            break;
        case 3:
            c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), 24, a->mUnk_0ca8);
            d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), -205, a->mUnk_0ca8);
            if (a->mUnk_0ca8 == 0) {
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                a->func_0208fb60();
                return 1;
            }
            if (a->mUnk_0caa != 0) {
                a->mUnk_0caa -= 1;
                break;
            }
            func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
            a->mUnk_0ca8 -= 1;
            if (d < -32) {
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                func_0208f878((Unk0208f878 *) a, 1);
                a->func_0208fb60();
                return 1;
            }
            break;
        case 4:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                        func_0208f724((UnkStruct_0208802cD *) a, 0x100);
                        func_0208f75c((Unk0208f75c *) a, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 5:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 6:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    a->mUnk_0c98 = 0;
                    func_0208f7e8((Unk0208f7e8 *) a, 0);
                    a->func_0208fb60();
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                        func_0208f724((UnkStruct_0208802cD *) a, 0x100);
                        func_0208f75c((Unk0208f75c *) a, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 7:
            if (a->mUnk_0ca8 == 0) {
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                a->func_0208fb60();
                return 1;
            }
            if (a->mUnk_0ca8 != 0) {
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f848((Unk0208f830 *) a, 1);
                    func_0208f830((Unk0208f830 *) a, 1);
                }
            }
            break;
    }
    return 0;
}
