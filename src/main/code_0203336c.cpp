#include "main/code_0203336c.h"
#include "main/code_020621d8.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02041584.h"
#include "main/code_0204186c.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_0206ec18.h"
#include "main/code_02042000.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020413cc.h"
#include "main/code_020414fc.h"
#include "main/code_02041324.h"
#include "main/code_02042474.h"
#include "main/code_0203a618.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_02040d7c.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_0203ea1c.h"
#include "main/code_02027080.h"
#include "main/code_02027124.h"
#include "main/code_020a5c54.h"
#include "main/code_0206be10.h"
#include "main/code_02003260.h"
#include "main/code_02040000.h"
#include "main/code_02043000.h"
#include "main/code_02062000.h"
#include "main/code_02070000.h"
#include "main/code_02042e7c.h"
#include "main/code_02047210.h"
#include "main/code_0207018c.h"
#include "main/code_020147d4.h"
#include "main/code_02070808.h"

#pragma thumb on
void UnkStruct_020346f0::func_0203431c(Vec3 *b) {
    s32 c = func_02041324() * 2;
    Unk0206a318C t;
    Vec3 u;
    Vec3 v;
    Vec3 x;
    switch (mUnk_61a) {
        case 0:
            if (mUnk_4a0 == 1) {
                mUnk_61a = 10;
            } else {
                mUnk_2b6 = 2;
                func_02040d7c(&v, this);
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                mUnk_653 = 1;
                mUnk_6bc = func_020414fc();
                func_020415bc();
                func_0203a5d0();
                mUnk_61a = 1;
            }
            break;
        case 1:
            func_0203a618(b, c);
            if (vfunc_76()->y > 0) {
                func_0203a99c(b);
            } else {
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(b, c) != 0) {
                mUnk_61a = 10;
            }
            break;
        case 10: {
            s32 r;
            mUnk_2b6 = 1;
            r = func_020415d8();
            if (r == 1) {
                r = 0;
            }
            if (r == 2) {
                r = 3;
            }
            mUnk_6bc = func_02044844(r);
            func_020415bc();
            if (mUnk_4e4 != 0) {
                func_02041724(10);
                mUnk_61a = 11;
            } else {
                func_02041724(5);
                mUnk_61a = 12;
            }
            break;
        }
        case 11:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61a = 12;
            }
            break;
        case 12: {
            Vec3 *w = vfunc_76();
            u.x = w->x;
            u.y = w->y;
            u.z = w->z;
            func_0203ff9c(&t, this, 0x1a2, &u, NULL, NULL, 0xffff);
            mUnk_56c.mUnk_00 = t.mUnk_00;
            mUnk_56c.mUnk_04 = t.mUnk_04;
            mUnk_61e = vfunc_34();
            mUnk_710 = 0;
            mUnk_61c = 10;
            mUnk_61a = 13;
            break;
        }
        case 13:
            if (mUnk_61c == 0) {
                if (mUnk_61e > 0 && data_020f4724->mUnk_204 < data_020f4724->mUnk_0b4.mUnk_104) {
                    func_02070838(data_020f4724);
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(0x3a);
                    mUnk_61e--;
                } else {
                    mUnk_61e = 0;
                }
                if (mUnk_61e <= 0) {
                    func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                    mUnk_61a = 14;
                } else {
                    if (mUnk_710 == 0) {
                        mUnk_710 = 1;
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                    }
                    mUnk_61c = 10;
                }
            }
            break;
        case 14:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_0203e94c();
                func_0206be10((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), (s32) this);
                if (mUnk_4e8 != 0) {
                    func_02041724(11);
                    mUnk_61a = 15;
                } else {
                    func_02041724(0);
                    mUnk_61a = 16;
                }
            }
            break;
        case 15:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                mUnk_61a = 16;
            }
            break;
        case 16:
            if (mUnk_4a0 == 1) {
                func_0203fd6c(2);
            } else {
                mUnk_61a = 20;
            }
            break;
        case 20: {
            mUnk_2b6 = 2;
            func_02040480(&x, this, 1);
            mUnk_688 = x.x;
            mUnk_68c = x.y;
            mUnk_690 = x.z;
            mUnk_6bc = func_020414fc();
            func_020415bc();
            func_0203a5d0();
            mUnk_61a = 21;
            break;
        }
        case 21:
            func_0203a618(b, c);
            if (func_02040444(this) != 0) {
                mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(b, c, mUnk_6bc);
            if (func_020403d0(this) != 0) {
                data_020f18c8->vfunc_79(0);
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
                }
                func_0203fd6c(2);
            }
            break;
    }
}

