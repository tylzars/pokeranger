#include "main/code_0202f714.h"
#include "main/code_0202d20c.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_020441fc.h"
#include "main/code_020446f0.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_02044bd4.h"
#include "main/code_02041f44.h"
#include "main/code_02041714.h"
#include "main/code_02041210.h"
#include "main/code_02043d44.h"
#include "main/code_02003260.h"
#include "main/code_0204124c.h"
#include "main/code_02041624.h"
#include "main/code_02041000.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02098a3c.h"
#include "main/code_0203a91c.h"
#include "main/code_02007048.h"
#include "main/code_0203f000.h"
#include "main/code_02042000.h"
#include "main/code_020319dc.h"
#include "main/code_02044000.h"
#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_020a604c.h"

#pragma thumb on

void func_0202f714(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 i;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            func_020426a4(a);
            func_02042e7c(a);
            func_02040720(&w, a);
            a->mUnk_688 = w.x;
            a->mUnk_68c = w.y;
            a->mUnk_690 = w.z;
            func_0203a5d0(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            func_0203a618(a, b, func_02041324(a));
            if (a->vfunc_76()->y < 0x1000) {
                k = a->mUnk_682;
                if (k < 240) {
                    a->mUnk_682 = 240;
                }
                func_0203fd6c(a, (u16) func_0203fcf4(a));
            }
            break;
    }
    if (func_02042d58(a) == 35) {
        if (a->mUnk_4a0 == 0) {
            Vec3 *p = func_02044934();
            a->mUnk_688 = p->x;
            a->mUnk_68c = p->y;
            a->mUnk_690 = p->z;
        } else if (func_02040868(a, &v, &i, &j) != 0) {
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
        }
    }
}

void func_0202f814(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    switch (a->mUnk_61a) {
        case 0:
            func_02042e3c(a, 0);
            a->mUnk_61e = 64;
            func_02042794(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            a->mUnk_61e = a->mUnk_61e - 1;
            a->mUnk_41f = a->mUnk_61e >> 1;
            if (a->mUnk_61e <= 0) {
                func_02040518(a);
                func_0203a5d0(a);
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, func_02041378(a)) != 0) {
                a->mUnk_61e = 0;
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            a->mUnk_61e = a->mUnk_61e + 1;
            a->mUnk_41f = a->mUnk_61e >> 1;
            if (a->mUnk_61e >= 64) {
                a->mUnk_41f = 30;
                k = a->mUnk_682;
                if (k < 300) {
                    a->mUnk_682 = 300;
                }
                func_02042e3c(a, 1);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202f8ec(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 n = 0;
    s32 f = 0;
    u32 i;
    s32 k;
    Vec3 v;
    Vec3 w;
    Vec3 *p;
    switch (a->mUnk_61a) {
        case 0:
            if (a->mUnk_4e8 != 0) {
                func_02041724(a, 11);
            } else {
                func_02041724(a, 1);
            }
            func_02041f44(a, 0);
            func_02042184(a);
            a->mUnk_6c8 = func_02042b4c(a);
            a->vfunc_75(a->vfunc_76()->x, -0x8000, a->vfunc_76()->z);
            func_02040518(a);
            a->mUnk_6c0 = a->mUnk_6bc;
            func_020415bc(a);
            a->mUnk_65d = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                if (func_02041714(a) == 11) {
                    func_02041724(a, 1);
                }
            }
            if (a->mUnk_498 != 0) {
                for (i = 0; i < a->mUnk_498->mUnk_00->mUnk_00; i++) {
                    p = func_02044b28(a->mUnk_498, i);
                    if (p->y > 0) {
                        if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                            a->mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 &= ~1;
                        }
                    } else {
                        if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                            a->mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 |= 1;
                        }
                        if (n == 0 && (a->mUnk_620 & 15) == 0) {
                            n = 1;
                            v.x = p->x;
                            v.y = p->y;
                            v.z = p->z;
                            func_02042134(a, &v);
                        }
                    }
                }
            }
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            func_0203a91c(a, b, func_02041324(a), a->mUnk_6c0);
            if (b->y < 0) {
                if (b->y + a->vfunc_76()->y <= 0) {
                    func_02042184(a);
                    if (a->mUnk_498 != 0) {
                        a->mUnk_65d = 1;
                        a->mUnk_61a = 3;
                    } else {
                        b->y = -a->vfunc_76()->y;
                        if (a->mUnk_4e4 != 0) {
                            func_02041724(a, 10);
                            a->mUnk_61a = 2;
                        } else {
                            a->mUnk_61a = 10;
                        }
                    }
                }
            }
            break;
        case 2:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61a = 10;
            }
            break;
        case 3:
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            for (i = n; i < a->mUnk_498->mUnk_00->mUnk_00; i++) {
                p = func_02044b28(a->mUnk_498, i);
                if (p->y > 0) {
                    f = 1;
                    if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                        a->mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 &= ~1;
                    }
                    if (n == 0 && (a->mUnk_620 & 15) == 0) {
                        n = 1;
                        w.x = p->x;
                        w.y = p->y;
                        w.z = p->z;
                        func_02042134(a, &w);
                    }
                } else {
                    if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                        a->mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 |= 1;
                    }
                }
            }
            if (f == 0) {
                b->y = -a->vfunc_76()->y;
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            a->mUnk_65d = 1;
            k = a->mUnk_682;
            if (k < 240) {
                a->mUnk_682 = 240;
            }
            func_0203fd6c(a, 2);
            break;
    }
}

