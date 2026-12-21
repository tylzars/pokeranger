#include "main/code_02062970.h"
#include "main/code_02062244.h"
#include "main/code_02062280.h"
#include "main/code_02062958.h"
#include "main/code_020627e0.h"
#include "main/code_0206239c.h"
#include "main/code_020623e4.h"
#include "main/code_02062ea0.h"
#include "main/code_02029e68.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"

#pragma thumb on

void func_02062970(Unk02063384 *a, s32 b, s32 c) {
    s32 d = 1;

    if (a->mUnk_058 != 0) {
        d = func_02029e68(a->mUnk_058);
    }
    func_02062958(a, b);
    func_02062940(a, c);
    a->mUnk_102 = a->mUnk_100;
    if (d == 0) {
        func_02062244((Unk02062244 *) a);
        func_020625b0((Unk02062244 *) a, (u16) a->mUnk_102, (u16) a->mUnk_102, 1);
    }
    func_020623e4((Unk02062244 *) a, (u16) a->mUnk_102, 1);
}

void func_020629d0(Unk02063384 *a) {
    s32 e = 1;
    s32 f = 0;
    s32 d;
    s32 i;
    u8 m;
    s32 k;

    if (a->mUnk_058 != 0) {
        e = func_02029e68(a->mUnk_058);
    }
    for (i = 0; i < 5; i++) {
        if (a->mUnk_112[i] != 0) {
            a->mUnk_112[i]--;
            if ((a->mUnk_108 & (1 << i)) != 0 && a->mUnk_112[i] == 0) {
                a->mUnk_108 ^= 1 << i;
                f = 1;
            }
            if ((a->mUnk_109 & (1 << i)) != 0) {
                if (a->mUnk_112[i] == 0) {
                    a->mUnk_109 ^= 1 << i;
                    a->mUnk_12c = 0;
                    f = 1;
                } else if ((a->mUnk_112[i] >> 3 & 1) != 0) {
                    a->mUnk_12c = -36;
                } else {
                    a->mUnk_12c = 0;
                }
            }
        }
    }
    d = 0;
    if (a->mUnk_104 != a->mUnk_106 && e == 0) {
        func_02062244((Unk02062244 *) a);
        a->mUnk_149 = func_0206239c((Unk02062244 *) a, (u16) (a->mUnk_102 - 1));
        d = 1;
    }
    if (a->mUnk_14a != 0) {
        a->mUnk_14a--;
    } else {
        if (a->mUnk_14f != 0) {
            a->mUnk_14f = 0;
            for (i = 0; i < 15; i++) {
                if (a->mUnk_074[i] != 0) {
                    if ((u8) (a->mUnk_074[i]->mUnk_51 + 252) <= 1) {
                        a->mUnk_14f = 1;
                        break;
                    }
                }
            }
        }
        if (a->mUnk_100 != a->mUnk_102) {
            if (a->mUnk_102 == -1) {
                a->mUnk_102 = a->mUnk_100;
                a->mUnk_149 = func_0206239c((Unk02062244 *) a, (u16) (a->mUnk_102 - 1));
                if (e == 0) {
                    func_020625b0((Unk02062244 *) a, (u16) a->mUnk_102, (u16) a->mUnk_102, 1);
                }
                d = 1;
            } else {
                k = (u16) a->mUnk_102;
                if (a->mUnk_100 > a->mUnk_102) {
                    a->mUnk_102 = a->mUnk_102 + 1;
                    a->mUnk_14a = 6;
                } else {
                    a->mUnk_102 = a->mUnk_102 - 1;
                    if (a->mUnk_100 != a->mUnk_102) {
                        a->mUnk_14f = 1;
                    }
                    a->mUnk_14a = 3;
                }
                if (e == 0) {
                    func_020625b0((Unk02062244 *) a, k, (u16) a->mUnk_102, 1);
                }
                d = 1;
                if (a->mUnk_102 > 1) {
                    m = a->mUnk_149;
                    a->mUnk_149 = func_0206239c((Unk02062244 *) a, (u16) (a->mUnk_102 - 1));
                    if (a->mUnk_149 < m) {
                        if (a->mUnk_149 == 1) {
                            a->mUnk_148 = 45;
                            a->mUnk_144 = 89;
                        } else if (a->mUnk_149 == 0) {
                            a->mUnk_148 = 45;
                            a->mUnk_144 = 90;
                        }
                    }
                }
            }
        }
    }
    func_020623e4((Unk02062244 *) a, (u16) a->mUnk_102, d);
    if (a->mUnk_148 != 0) {
        a->mUnk_148--;
        if (a->mUnk_148 == 0 && a->mUnk_100 != 0) {
            a->mUnk_134.func_v2(a->mUnk_144);
        }
    }
    if (f != 0 || a->mUnk_10c != a->mUnk_10d || a->mUnk_10a != a->mUnk_10b || a->mUnk_110 != a->mUnk_10e) {
        a->mUnk_10d = a->mUnk_10c;
        a->mUnk_10b = a->mUnk_10a;
        a->mUnk_10e = a->mUnk_110;
        if (e == 0) {
            func_02062280((Unk02062244 *) a, (u16) a->mUnk_10a);
        }
    }
    switch (a->mUnk_130) {
        case 0:
            a->mUnk_11e = 0;
            a->mUnk_11c = a->mUnk_11e;
            break;
        case 1:
            if (a->mUnk_11e > -36) {
                a->mUnk_11e -= 3;
                a->mUnk_11c -= 3;
            } else {
                a->mUnk_11e = -36;
                a->mUnk_11c = -36;
                a->mUnk_130 = 4;
            }
            break;
        case 2:
            if (a->mUnk_11e > -21) {
                a->mUnk_11e -= 3;
                a->mUnk_11c -= 3;
            } else {
                a->mUnk_11e = -21;
                a->mUnk_11c = -21;
                a->mUnk_130 = 4;
            }
            break;
        case 3:
            if (a->mUnk_11e < 0) {
                a->mUnk_11e += 3;
                a->mUnk_11c += 3;
            } else {
                a->mUnk_11e = 0;
                a->mUnk_11c = 0;
                a->mUnk_130 = 0;
            }
            break;
        case 4:
            break;
    }
    func_02063384(a);
}