s32 UnkStruct_020346f0::func_020342c8() {
    s16 t = vfunc_34();
    s32 n = data_020f4724->mUnk_204;
    if (n <= 1) {
        return 0;
    }
    switch (t) {
        case 1:
            n = n / 3;
            break;
        case 2:
            n = n / 4;
            break;
        default:
            n = n / 2;
            break;
    }
    if (n <= 0) {
        n = 1;
    }
    return n;
}

void func_020342c4() {}

void UnkStruct_020346f0::func_02033ff8(Vec3 *b) {
    s32 c = func_02041324() * 2;
    switch (mUnk_61a) {
        case 0: {
            Vec3 v;
            mUnk_2b6 = 2;
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_62(this);
            }
            func_02040d7c(&v, this);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            mUnk_653 = 1;
            mUnk_6bc = func_020414fc();
            func_020415bc();
            func_0203a5d0();
            mUnk_61a = 1;
            break;
        }
        case 1:
            func_0203a618(b, c);
            if (vfunc_76()->y > 0) {
                func_0203a99c(b);
            } else {
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(b, c) != 0) {
                mUnk_61a = 10;
            }
            break;
        case 10:
            mUnk_2b6 = 1;
            func_02041724(3);
            mUnk_710 = func_020342c8();
            mUnk_714 = 0;
            mUnk_61c = 0;
            mUnk_61a = 11;
            break;
        case 11:
            if (mUnk_61c == 0) {
                mUnk_61c = 10;
                func_0207085c(data_020f4724);
                func_020a5d28(data_020f4fb8, 0x2051);
                mUnk_714 = mUnk_714 + 0x168;
                mUnk_710 = mUnk_710 - 1;
                if (mUnk_710 <= 0) {
                    s32 x = vfunc_35();
                    s32 y = mUnk_714;
                    s32 z = vfunc_33();
                    if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                        func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, z, y, x);
                    }
                    mUnk_61a = 12;
                }
            }
            break;
        case 12:
            if (mUnk_61c == 0) {
                func_020a5d28(data_020f4fb8, 0x204c);
                mUnk_61a = 13;
            }
            break;
        case 13:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                mUnk_61a = 20;
            }
            break;
        case 20: {
            Vec3 v;
            mUnk_2b6 = 2;
            func_02040480(&v, this, 1);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            mUnk_653 = 1;
            mUnk_6bc = func_020414fc();
            func_020415bc();
            func_0203a5d0();
            mUnk_61a = 21;
            break;
        }
        case 21:
            func_0203a618(b, c);
            if (func_02040444(this) != 0) {
                mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(b, c, mUnk_6bc);
            if (func_020403d0(this) != 0) {
                if (data_020f44bc->mUnk_6f2c != 0) {
                    data_020f44bc->mUnk_6f2c->vfunc_63();
                }
                func_0203fd6c(2);
            }
            break;
    }
}

void func_02033ff4() {}

void func_02033ff0() {}

