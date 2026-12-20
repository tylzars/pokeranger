#include "ov000/code_020fcc28.h"
#include "ov000/code_020fd000.h"
#include "ov000/code_02100b68.h"
#include "main/code_020a56a0.h"
#include "main/code_020a5d28.h"
#include "main/code_020a5df4.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "registers.h"

extern u8 data_ov000_02100fc4[];
extern u8 data_ov000_02101008[];
extern u8 data_ov000_021017f0[];
extern u8 data_ov000_021017fc[];
extern u8 data_ov000_02101814[];
extern u8 data_ov000_02101820[];
extern u8 data_ov000_02101824[];
extern u8 data_ov000_02101838[];
extern u8 data_ov000_0210184c[];
extern u8 data_ov000_02101864[];
extern u8 data_ov000_0210187c[];
extern u8 data_ov000_02101894[];
extern u8 data_ov000_021018ac[];
extern u8 data_ov000_021018c4[];
extern u8 data_ov000_021018dc[];
extern u8 data_ov000_021018f4[];
extern u8 data_ov000_0210190c[];
extern u8 data_ov000_02101924[];
extern u8 data_ov000_0210193c[];
extern u8 data_ov000_02101954[];
extern u8 data_ov000_0210196c[];
extern u8 data_ov000_02101984[];
extern u8 data_ov000_0210199c[];
extern u8 data_ov000_021019b4[];
extern u8 data_ov000_021019cc[];
extern u8 data_ov000_021019e4[];
extern u8 data_ov000_021019fc[];
extern u8 data_ov000_02101a14[];
extern u8 data_ov000_02101a2c[];
extern u8 data_ov000_02101a44[];
extern u8 data_ov000_02101a5c[];
extern u8 data_ov000_02101a74[];
extern u8 data_ov000_02101a8c[];
extern u8 data_ov000_02101aa4[];
extern u8 data_ov000_02101abc[];
extern u8 data_ov000_02101ad4[];
extern u8 data_ov000_02101aec[];
extern u8 data_ov000_02101b04[];
extern u8 data_ov000_02101b1c[];
extern u8 data_ov000_02101b34[];
extern u8 data_ov000_02101b4c[];
extern u8 data_ov000_02101b60[];
extern u8 data_ov000_02101b74[];
extern u8 data_ov000_02101b88[];
extern u8 data_ov000_02101b9c[];
extern u8 data_ov000_02101bb0[];
extern u8 data_ov000_02101bc4[];
extern u8 data_ov000_02101bdc[];
extern u8 data_ov000_02101bf4[];
extern u8 data_ov000_02101c0c[];
extern u8 data_ov000_02101c24[];
extern u8 data_ov000_02101c38[];
extern u8 data_ov000_02101c4c[];
extern u8 data_ov000_02101c60[];
extern u8 data_ov000_02101c74[];
extern u8 data_ov000_02101c88[];
extern u8 data_ov000_02101c9c[];
extern u8 data_ov000_02101cb0[];
extern u8 data_ov000_02101cc4[];
extern u8 data_ov000_02101cd8[];
extern u8 data_ov000_02101cec[];
extern u8 data_ov000_02101d04[];
extern u8 data_ov000_02101d1c[];
extern u8 data_ov000_02101d34[];
extern u8 data_ov000_02101d4c[];
extern u8 data_ov000_02101d6c[];
extern u8 data_ov000_02101d8c[];
extern u8 data_ov000_02101dac[];
extern u8 data_ov000_02101dcc[];
extern u8 data_ov000_02101df0[];
extern u8 data_ov000_02101e14[];
extern u8 data_ov000_02101e34[];
extern u8 data_ov000_02101e54[];
extern u8 data_ov000_02101e68[];
extern u8 data_ov000_02101e7c[];
extern u8 data_ov000_02101e94[];

#pragma thumb on

