#include "main/code_0204a378.h"
#include "main/code_020649b8.h"
#include "main/code_0204a000.h"
#include "main/code_02050400.h"
#include "main/code_0202c6c8.h"
#include "main/code_02022808.h"
#include "main/code_02028004.h"
#include "main/code_02066a68.h"
#include "main/code_02021cc0.h"
#include "main/code_02047c6c.h"
#include "main/code_0203336c.h"
#include "main/code_0204c000.h"
#include "main/code_0204d000.h"
#include "main/code_0204e000.h"
#include "main/code_0204e954.h"
#include "main/code_0204efa8.h"
#include "main/code_02096248.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_02028da8.h"
#include "main/code_020147d4.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02065244.h"
#include "main/code_020657c4.h"
#include "main/code_0206bfb4.h"
#include "main/code_020904dc.h"

#pragma thumb off

s32 UnkStruct_02049e1c::vfunc_3() {
    s32 r;
    s32 b;
    func_0204eb94(this);
    r = vfunc_2();
    func_0204a874(this);
    if (func_0204ac28(this) != 0) {
        return r;
    }
    if (func_0204ce20(this) != 0) {
        return r;
    }
    if (func_020490d8(this) != 0) {
        if (mUnk_1afd != 0) {
            if (func_0204a85c(this) == 0) {
                func_02022078(mUnk_19e8);
            }
        }
        return r;
    }
    if (mUnk_1a31 != 0) {
        func_0206c054(&mUnk_19b0);
    } else {
        func_02054598(mUnk_19dc);
        if (mUnk_19e0 != 0) {
            func_02054598(mUnk_19e0);
        }
        if (mUnk_1b2f != 0) {
            func_0202c984((Unk020346f0C *) &mUnk_1b4c);
            func_0202c90c((Unk020346f0C *) &mUnk_1b4c);
            func_0202c8e0((Unk020346f0C *) &mUnk_1b4c);
        } else {
            b = 1;
            if (mUnk_1aec == 19) {
                b = 0;
            }
            if (b != 0) {
                func_0202c984((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c984((Unk020346f0C *) &mUnk_1b4c);
            }
            func_0206c054(&mUnk_19b0);
            func_020649c4(&data_020f44b8);
            func_02065244(&mUnk_0798);
            func_020657c4(&mUnk_1948);
            if (b != 0) {
                func_0202c90c((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c90c((Unk020346f0C *) &mUnk_1b4c);
            }
            if (b != 0) {
                func_0202c8e0((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c8e0((Unk020346f0C *) &mUnk_1b4c);
            }
            if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 ||
                mUnk_1aec == 29) {
                if (mUnk_1afd != 0) {
                    if (func_0204a85c(this) == 0) {
                        func_02022078(mUnk_19e8);
                    }
                }
            }
        }
        func_02048fa8(this);
    }
    return r;
}

void UnkStruct_02049e1c::vfunc_6() {
    Unk02022808 *p;
    func_0204d058(this);
    if (func_0204ac28(this) != 0) {
        return;
    }
    if (func_0204ce20(this) != 0) {
        return;
    }
    if (func_020490d8(this) != 0) {
        return;
    }
    if (mUnk_1b2f != 0) {
        func_0202c938((Unk020346f0C *) &mUnk_1b4c);
    } else {
        func_0202c938((Unk020346f0C *) &mUnk_1924);
        func_0206c018(&mUnk_19b0);
    }
    func_0205f37c(&mUnk_0374);
    if (mUnk_1b48 != 0) {
        func_02028d8c((Unk02028d70 *) mUnk_1b48);
    }
    if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 || mUnk_1aec == 29) {
        if (mUnk_1afd != 0) {
            p = mUnk_19e8;
            func_02028320(&p->mUnk_5b48);
            func_02066a68(&p->mUnk_55cc);
            func_02066a68(&p->mUnk_5888);
        }
    }
}

void func_0204a894(UnkStruct_02049e1c *a, s32 b) {
    if (b != 0) {
        if (a->mUnk_1af2 == 0) {
            a->mUnk_1af2 = 1;
        }
    } else {
        a->mUnk_1af2 = 0;
    }
}

void func_0204a874(UnkStruct_02049e1c *a) {
    if (a->mUnk_1af2 != 0) {
        if (a->mUnk_1af2 < 20) {
            a->mUnk_1af2++;
        }
    }
}

s32 func_0204a85c(UnkStruct_02049e1c *a) {
    return a->mUnk_1af2 == 20;
}

s32 func_0204a7fc(UnkStruct_02049e1c *a) {
    if (a->mUnk_1aec == 2 || a->mUnk_1aec == 8 || a->mUnk_1aec == 9 || a->mUnk_1aec == 10 || a->mUnk_1aec == 11 ||
        a->mUnk_1aec == 12 || a->mUnk_1aec == 13 || a->mUnk_1aec == 14 || a->mUnk_1aec == 29) {
        return 1;
    }
    return 0;
}

void UnkStruct_02049e1c::vfunc_7(UnkStruct_02053f40 *a) {
    s32 x = mUnk_1a10.x >> 9;
    s32 z = mUnk_1a10.z >> 9;
    func_0204cdc8(this);
    func_0205094c(x, z);
    func_0205088c(x, z);
    func_01ffb8b4(mUnk_19dc);
    if (mUnk_19e0 != 0) {
        func_01ffb8b4(mUnk_19e0);
    }
    if (mUnk_1a28 == 0) {
        if (a->func_02053b5c(this) != 0) {
            func_020904dc(data_020f4730);
            func_0202c7cc((Unk020346f0C *) &mUnk_1924);
            func_0202c7cc((Unk020346f0C *) &mUnk_1b4c);
            func_020908d0(data_020f4730);
            a->func_02053b44();
        }
        if (a->func_02053b5c(this) != 0) {
            func_0202c880((Unk020346f0C *) &mUnk_1924);
            func_0202c880((Unk020346f0C *) &mUnk_1b4c);
            func_0206bfcc(&mUnk_19b0, 0x7fff);
            a->func_02053b44();
        }
        if (a->func_02053b5c(this) != 0) {
            func_0202c7f0((Unk020346f0C *) &mUnk_1924);
            func_0202c7f0((Unk020346f0C *) &mUnk_1b4c);
            a->func_02053b44();
        }
        if (mUnk_1aec != 1 && mUnk_1aec != 4 && mUnk_1aec != 5 && mUnk_1aec != 6 && mUnk_1aec != 7 && mUnk_1aec != 23 &&
            mUnk_1aec != 24 && mUnk_1aec != 25 && mUnk_1aec != 26 && mUnk_1aec != 27 && mUnk_1aec != 28) {
            func_0205f2cc(&mUnk_0374);
        }
        if (func_0204a7fc(this) != 0) {
            if (mUnk_1afd != 0) {
                ((Unk02022808F *) mUnk_19e8)->vfunc_04();
            }
        }
        if (func_0204a7fc(this) != 0) {
            func_02048e28(this);
            if (mUnk_1afd != 0) {
                ((Unk02022808F *) mUnk_19e8)->vfunc_00();
            }
        }
        if (a->func_02053b5c(this) != 0) {
            if (mUnk_1b48 != 0) {
                func_02028d70((Unk02028d70 *) mUnk_1b48);
            }
            a->func_02053b44();
        }
        func_02050970();
    }
}

int func_0204a378(UnkStruct_02049e1c *a, s32 b) {
    s32 r8;
    UnkStruct_020346f0 *p;
    s32 r6;
    s32 r5;
    s32 r4;
    s32 v;
    r8 = 1;
    if (a->mUnk_1cb0 != -1) {
        p = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_00;
        r6 = 0;
        r5 = 0;
        r4 = 0xd60000;
        v = p->vfunc_33();
        if (a->mUnk_1cbc[a->mUnk_1cb0].mUnk_12 != 0) {
            v = p->vfunc_4();
            if (data_020f4724->mUnk_0b4.mUnk_10a < 1) {
                if (v == 191) {
                    r4 = 0xd6001e;
                } else if (v == 193) {
                    r4 = 0xd60020;
                }
                r8 = 0;
            } else if (v == 191) {
                r4 = 0xd6001d;
            } else if (v == 193) {
                r4 = 0xd6001f;
            }
        } else if (v == 16) {
            v = func_020342c8(p);
            if (v == 0) {
                r4 = 0xd60015;
                r8 = r6;
            } else {
                r5 = v;
                r4 = 0xd60012;
                r6 = data_020f4724->mUnk_204;
            }
        } else if (v == 9) {
            r4 = 0xd60001;
        } else if (v == 12) {
            r4 = 0xd60002;
        } else if (v == 2) {
            r4 = 0xd60003;
        } else if (v == 10) {
            r4 = 0xd60004;
        } else if (v == 4) {
            r4 = 0xd60005;
        } else if (v == 7) {
            r4 = 0xd60006;
        } else if (v == 13) {
            r4 = 0xd60007;
        } else if (v == 11) {
            r4 = 0xd6001b;
        } else if (v == 14) {
            r4 = 0xd60008;
        } else if (v == 5) {
            r4 = 0xd60021;
        } else if (v == 3) {
            r4 = 0xd60022;
        } else if (v == 6) {
            r4 = 0xd60023;
        } else if (v == 1) {
            r4 = 0xd60024;
        }
        if (b == 0) {
            func_0204eb6c(a);
            func_0204eae8(a, r4, 0, r6, r5);
        }
    }
    return r8;
}