void func_0202fc38(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_02041f44(a, 0);
            func_02042184(a);
            func_02041724(a, 11);
            a->mUnk_6c8 = func_02042b4c(a);
            a->vfunc_75(a->vfunc_76()->x, -0x8000, a->vfunc_76()->z);
            a->mUnk_61a = 1;
            break;
        case 1:
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            a->mUnk_65d = 0;
            if (b->y + a->vfunc_76()->y < 0) {
                a->mUnk_8a = -a->vfunc_76()->y >> 9;
                a->mUnk_8c |= 2;
            } else {
                a->mUnk_8c &= ~2;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            if (b->y < 0) {
                if (b->y + a->vfunc_76()->y <= 0) {
                    b->y = -a->vfunc_76()->y;
                    func_02042e3c(a, 1);
                    func_02042184(a);
                    func_0203fd6c(a, 3);
                }
            }
            break;
    }
}

void func_0202fd74(UnkStruct_020346f0 *a, Vec3 *b) {
    if ((a->mUnk_620 & 15) == 0) {
        func_02042184(a);
    }
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 10);
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = -0x200;
            if (b->y + a->vfunc_76()->y < -0x8000) {
                a->vfunc_75(a->vfunc_76()->x, 0, a->vfunc_76()->z);
                a->mUnk_65d = 1;
                a->mUnk_8c &= ~2;
                func_0203fd6c(a, 3);
            } else {
                a->mUnk_65d = 0;
                a->mUnk_8a = -a->vfunc_76()->y >> 9;
                a->mUnk_8c |= 2;
                func_02041f44(a, 1);
            }
            break;
    }
}

void func_0202fe5c(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_61c = func_02042d28(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 19);
            }
            break;
    }
}