void UnkStruct_020346f0::func_02033c78(Vec3 *b) {
    s32 c = func_02041324() * 2;
    switch (mUnk_61a) {
        case 0: {
            Vec3 v;
            mUnk_2b6 = 2;
            func_02040d7c(&v, this);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            mUnk_6bc = func_020414fc();
            func_020415bc();
            if (mUnk_4a4 == 10) {
                vfunc_74((Vec3 *) &mUnk_688);
                func_02041724(11);
                mUnk_61a = 3;
            } else {
                mUnk_653 = 1;
                func_0203a5d0();
                mUnk_61a = 1;
            }
            break;
        }
        case 1:
            func_0203a618(b, c);
            if (vfunc_76()->y > 0) {
                func_0203a99c(b);
            } else {
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(b, c) != 0) {
                mUnk_61a = 10;
            }
            break;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                mUnk_61a = 10;
            }
            break;
        case 10:
            mUnk_2b6 = 1;
            func_02041724(3);
            func_02042e7c();
            mUnk_61a = 11;
            break;
        case 11:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                mUnk_2f8->vfunc_64();
                mUnk_61a = 20;
            }
            break;
        case 20: {
            UnkStruct_020346f0 *p;
            for (p = mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != this && (p->mUnk_418 & 0x10) && p->mUnk_4a0 == 2 && (p->mUnk_2bf & 1) && p->mUnk_639 == 0) {
                    p->func_0203ea1c(0x400, 0);
                }
            }
            if (mUnk_4a4 == 10) {
                func_02041724(5);
                mUnk_61a = 23;
            } else {
                Vec3 v;
                mUnk_2b6 = 2;
                func_02040480(&v, this, 1);
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                mUnk_653 = 1;
                mUnk_6bc = func_020414fc();
                func_020415bc();
                func_0203a5d0();
                mUnk_61a = 21;
            }
            break;
        }
        case 21:
            func_0203a618(b, c);
            if (func_02040444(this) != 0) {
                mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(b, c, mUnk_6bc);
            if (func_020403d0(this) != 0) {
                mUnk_61a = 30;
            }
            break;
        case 23:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                mUnk_61a = 30;
            }
            break;
        case 30: {
            UnkStruct_020346f0 *p;
            for (p = mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != this && (p->mUnk_418 & 0x10) && (p->mUnk_418 & 0x10) && p->mUnk_4a0 == 2) {
                    p->func_02043418();
                }
            }
            func_020a5d28(data_020f4fb8, 0x2018);
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_63();
            }
            data_020f18c8->vfunc_79(0);
            if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
            }
            func_0203fd6c(2);
            break;
        }
    }
}

void UnkStruct_020346f0::func_02033c50(Vec3 *b) {
    if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
        func_02041724(0);
        func_0203fd6c(2);
    }
}

void UnkStruct_020346f0::func_02033ae8(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            mUnk_61e = mUnk_710;
            if (func_02040ddc() != 0) {
                mUnk_61a = 2;
            } else {
                mUnk_6c8 = 0x1000;
                b->y = b->y + mUnk_6c8;
                mUnk_61a = 1;
            }
            break;
        case 1:
            mUnk_6c8 = mUnk_6c8 - 0x199;
            b->y = mUnk_6c8;
            if (b->y + vfunc_76()->y <= 0) {
                b->y = -vfunc_76()->y;
                if (mUnk_61e == 0) {
                    mUnk_677 = 60;
                    func_02041724(0);
                    func_0203fd6c(2);
                } else {
                    mUnk_61c = 30;
                    func_0203a5d0();
                    func_02040518(this);
                    mUnk_61a = 2;
                }
            } else if ((mUnk_620 & 7) == 0) {
                func_02042474();
            }
            break;
        case 2:
            if (func_0203a618(b, func_020413cc(this, 0x300)) != 0) {
                mUnk_61c = 0;
            }
            if (mUnk_61c == 0) {
                mUnk_61a = 1;
            }
            mUnk_6bc = func_020414fc();
            func_020415bc();
            break;
    }
    mUnk_62b = (mUnk_620 & 3) == 0 ? 1 : 0;
    if (mUnk_61e != 0) {
        mUnk_61e--;
    }
}

