#include "ov013/code_020fc504.h"
#include "ov013/code_02102570.h"
#include "ov015/code_0210a354.h"
#include "main/code_0208de18.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_02001af4.h"
#include "main/code_0208e160.h"
#include "main/code_02029ee4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "code_020c833c.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa598.h"
#include "main/code_0201dba4.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fb840.h"
#include "ov013/code_020faeec.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_021004f0.h"
#include "ov013/code_02101a54.h"
#include "ov013/code_02101b54.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov015/code_02108400.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fc504(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 f = 1;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu16 z;
    u8 z2;
    u16 *e;
    Unk0208fc40 *o;
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd78 = func_ov015_02108e5c();
            if (a->mUnk_bd78 != 0) {
                func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50037));
                a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50038));
                func_ov013_02102964(a, 2);
                func_ov013_020fff18(a, 12, a->mUnk_bd78);
                a->mUnk_bd69 = 2;
                if (a->mUnk_bd30 == 0) {
                    a->mUnk_bd30 = (u16 **) func_020b20e8(a->mUnk_bd78 * 4);
                }
                if (a->mUnk_bd58 == 0) {
                    a->mUnk_bd58 = (u32 *) func_020b20e8(a->mUnk_bd78 * 4);
                }
                for (i = 0; i < a->mUnk_bd78; i++) {
                    a->mUnk_bd58[i] = func_ov015_02108e24(i);
                    e = func_ov015_0210a354(a->mUnk_bd58[i]);
                    for (j = 0;; j++) {
                        a->mUnk_6280[i][j] = e[j];
                        if (a->mUnk_6280[i][j] == 0) {
                            break;
                        }
                    }
                    a->mUnk_bd30[i] = a->mUnk_6280[i];
                }
                func_ov013_020fabac(a, a->mUnk_bd78, a->mUnk_bd30);
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 1;
            } else {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            func_ov013_020fa848(a, b, c, a->mUnk_bd30);
            if (a->mUnk_bd5c != -1) {
                a->mUnk_bc60 = a->mUnk_bd7c + a->mUnk_bd5c;
                func_ov015_02108ec0(a->mUnk_bd58[a->mUnk_bc60]);
                func_0208df44(a->mUnk_b5e4[(a->mUnk_bd7c + a->mUnk_bd5c) % 5], 0, 2, 2, 0, 0);
                a->mUnk_bd6e = 5;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x23);
            } else if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, f, 0, 0);
                a->mUnk_bd69 = f;
                a->mUnk_bd6e = 10;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
            }
            break;
        case 5:
            z = 0;
            MIi_CpuClear16(z, a->mUnk_bc58, 4);
            func_ov015_02108da0(a->mUnk_bc58);
            a->mUnk_bd6e = 8;
            break;
        case 8:
            if (a->mUnk_b5e4[(a->mUnk_bd7c + a->mUnk_bd5c) % 5]->mUnk_64 == 0) {
                n = 4;
                if (a->mUnk_bd78 < 5) {
                    n = a->mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + 4) % 5], 1);
                OFFSET_PTR(Unk021033d4B, a, 0xb648)->func_v1(1);
                a->mUnk_bd6e = 9;
            }
            break;
        case 9:
            i = 0;
            k = a->mUnk_bd7c;
            for (; i < 4; i++) {
                o = a->mUnk_b5e4[(k + i) % 5];
                if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                    f = 0;
                }
            }
            if (f == 1) {
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101adc(a);
                    if (a->mUnk_bd30 != 0) {
                        func_020b20b0(a->mUnk_bd30);
                        a->mUnk_bd30 = 0;
                    }
                    if (a->mUnk_bd58 != 0) {
                        func_020b20b0(a->mUnk_bd58);
                        a->mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50000));
                    a->func_ov013_020fafb4(14);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                n = 4;
                if (a->mUnk_bd78 < 5) {
                    n = a->mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + 4) % 5], 1);
                OFFSET_PTR(Unk021033d4B, a, 0xb648)->func_v1(1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            k = 0;
            for (i = 0; i < 4; i++) {
                if (a->mUnk_b5e4 != 0) {
                    o = a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5];
                    if (o != 0) {
                        if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                            f = k;
                        }
                    } else {
                        f = 1;
                    }
                }
            }
            if (f == 1) {
                if (a->mUnk_bd69 == 0) {
                    func_ov013_02101adc(a);
                    if (a->mUnk_bd30 != 0) {
                        func_020b20b0(a->mUnk_bd30);
                        a->mUnk_bd30 = 0;
                    }
                    if (a->mUnk_bd58 != 0) {
                        func_020b20b0(a->mUnk_bd58);
                        a->mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(a, func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020faeec(a);
                }
            }
            break;
        case 18:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd5004a));
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60--;
                } else if (a->func_ov013_020ff9e4(b, c)) {
                    func_0208df44(a->mUnk_b600, 0, 2, f, 0, 0);
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = f;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = f;
                    }
                    a->mUnk_bd6e = 11;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = f;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = f;
                    }
                    a->mUnk_bd6e = 11;
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