void func_0202fe98(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    switch (a->mUnk_61a) {
        case 0:
            func_02042184(a);
            func_02041f44(a, 0);
            func_02041724(a, 3);
            a->mUnk_65d = 0;
            func_02042e3c(a, 1);
            func_02042e7c(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02042184(a);
                a->mUnk_65d = 1;
                func_02042e3c(a, 0);
                k = a->mUnk_682;
                if (k < 180) {
                    a->mUnk_682 = 180;
                }
                func_02041724(a, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202ff2c(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            if (a->mUnk_667 != 0) {
                func_02042e7c(a);
            }
            a->mUnk_6c8 = func_02042b4c(a);
            a->mUnk_6cc = a->mUnk_604;
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = a->mUnk_6c8;
            a->mUnk_6c8 += a->mUnk_6cc;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_0203fa00(a);
            }
            break;
    }
}

void func_0202ffc4(UnkStruct_020346f0 *a, Vec3 *b) {
    UnkStruct_020346f0 *p = func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0;
    UnkStruct_020346f0 *q;
    p->vfunc_74(a->vfunc_76());
    b->y += 0x400;
    if (func_020403d0(a) != 0) {
        a->mUnk_2be = 0;
        a->mUnk_418 &= ~0x10;
        func_0203fd6c(a, 115);
        if (func_02007818(&a->mUnk_608) != 0) {
            q = func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0;
            q->vfunc_87(a->vfunc_10());
        }
        func_02007830((Unk02003260G *) &a->mUnk_608, 0);
    }
}

void func_0203007c(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 *p;
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            func_020426a4(a);
            func_02042e7c(a);
            a->mUnk_61c = 180;
            func_0203a5d0(a);
            a->mUnk_2be = 3;
            a->mUnk_61a = 1;
            break;
        case 1:
            p = func_02044934();
            a->mUnk_688 = p->x;
            a->mUnk_68c = p->y;
            a->mUnk_690 = p->z;
            func_0203a618(a, b, func_02041324(a));
            if (func_02041210(a) > func_02043d44(a) || a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02030120(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    Vec3 *p;
    Vec3 *q;
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            func_020426a4(a);
            func_02042e7c(a);
            a->mUnk_61c = 180;
            func_0203a5d0(a);
            a->mUnk_2be = 4;
            a->mUnk_61a = 1;
            break;
        case 1:
            p = func_02044934();
            a->mUnk_688 = p->x;
            a->mUnk_68c = p->y;
            a->mUnk_690 = p->z;
            func_0203a618(a, b, func_02041324(a));
            if (a->mUnk_61c == 0 || (func_0204115c(a) > func_0204124c(a) && func_02041210(a) > func_02043d44(a))) {
                k = a->mUnk_682;
                if (k < 240) {
                    a->mUnk_682 = 240;
                }
                func_0203fd6c(a, 2);
            }
            break;
        case 2:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                switch (func_02041714(a)) {
                    case 10:
                        func_02041724(a, 5);
                        break;
                    case 5:
                        a->mUnk_6bc = func_020414fc(a);
                        func_020415bc(a);
                        if (func_02007818(&a->mUnk_608) != 0) {
                            Vec3 w = func_02041028(a, func_020415d8(a));
                            (func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->vfunc_74(&w);
                            Vec3 u;
                            q = (Vec3 *) &a->mUnk_688;
                            u.x = q->x;
                            u.y = q->y;
                            u.z = q->z;
                            (func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->vfunc_94(&u);
                        }
                        func_02007830((Unk02003260G *) &a->mUnk_608, 0);
                        ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(63);
                        if (a->mUnk_4e8 != 0) {
                            func_02041724(a, 11);
                            break;
                        }
                    default:
                        k = a->mUnk_682;
                        if (k < 240) {
                            a->mUnk_682 = 240;
                        }
                        func_0203fd6c(a, 6);
                        break;
                }
            }
            if (func_02041714(a) == 5) {
                func_02041458(a);
            }
            break;
    }
}

void func_02030308(UnkStruct_020346f0 *a, Vec3 *b) {
    u32 k;
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            func_02042744(a);
            a->mUnk_6c8 = func_02042b4c(a);
            a->mUnk_6cc = a->mUnk_604;
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = a->mUnk_6c8;
            a->mUnk_6c8 += a->mUnk_6cc;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                a->mUnk_61c = 0;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                a->mUnk_61c = 120;
                func_020a60ec(&a->mUnk_4fd[0x1f], a->vfunc_4(), 0);
            }
            if (func_02007818(&a->mUnk_608) != 0) {
                func_02041724(a, 0);
                k = a->mUnk_3f4;
                if ((a->mUnk_620 & 3) == 0) {
                    k++;
                    if (k >= 4) {
                        k = 0;
                    }
                }
                func_02041624(a, k);
            } else {
                func_02007830((Unk02003260G *) &a->mUnk_608, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}