void UnkStruct_020346f0::func_02033938(Vec3 *b) {
    s32 c = func_020413cc(this, 0x100);
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            mUnk_6bc = func_0204487c(mUnk_6bc + 0x3244);
            func_020415bc();
            if (func_02040ddc() != 0) {
                mUnk_61a = 10;
            } else {
                mUnk_6c8 = 0xbb8;
                b->y = b->y + mUnk_6c8;
                mUnk_61a = 1;
            }
            break;
        case 1:
            mUnk_6c8 = mUnk_6c8 - 0x190;
            func_0203a91c(b, c, mUnk_6bc);
            b->y = mUnk_6c8;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                mUnk_61a = 100;
            } else if ((mUnk_620 & 7) == 0) {
                func_02042474();
            }
            break;
        case 10:
            func_0203a91c(b, c, mUnk_6bc);
            if (mUnk_61c == 0) {
                b->y = -vfunc_76()->y;
                mUnk_61a = 100;
            } else if ((mUnk_620 & 7) == 0) {
                func_02042474();
            }
            break;
        case 100:
            if (*(const u32 *) &mUnk_4a8 & 0x800) {
                mUnk_4a8 &= ~0x800;
                mUnk_67e = 0;
            }
            mUnk_677 = 40;
            func_02041724(0);
            func_0203fd6c(2);
            break;
    }
    mUnk_62b = (mUnk_620 & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_020337d0(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            func_02041584();
            mUnk_6c8 = 0x555;
            b->y = b->y + mUnk_6c8;
            mUnk_61a = 1;
            break;
        case 1:
            mUnk_6c8 = mUnk_6c8 - 0x199;
            b->y = mUnk_6c8;
            b->x = mUnk_6b0.x;
            b->z = mUnk_6b0.z;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_02041584();
                mUnk_2b6 = 2;
                mUnk_61e = mUnk_710;
                mUnk_61c = 0;
                func_0204186c(1);
                mUnk_61a = 10;
            }
            break;
        case 10:
            if (mUnk_61c == 0) {
                s32 r = func_020415d8();
                mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(c);
                mUnk_6bc = func_02044844(c);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_0204186c(0);
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
    mUnk_62b = (mUnk_620 & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_02033690(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            b->y = -vfunc_76()->y;
            mUnk_2b6 = 2;
            mUnk_61e = mUnk_710;
            mUnk_61c = 0;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                s32 r = func_020415d8();
                mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(c);
                mUnk_6bc = func_02044844(c);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_02041ab0(0);
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
    if ((mUnk_61e & 0x3f) == 0) {
        Vec3 v;
        Vec3 *w = vfunc_80();
        v.x = w->x;
        v.y = w->y;
        v.z = w->z;
        Unk0206a318C t;
        func_0206f048(&t, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xa5, 0, &v, 0, 0, 0xffff, 0, 0, 6));
    }
}

void UnkStruct_020346f0::func_020335b4(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            b->y = -vfunc_76()->y;
            mUnk_2b6 = 2;
            mUnk_61e = mUnk_710;
            mUnk_61c = 0;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                s32 r = func_020415d8();
                mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(c);
                mUnk_6bc = func_02044844(c);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_02041a28(0);
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020334f8(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            mUnk_2b6 = 2;
            mUnk_61e = mUnk_710;
            mUnk_61c = 0;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                s32 c;
                s32 r = func_020415d8();
                mUnk_61c = 30;
                c = r == 0 ? 3 : 0;
                func_02041624(c);
                mUnk_6bc = func_02044844(c);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_020418e0(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0203336c(Vec3 *b) {
    Vec3 v;
    Vec3 *w = vfunc_80();
    v.x = w->x;
    v.y = w->y;
    v.z = w->z;
    switch (mUnk_61a) {
        case 0: {
            func_02041724(0);
            func_0203fe78();
            mUnk_2b7 |= 1;
            mUnk_61c = mUnk_710;
            func_0203e94c();
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x172, &v, NULL, NULL, 0xffff);
            mUnk_56c.mUnk_00 = t.mUnk_00;
            mUnk_56c.mUnk_04 = t.mUnk_04;
            mUnk_714 = func_02044844(mUnk_3f4);
            mUnk_61a = 1;
            break;
        }
        case 1: {
            if (mUnk_61c == 0) {
                func_0203e94c();
                mUnk_2b7 &= ~1;
                func_0203fd6c(2);
            } else {
                s32 o = mUnk_714;
                s32 p;
                if (o >= 0) {
                    p = data_020df688[(((o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    p = -data_020df688[(((-o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                v.x += -(p * 0x3000) >> 12;
                s32 q = o < 0 ? -o : o;
                v.z += -(data_020df688[(((q << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
                func_0206ec18(&mUnk_56c, &v);
                mUnk_714 = func_0204487c(o + 0x359);
                mUnk_6bc = mUnk_714;
                func_020415bc();
            }
            break;
        }
    }
}
#pragma thumb off
