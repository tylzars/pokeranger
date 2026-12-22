#include "main/code_020b62ac.h"
#include "main/code_020b5504.h"
#include "main/code_02001184.h"

#pragma thumb off

void func_020b64ec(Unk020b5504B *a, Unk020b5214B *b) {
    a->mUnk_04 = b;
    a->mUnk_00 = 0;
    a->mUnk_0c = 0;
    a->mUnk_08 = 0;
    a->mUnk_10 = 0;
}

u32 func_020b64cc(Unk020b5504B *a) {
    if (a->mUnk_00 < 0xffff) {
        a->mUnk_00 = a->mUnk_00 + 1;
    }
    return a->mUnk_00;
}

u32 func_020b64b4(Unk020b5504B *a) {
    if (a->mUnk_00 != 0) {
        a->mUnk_00 = a->mUnk_00 - 1;
    }
    return a->mUnk_00;
}

void func_020b6494(Unk020b6494 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_00 = a->mUnk_00 | 1;
}
#pragma thumb on

#pragma thumb off

Unk02007558 *func_020b6480(Unk02007558 *a) {
    func_020b6468(a);
    return a;
}
#pragma thumb on

#pragma thumb off

void func_020b6468(Unk02007558 *a) {
    func_020b641c((Unk020b6494 *) a);
    func_020b63d0((Unk020b6494 *) a);
}
#pragma thumb on

#pragma thumb off

void func_020b641c(Unk020b6494 *a) {
    if (a->mUnk_04 == 0) {
        return;
    }
    if (func_020b64b4(a->mUnk_04) == 0) {
        func_020b5848(data_020f5004, a->mUnk_04);
    }
    a->mUnk_04 = 0;
    a->mUnk_00 &= ~4;
}
#pragma thumb on

#pragma thumb off

void func_020b63d0(Unk020b6494 *a) {
    if (a->mUnk_08 == 0) {
        return;
    }
    if (func_020b64b4(a->mUnk_08) == 0) {
        func_020b567c(data_020f5004, a->mUnk_08);
    }
    a->mUnk_08 = 0;
    a->mUnk_00 &= ~8;
}
#pragma thumb on

#pragma thumb off

u32 func_020b63b8(Unk020b63a0 *a) {
    Unk020b5504B *p = a->mUnk_04;
    if (p != 0) {
        return p->mUnk_04->mUnk_00;
    }
    return 0;
}

u32 func_020b63a0(Unk020b63a0 *a) {
    Unk020b5504B *p = a->mUnk_08;
    if (p != 0) {
        return p->mUnk_04->mUnk_00;
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

u32 func_020b62ac(Unk020b62ac *a, u32 b, u32 c) {
    Unk020b5504B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b6468((Unk02007558 *) a);
    if (b != 0 && a->mUnk_04 == 0) {
        if ((a->mUnk_00 & 1) != 0) {
            n = func_020b5958(data_020f5004, b);
        } else {
            n = func_020b589c(data_020f5004, b);
        }
        if (n == 0) {
            return 0;
        }
        a->mUnk_04 = n;
        func_020b64cc(n);
    }
    if (c != 0 && a->mUnk_08 == 0) {
        if ((a->mUnk_00 & 1) != 0) {
            n = func_020b578c(data_020f5004, c);
        } else {
            n = func_020b56d0(data_020f5004, c);
        }
        if (n == 0) {
            return 0;
        }
        a->mUnk_08 = n;
        func_020b64cc(n);
    }
    a->mUnk_00 |= 2;
    return 1;
}
#pragma thumb on