// non-matching: size, frame: 12 bytes smaller; the u32 remainder by 3180 computed once at the branch start vs again in
// the body; mUnk_08 loaded into r0 vs r5 at the branch start
void func_ov000_020fcc28(Unk020fcc28 *a) {
    Unk020fdb7cB *q;
    Unk020fcc28C *p;
    s32 v;
    u32 b;
    u32 c;
    s32 d;
    s32 e;

    if (a->mUnk_1c != 0) {
        func_020a60ec(&a->mUnk_10, 226, 1);
        a->mUnk_1c = 0;
    }
    if (((reg_GX_POWCNT & 0x8000) >> 15) == 0) {
        if (a->mUnk_0e == 0) {
            v = 1;
        } else {
            v = 0;
        }
    } else {
        v = a->mUnk_0e;
    }
    a->mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? 1 : 0;
    if (v != 0) {
        data_ov000_02101ec4 = 0;
        q = a->mUnk_00;
        if (q != 0) {
            q->mUnk_00 = 0;
            q->mUnk_04 = 0;
            data_ov000_02101ec4 = q;
            func_ov000_02100d68(&q->mUnk_08, 1, data_ov000_02101e94, 128, 128, data_ov000_02101e7c, 64);
            func_ov000_02100d68(&q->mUnk_1c, 1, data_ov000_02101e68, 32, 32, data_ov000_02101e54, 64);
        }
        switch (a->mUnk_0c) {
            case 0:
                p = a->mUnk_04;
                if (p != 0) {
                    p->mUnk_00 = data_ov000_02101820;
                    func_ov000_02100d68(&p->mUnk_04[0], 1, data_ov000_02101e34, 196, 102, data_ov000_02101e14, 512);
                    func_ov000_02100d68(&p->mUnk_04[1], 1, data_ov000_02101df0, 181, 115, data_ov000_02101dcc, 512);
                    func_ov000_02100d68(&p->mUnk_04[2], 1, data_ov000_02101dac, 130, 90, data_ov000_02101d8c, 64);
                    func_ov000_02100d68(&p->mUnk_04[3], 6, data_ov000_02101d6c, 253, 50, data_ov000_02101d4c, 64);
                    func_ov000_02100ebc(&p->mUnk_04[4], 6, data_ov000_02101008, 16, 8, data_ov000_02100fc4, 16);
                    func_ov000_02100d68(&p->mUnk_04[5], 3, data_ov000_02101d34, 256, 32, data_ov000_02101d1c, 32);
                    p->mUnk_00 = data_ov000_021017fc;
                    func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101d04, 256, 192, data_ov000_02101cec, 512);
                    func_ov000_02100d68(&p->mUnk_04[7], 1, data_ov000_02101cd8, 108, 47, data_ov000_02101cc4, 64);
                    func_ov000_02100d68(&p->mUnk_04[8], 1, data_ov000_02101cb0, 108, 47, data_ov000_02101c9c, 64);
                    func_ov000_02100d68(&p->mUnk_04[9], 1, data_ov000_02101c88, 108, 47, data_ov000_02101c74, 64);
                    func_ov000_02100d68(&p->mUnk_04[10], 1, data_ov000_02101c60, 18, 23, data_ov000_02101c4c, 64);
                    func_ov000_02100d68(&p->mUnk_04[11], 1, data_ov000_02101c38, 6, 7, data_ov000_02101c24, 64);
                    func_ov000_02100d68(&p->mUnk_04[12], 1, data_ov000_02101c0c, 36, 180, data_ov000_02101bf4, 64);
                }
                break;
            case 1:
                p = a->mUnk_04;
                if (p != 0) {
                    p->mUnk_00 = data_ov000_02101820;
                    func_ov000_02100d68(&p->mUnk_04[0], 1, data_ov000_02101e34, 196, 102, data_ov000_02101e14, 512);
                    func_ov000_02100d68(&p->mUnk_04[1], 1, data_ov000_02101df0, 181, 115, data_ov000_02101dcc, 512);
                    func_ov000_02100d68(&p->mUnk_04[2], 1, data_ov000_02101dac, 130, 90, data_ov000_02101d8c, 64);
                    func_ov000_02100d68(&p->mUnk_04[3], 6, data_ov000_02101d6c, 253, 50, data_ov000_02101d4c, 64);
                    func_ov000_02100ebc(&p->mUnk_04[4], 6, data_ov000_02101008, 16, 8, data_ov000_02100fc4, 16);
                    func_ov000_02100d68(&p->mUnk_04[5], 3, data_ov000_02101d34, 256, 32, data_ov000_02101d1c, 32);
                    p->mUnk_00 = data_ov000_02101814;
                    func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101bdc, 256, 192, data_ov000_02101bc4, 512);
                    func_ov000_02100d68(&p->mUnk_04[7], 6, data_ov000_02101bb0, 128, 150, data_ov000_02101b9c, 64);
                    func_ov000_02100d68(&p->mUnk_04[8], 1, data_ov000_02101b88, 32, 32, data_ov000_02101b74, 64);
                    func_ov000_02100d68(&p->mUnk_04[9], 1, data_ov000_02101b60, 32, 16, data_ov000_02101b4c, 64);
                    func_ov000_02100d68(&p->mUnk_04[10], 1, data_ov000_02101b34, 16, 16, data_ov000_02101b1c, 64);
                    func_ov000_02100d68(&p->mUnk_04[11], 1, data_ov000_02101b04, 32, 16, data_ov000_02101aec, 64);
                }
                break;
            case 2:
                p = a->mUnk_04;
                if (p != 0) {
                    func_ov000_020fda54(p);
                    p->mUnk_00 = data_ov000_021017f0;
                    func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101ad4, 256, 192, data_ov000_02101abc, 512);
                    func_ov000_02100d68(&p->mUnk_04[7], 6, data_ov000_02101aa4, 217, 160, data_ov000_02101a8c, 64);
                    func_ov000_02100d68(&p->mUnk_04[8], 3, data_ov000_02101a74, 100, 116, data_ov000_02101a5c, 32);
                    func_ov000_02100d68(&p->mUnk_04[9], 3, data_ov000_02101a44, 108, 141, data_ov000_02101a2c, 32);
                    func_ov000_02100d68(&p->mUnk_04[10], 3, data_ov000_02101a14, 256, 118, data_ov000_021019fc, 32);
                    func_ov000_02100d68(&p->mUnk_04[11], 3, data_ov000_021019e4, 57, 110, data_ov000_021019cc, 32);
                    func_ov000_02100d68(&p->mUnk_04[12], 3, data_ov000_021019b4, 72, 119, data_ov000_0210199c, 32);
                    func_ov000_02100d68(&p->mUnk_04[13], 3, data_ov000_02101984, 155, 78, data_ov000_0210196c, 32);
                    func_ov000_02100d68(&p->mUnk_04[14], 3, data_ov000_02101954, 55, 31, data_ov000_0210193c, 32);
                    func_ov000_02100d68(&p->mUnk_04[15], 3, data_ov000_02101924, 45, 36, data_ov000_0210190c, 32);
                    func_ov000_02100d68(&p->mUnk_04[16], 3, data_ov000_021018f4, 80, 50, data_ov000_021018dc, 32);
                    func_ov000_02100d68(&p->mUnk_04[17], 3, data_ov000_021018c4, 74, 44, data_ov000_021018ac, 32);
                    func_ov000_02100d68(&p->mUnk_04[18], 3, data_ov000_02101894, 25, 22, data_ov000_0210187c, 32);
                    func_ov000_02100d68(&p->mUnk_04[19], 1, data_ov000_02101864, 32, 32, data_ov000_0210184c, 64);
                    func_ov000_02100d68(&p->mUnk_04[20], 1, data_ov000_02101838, 35, 189, data_ov000_02101824, 64);
                }
                break;
        }
        a->mUnk_08 = 0;
    }
    s32 f = func_020a5a10(data_020f4fb0, 50);
    b = a->mUnk_08;
    a->mUnk_08 = a->mUnk_08 + (f != 0 ? 2 : 1);
    if (a->mUnk_0e != 0) {
        c = a->mUnk_08;
        if (c % 3180 > 132 && c % 3180 < 300) {
            d = c % 3180 + 300;
            e = b % 3180 + 300;
            if (d * d * d / 300000 / 50 != e * e * e / 300000 / 50) {
                a->mUnk_20.func_v2(80);
            }
        }
        if (b % 3180 < 300 && a->mUnk_08 % 3180 >= 300) {
            func_020a5c0c(data_020f4fb8, 127);
            func_020a5d28(data_020f4fb8, 0x2012);
        }
        if (b / 3180 != a->mUnk_08 / 3180) {
            data_ov000_02101ec4 = 0;
            q = a->mUnk_00;
            if (q != 0) {
                q->mUnk_00 = 0;
                q->mUnk_04 = 0;
                data_ov000_02101ec4 = q;
                func_ov000_02100d68(&q->mUnk_08, 1, data_ov000_02101e94, 128, 128, data_ov000_02101e7c, 64);
                func_ov000_02100d68(&q->mUnk_1c, 1, data_ov000_02101e68, 32, 32, data_ov000_02101e54, 64);
            }
            a->mUnk_0c = (a->mUnk_0c + 1) % 3;
            switch (a->mUnk_0c) {
                case 0:
                    p = a->mUnk_04;
                    if (p != 0) {
                        p->mUnk_00 = data_ov000_02101820;
                        func_ov000_02100d68(&p->mUnk_04[0], 1, data_ov000_02101e34, 196, 102, data_ov000_02101e14, 512);
                        func_ov000_02100d68(&p->mUnk_04[1], 1, data_ov000_02101df0, 181, 115, data_ov000_02101dcc, 512);
                        func_ov000_02100d68(&p->mUnk_04[2], 1, data_ov000_02101dac, 130, 90, data_ov000_02101d8c, 64);
                        func_ov000_02100d68(&p->mUnk_04[3], 6, data_ov000_02101d6c, 253, 50, data_ov000_02101d4c, 64);
                        func_ov000_02100ebc(&p->mUnk_04[4], 6, data_ov000_02101008, 16, 8, data_ov000_02100fc4, 16);
                        func_ov000_02100d68(&p->mUnk_04[5], 3, data_ov000_02101d34, 256, 32, data_ov000_02101d1c, 32);
                        p->mUnk_00 = data_ov000_021017fc;
                        func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101d04, 256, 192, data_ov000_02101cec, 512);
                        func_ov000_02100d68(&p->mUnk_04[7], 1, data_ov000_02101cd8, 108, 47, data_ov000_02101cc4, 64);
                        func_ov000_02100d68(&p->mUnk_04[8], 1, data_ov000_02101cb0, 108, 47, data_ov000_02101c9c, 64);
                        func_ov000_02100d68(&p->mUnk_04[9], 1, data_ov000_02101c88, 108, 47, data_ov000_02101c74, 64);
                        func_ov000_02100d68(&p->mUnk_04[10], 1, data_ov000_02101c60, 18, 23, data_ov000_02101c4c, 64);
                        func_ov000_02100d68(&p->mUnk_04[11], 1, data_ov000_02101c38, 6, 7, data_ov000_02101c24, 64);
                        func_ov000_02100d68(&p->mUnk_04[12], 1, data_ov000_02101c0c, 36, 180, data_ov000_02101bf4, 64);
                    }
                    break;
                case 1:
                    p = a->mUnk_04;
                    if (p != 0) {
                        p->mUnk_00 = data_ov000_02101820;
                        func_ov000_02100d68(&p->mUnk_04[0], 1, data_ov000_02101e34, 196, 102, data_ov000_02101e14, 512);
                        func_ov000_02100d68(&p->mUnk_04[1], 1, data_ov000_02101df0, 181, 115, data_ov000_02101dcc, 512);
                        func_ov000_02100d68(&p->mUnk_04[2], 1, data_ov000_02101dac, 130, 90, data_ov000_02101d8c, 64);
                        func_ov000_02100d68(&p->mUnk_04[3], 6, data_ov000_02101d6c, 253, 50, data_ov000_02101d4c, 64);
                        func_ov000_02100ebc(&p->mUnk_04[4], 6, data_ov000_02101008, 16, 8, data_ov000_02100fc4, 16);
                        func_ov000_02100d68(&p->mUnk_04[5], 3, data_ov000_02101d34, 256, 32, data_ov000_02101d1c, 32);
                        p->mUnk_00 = data_ov000_02101814;
                        func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101bdc, 256, 192, data_ov000_02101bc4, 512);
                        func_ov000_02100d68(&p->mUnk_04[7], 6, data_ov000_02101bb0, 128, 150, data_ov000_02101b9c, 64);
                        func_ov000_02100d68(&p->mUnk_04[8], 1, data_ov000_02101b88, 32, 32, data_ov000_02101b74, 64);
                        func_ov000_02100d68(&p->mUnk_04[9], 1, data_ov000_02101b60, 32, 16, data_ov000_02101b4c, 64);
                        func_ov000_02100d68(&p->mUnk_04[10], 1, data_ov000_02101b34, 16, 16, data_ov000_02101b1c, 64);
                        func_ov000_02100d68(&p->mUnk_04[11], 1, data_ov000_02101b04, 32, 16, data_ov000_02101aec, 64);
                    }
                    break;
                case 2:
                    p = a->mUnk_04;
                    if (p != 0) {
                        func_ov000_020fda54(p);
                        p->mUnk_00 = data_ov000_021017f0;
                        func_ov000_02100d68(&p->mUnk_04[6], 4, data_ov000_02101ad4, 256, 192, data_ov000_02101abc, 512);
                        func_ov000_02100d68(&p->mUnk_04[7], 6, data_ov000_02101aa4, 217, 160, data_ov000_02101a8c, 64);
                        func_ov000_02100d68(&p->mUnk_04[8], 3, data_ov000_02101a74, 100, 116, data_ov000_02101a5c, 32);
                        func_ov000_02100d68(&p->mUnk_04[9], 3, data_ov000_02101a44, 108, 141, data_ov000_02101a2c, 32);
                        func_ov000_02100d68(&p->mUnk_04[10], 3, data_ov000_02101a14, 256, 118, data_ov000_021019fc, 32);
                        func_ov000_02100d68(&p->mUnk_04[11], 3, data_ov000_021019e4, 57, 110, data_ov000_021019cc, 32);
                        func_ov000_02100d68(&p->mUnk_04[12], 3, data_ov000_021019b4, 72, 119, data_ov000_0210199c, 32);
                        func_ov000_02100d68(&p->mUnk_04[13], 3, data_ov000_02101984, 155, 78, data_ov000_0210196c, 32);
                        func_ov000_02100d68(&p->mUnk_04[14], 3, data_ov000_02101954, 55, 31, data_ov000_0210193c, 32);
                        func_ov000_02100d68(&p->mUnk_04[15], 3, data_ov000_02101924, 45, 36, data_ov000_0210190c, 32);
                        func_ov000_02100d68(&p->mUnk_04[16], 3, data_ov000_021018f4, 80, 50, data_ov000_021018dc, 32);
                        func_ov000_02100d68(&p->mUnk_04[17], 3, data_ov000_021018c4, 74, 44, data_ov000_021018ac, 32);
                        func_ov000_02100d68(&p->mUnk_04[18], 3, data_ov000_02101894, 25, 22, data_ov000_0210187c, 32);
                        func_ov000_02100d68(&p->mUnk_04[19], 1, data_ov000_02101864, 32, 32, data_ov000_0210184c, 64);
                        func_ov000_02100d68(&p->mUnk_04[20], 1, data_ov000_02101838, 35, 189, data_ov000_02101824, 64);
                    }
                    break;
            }
        }
        if (v != 0 || (b - 1) / 3180 != (a->mUnk_08 - 1) / 3180) {
            a->mUnk_18 = 60;
        }
        if (func_020a60dc(&a->mUnk_10) == 0 && (b - 1) % 3180 < 360 && (a->mUnk_08 - 1) % 3180 >= 360) {
            a->mUnk_1c = 1;
            a->mUnk_18 = 0;
            a->mUnk_14 = 127;
        }
    } else {
        if (a->mUnk_0f == 0 && func_020a60dc(&a->mUnk_10) == 0 && a->mUnk_08 % 3180 > 13) {
            a->mUnk_1c = 1;
            a->mUnk_18 = 0;
            a->mUnk_14 = 127;
        }
    }
    if (a->mUnk_18 != 0) {
        a->mUnk_18 = a->mUnk_18 - 1;
        if (a->mUnk_18 == 0) {
            func_020a60cc(&a->mUnk_10, 1);
        }
        func_020a5f3c(data_020f4fb4, a->mUnk_14 * a->mUnk_18 / 60);
    } else {
        func_020a5f3c(data_020f4fb4, a->mUnk_14);
    }
}

#pragma thumb off
