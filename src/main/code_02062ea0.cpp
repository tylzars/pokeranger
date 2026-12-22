#include "main/code_02062ea0.h"
#include "main/code_0200140c.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"
#include "main/code_0206fd84.h"

#pragma thumb on

struct Unk02062ea0A {
    UnkStruct_020b2690 *v;
    Unk02062ea0A() {}
    ~Unk02062ea0A() {}
};
signed char data_020e7d3c[15] = {1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4};

void func_02062ea0(Unk02063384 *a) {
    Unk02062ea0A c;
    UnkStruct_020b2690 *b = (UnkStruct_020b2690 *) a;
    c.v = func_0200140c(&data_020f1864->mUnk_00, &b);
    UnkStruct_020b2690 *d;
    u32 i;
    if (a->mUnk_0b0[0] == 0) {
        a->mUnk_0b0[0] = new InfoHpGaugeObj(0);
        func_0202a088(a->mUnk_0b0[0], a->mUnk_038, 1, 1);
        func_02029f10(a->mUnk_0b0[0], 50, 10);
        func_0202a148(a->mUnk_0b0[0], data_020e7d3c[0]);
        func_02029ee4(a->mUnk_0b0[0], 1);
        for (i = 1; i < 15; i++) {
            a->mUnk_0b0[i] = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
            func_02029f10(a->mUnk_0b0[i], i * 12 + 50, 10);
            func_0202a148(a->mUnk_0b0[i], data_020e7d3c[i]);
            func_02029ee4(a->mUnk_0b0[i], 1);
        }
        if (a->mUnk_058 == 0) {
            a->mUnk_058 = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
            func_02029f10(a->mUnk_058, 26, 19);
            func_0202a148(a->mUnk_058, 0);
            func_02029ee4(a->mUnk_058, 1);
        }
    }
    if (a->mUnk_05c == 0) {
        a->mUnk_05c = new InfoHpGaugeObj(0);
        func_0202a088(a->mUnk_05c, a->mUnk_03c, 1, 1);
        func_02029f10(a->mUnk_05c, 20, 21);
        func_0202a148(a->mUnk_05c, 0);
        func_02029ee4(a->mUnk_05c, 1);
    }
    if (a->mUnk_060[0] == 0) {
        for (i = 0; i < 2; i++) {
            a->mUnk_060[i] = new InfoHpGaugeObj(*a->mUnk_05c);
            func_02029f10(a->mUnk_060[i], i * 10 + 15, 17);
            func_0202a148(a->mUnk_060[i], 1);
            func_02029ee4(a->mUnk_060[i], 1);
        }
        for (i = 0; i < 2; i++) {
            a->mUnk_068[i] = new InfoHpGaugeObj(*a->mUnk_05c);
            func_02029f10(a->mUnk_068[i], i * 6 + 20, 31);
            func_0202a148(a->mUnk_068[i], 11);
            func_02029ee4(a->mUnk_068[i], 1);
        }
    }
    if (a->mUnk_074[0] == 0) {
        a->mUnk_074[0] = new InfoHpGaugePointObj(0);
        func_0202a088(a->mUnk_074[0], a->mUnk_040, 3, 1);
        func_02029f10(a->mUnk_074[0], 50, 10);
        func_02029ee4(a->mUnk_074[0], 1);
        for (i = 1; i < 15; i++) {
            if (a->mUnk_074[i] == 0) {
                a->mUnk_074[i] = new InfoHpGaugePointObj(*a->mUnk_074[0]);
            }
            func_02029f10(a->mUnk_074[i], i * 12 + 50, 10);
            func_0202a148(a->mUnk_074[i], 1);
            func_02029ee4(a->mUnk_074[i], 1);
        }
    }
    if (a->mUnk_0ec[0] == 0) {
        a->mUnk_0ec[0] = new InfoHpGaugeObj(0x800);
        func_0202a088(a->mUnk_0ec[0], a->mUnk_044, 4, 1);
        func_02029f10(a->mUnk_0ec[0], 57, 28);
        func_02029ee4(a->mUnk_0ec[0], 1);
        func_02029f5c(a->mUnk_0ec[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (a->mUnk_0ec[i] == 0) {
            a->mUnk_0ec[i] = new InfoHpGaugeObj(*a->mUnk_0ec[0]);
        }
        func_02029f10(a->mUnk_0ec[i], i * 36 + 57, 28);
        func_0202a148(a->mUnk_0ec[i], i);
        func_02029ee4(a->mUnk_0ec[i], 1);
    }
    if (a->mUnk_070 == 0) {
        a->mUnk_070 = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
        func_02029f10(a->mUnk_070, 20, 21);
        func_0202a148(a->mUnk_070, 5);
        func_02029f5c(a->mUnk_070, 1);
    }
    d = c.v;
    func_0200140c(&data_020f1864->mUnk_00, &d);
}
