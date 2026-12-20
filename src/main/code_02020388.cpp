#include "main/code_02020388.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

// non-matching: size, frame: push {r4, lr} with no frame and the -1 built in r0, not push {r4, r5, lr} with a 4-byte
// frame and the -1 built in r4; 4 bytes smaller
void func_02020388(s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (d == -1) {
        d = data_020dd300[*(s32 *) ((u8 *) &data_020f194c + b * 24)];
    }
    b = b * 24;
    *(s32 *) ((u8 *) &data_020f1950 + b) = c;
    *(s32 *) ((u8 *) &data_020f1954 + b) = *(s32 *) ((u8 *) &data_020f1958 + b);
    *(s16 *) ((u8 *) &data_020f195c + b) = 0;
    *(s16 *) ((u8 *) &data_020f195e + b) = d;
    *(s16 *) ((u8 *) &data_020f1960 + b) += e;
    if (d == 0 && e == 0) {
        func_0202004c();
    }
}
