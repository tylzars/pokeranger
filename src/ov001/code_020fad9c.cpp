#include "ov001/code_020fad9c.h"
#include "main/code_020a56a0.h"
#include "main/code_020a5d28.h"
#include "main/code_020a5df4.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "ov001/code_020fe6b8.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

// non-matching: size, frame: the first modulo of the loaded word at +8 is repeated in the body (an adds r0, r5; ldr r1;
// blx before each of the two additions of 0x12c, with r5 loaded once before the first compare); here the first
// remainder in r1 is reused, so the body has one division fewer; 12 bytes smaller
void func_ov001_020fad9c(Unk020fad9c *a) {
    u32 r6;
    u32 r5;
    s32 v;
    s32 x;
    s32 y;
    Unk020fb6ccB *d;
    Unk020fad9cE *e;
    if (a->mUnk_1c != 0) {
        func_020a60ec(&a->mUnk_10, 0xe2, 1);
        a->mUnk_1c = 0;
    }
    reg_GX_POWCNT;
    a->mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? 1 : 0;
    a->mUnk_0e = 1;
    v = func_020a5a10(data_020f4fb0, 0x32);
    r6 = a->mUnk_08;
    a->mUnk_08 = a->mUnk_08 + (v != 0 ? 2 : 1);
    if (a->mUnk_0e != 0) {
        r5 = a->mUnk_08;
        if (r5 % 0xc6c > 0x84 && r5 % 0xc6c < 0x12c) {
            x = r5 % 0xc6c + 0x12c;
            y = r6 % 0xc6c + 0x12c;
            x = x * x * x / 0x493e0 / 50;
            y = y * y * y / 0x493e0 / 50;
            if (x != y) {
                a->mUnk_20.func_v8(0x7f);
                a->mUnk_20.func_v2(0x50);
            }
        }
        if (r6 % 0xc6c < 0x12c && a->mUnk_08 % 0xc6c >= 0x12c) {
            func_020a5c0c(data_020f4fb8, 0x7f);
            func_020a5d28(data_020f4fb8, 0x2012);
        }
        if (r6 / 0xc6c != a->mUnk_08 / 0xc6c) {
            data_ov001_020ff620 = 0;
            d = a->mUnk_00;
            if (d != 0) {
                d->mUnk_00 = 0;
                d->mUnk_04 = 0;
                data_ov001_020ff620 = d;
                func_ov001_020fe8b8(&d->mUnk_08, 1, data_ov001_020ff604, 128, 128, data_ov001_020ff5ec, 64);
                func_ov001_020fe8b8(&d->mUnk_1c, 1, data_ov001_020ff5d8, 32, 32, data_ov001_020ff5c4, 64);
            }
            a->mUnk_0c = (a->mUnk_0c + 1) % 3;
            switch (a->mUnk_0c) {
                case 0:
                    e = a->mUnk_04;
                    if (e != 0) {
                        e->mUnk_00 = data_ov001_020fef90;
                        func_ov001_020fe8b8(&e->mUnk_04[0], 1, data_ov001_020ff5a4, 196, 102, data_ov001_020ff584, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[1], 1, data_ov001_020ff560, 181, 115, data_ov001_020ff53c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[2], 1, data_ov001_020ff51c, 130, 90, data_ov001_020ff4fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[3], 6, data_ov001_020ff4dc, 253, 50, data_ov001_020ff4bc, 64);
                        func_ov001_020fea0c(&e->mUnk_04[4], 6, data_ov001_020feb40, 16, 8, data_ov001_020feafc, 16);
                        func_ov001_020fe8b8(&e->mUnk_04[5], 3, data_ov001_020ff4a4, 256, 32, data_ov001_020ff48c, 32);
                        e->mUnk_00 = data_ov001_020fef6c;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff474, 256, 192, data_ov001_020ff45c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 1, data_ov001_020ff448, 108, 47, data_ov001_020ff434, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 1, data_ov001_020ff420, 108, 47, data_ov001_020ff40c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 1, data_ov001_020ff3f8, 108, 47, data_ov001_020ff3e4, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 1, data_ov001_020ff3d0, 18, 23, data_ov001_020ff3bc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 1, data_ov001_020ff3a8, 6, 7, data_ov001_020ff394, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[12], 1, data_ov001_020ff37c, 36, 180, data_ov001_020ff364, 64);
                    }
                    break;
                case 1:
                    e = a->mUnk_04;
                    if (e != 0) {
                        e->mUnk_00 = data_ov001_020fef90;
                        func_ov001_020fe8b8(&e->mUnk_04[0], 1, data_ov001_020ff5a4, 196, 102, data_ov001_020ff584, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[1], 1, data_ov001_020ff560, 181, 115, data_ov001_020ff53c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[2], 1, data_ov001_020ff51c, 130, 90, data_ov001_020ff4fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[3], 6, data_ov001_020ff4dc, 253, 50, data_ov001_020ff4bc, 64);
                        func_ov001_020fea0c(&e->mUnk_04[4], 6, data_ov001_020feb40, 16, 8, data_ov001_020feafc, 16);
                        func_ov001_020fe8b8(&e->mUnk_04[5], 3, data_ov001_020ff4a4, 256, 32, data_ov001_020ff48c, 32);
                        e->mUnk_00 = data_ov001_020fef84;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff34c, 256, 192, data_ov001_020ff334, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 6, data_ov001_020ff320, 128, 150, data_ov001_020ff30c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 1, data_ov001_020ff2f8, 32, 32, data_ov001_020ff2e4, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 1, data_ov001_020ff2d0, 32, 16, data_ov001_020ff2bc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 1, data_ov001_020ff2a4, 16, 16, data_ov001_020ff28c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 1, data_ov001_020ff274, 32, 16, data_ov001_020ff25c, 64);
                    }
                    break;
                case 2:
                    e = a->mUnk_04;
                    if (e != 0) {
                        func_ov001_020fb59c(e);
                        e->mUnk_00 = data_ov001_020fef60;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff244, 256, 192, data_ov001_020ff22c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 6, data_ov001_020ff214, 217, 160, data_ov001_020ff1fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 3, data_ov001_020ff1e4, 100, 116, data_ov001_020ff1cc, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 3, data_ov001_020ff1b4, 108, 141, data_ov001_020ff19c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 3, data_ov001_020ff184, 256, 118, data_ov001_020ff16c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 3, data_ov001_020ff154, 57, 110, data_ov001_020ff13c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[12], 3, data_ov001_020ff124, 72, 119, data_ov001_020ff10c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[13], 3, data_ov001_020ff0f4, 155, 78, data_ov001_020ff0dc, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[14], 3, data_ov001_020ff0c4, 55, 31, data_ov001_020ff0ac, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[15], 3, data_ov001_020ff094, 45, 36, data_ov001_020ff07c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[16], 3, data_ov001_020ff064, 80, 50, data_ov001_020ff04c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[17], 3, data_ov001_020ff034, 74, 44, data_ov001_020ff01c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[18], 3, data_ov001_020ff004, 25, 22, data_ov001_020fefec, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[19], 1, data_ov001_020fefd4, 32, 32, data_ov001_020fefbc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[20], 1, data_ov001_020fefa8, 35, 189, data_ov001_020fef94, 64);
                    }
                    break;
            }
        }
        if ((r6 - 1) / 0xc6c != (a->mUnk_08 - 1) / 0xc6c) {
            a->mUnk_18 = 60;
        }
        if (func_020a60dc(&a->mUnk_10) == 0 && (r6 - 1) % 0xc6c < 0x168 && (a->mUnk_08 - 1) % 0xc6c >= 0x168) {
            a->mUnk_1c = 1;
            a->mUnk_18 = 0;
            a->mUnk_14 = 0x7f;
        }
    } else if (a->mUnk_0f == 0 && func_020a60dc(&a->mUnk_10) == 0 && a->mUnk_08 % 0xc6c > 13) {
        a->mUnk_1c = 1;
        a->mUnk_18 = 0;
        a->mUnk_14 = 0x7f;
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