s32 func_02062d28(Unk02063384 *a, s32 b, s32 c) {
    s32 x;
    s32 y;

    if (a->mUnk_14e != 0 && a->mUnk_05c != 0) {
        func_02062d74(a, &x, &y);
        if (b >= x - 16 && b <= x + 16 && c >= y - 16 && c <= y + 16) {
            return 1;
        }
    }
    return 0;
}

void func_02062d74(Unk02063384 *a, s32 *b, s32 *c) {
    if (a->mUnk_05c != 0) {
        *b = func_02029ef4(a->mUnk_05c);
        *c = func_02029eec(a->mUnk_05c);
    } else {
        *b = 20;
        *c = 21;
    }
}

void func_02062d9c(Unk02063384 *a) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if (a->mUnk_074[i] != 0) {
            if (a->mUnk_074[i] != 0) {
                a->mUnk_074[i]->vfunc_04();
            }
            a->mUnk_074[i] = 0;
        }
        if (a->mUnk_0b0[i] != 0) {
            if (a->mUnk_0b0[i] != 0) {
                a->mUnk_0b0[i]->vfunc_04();
            }
            a->mUnk_0b0[i] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (a->mUnk_0ec[i] != 0) {
            if (a->mUnk_0ec[i] != 0) {
                a->mUnk_0ec[i]->vfunc_04();
            }
            a->mUnk_0ec[i] = 0;
        }
    }
    if (a->mUnk_070 != 0) {
        if (a->mUnk_070 != 0) {
            a->mUnk_070->vfunc_04();
        }
        a->mUnk_070 = 0;
    }
    if (a->mUnk_058 != 0) {
        if (a->mUnk_058 != 0) {
            a->mUnk_058->vfunc_04();
        }
        a->mUnk_058 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (a->mUnk_060[i] != 0) {
            if (a->mUnk_060[i] != 0) {
                a->mUnk_060[i]->vfunc_04();
            }
            a->mUnk_060[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (a->mUnk_068[i] != 0) {
            if (a->mUnk_068[i] != 0) {
                a->mUnk_068[i]->vfunc_04();
            }
            a->mUnk_068[i] = 0;
        }
    }
    if (a->mUnk_05c != 0) {
        if (a->mUnk_05c != 0) {
            a->mUnk_05c->vfunc_04();
        }
        a->mUnk_05c = 0;
    }
}

InfoHpGaugeObj::~InfoHpGaugeObj() {}
