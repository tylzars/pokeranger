#include "main/code_0200f410.h"
#include "main/code_02016f20.h"
#include "main/code_020585a8.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_02002e6c.h"
#include "main/code_0206549c.h"
#include "main/code_02002970.h"
#include "main/code_02002760.h"
#include "main/code_02014158.h"
#include "main/code_02059db8.h"
#include "main/code_02007bc4.h"
#include "main/code_02007048.h"
#include "main/code_020058f0.h"
#include "main/code_02002770.h"
#include "main/code_020079b0.h"
#include "main/code_020071f8.h"
#include "main/code_02007010.h"
#include "main/code_02045a44.h"
#include "main/code_02046d9c.h"
#include "main/code_02090a0c.h"
#include "main/code_020dab14.h"
#include "main/code_020b126c.h"
#include "main/code_02005000.h"
#include "main/code_0200f000.h"
#include "main/code_02015cb4.h"
#include "main/code_02005400.h"
#include "main/code_020050cc.h"
#include "main/code_02004f14.h"
#include "main/code_02006e80.h"
#include "main/code_0200db4c.h"
#include "main/code_0203f27c.h"
#include "main/code_02044bd4.h"
#include "main/code_02047210.h"
#include "main/code_0201a654.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"
#include "main/code_020020d4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200568c.h"
#include "main/code_02006dbc.h"
#include "main/code_02064440.h"
#include "main/code_020147d4.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"
#include "main/code_02058918.h"
#include "main/code_02096248.h"

static char data_020e4c7c[] = "hoverObjDesc";

static char data_020e4c8c[] = "catchObjDesc";

static char data_020e4c4c[] = "rideObjDesc";

static char data_020e4c9c[] = "standObjDesc";

static char data_020e4c64[] = "poseObjDesc";

static char data_020e4c40[] = "fallObjDesc";

static const Unk020dc87c data_020dc87c[31] = {
    {0, 0, 0, 0, 0, {0, 0, 0, 0, 0, 0}, 1, 0},   {1, 2, 0, 14, 1, {1, 0, 0, 2, 1, 0}, 1, 4},
    {2, 0, 0, 0, 1, {1, 0, 0, 2, 1, 0}, 1, 4},   {3, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {4, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},  {5, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},
    {6, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},  {7, 0, 0, 14, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {8, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},  {9, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},
    {10, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4}, {11, 0, 0, 14, 1, {1, 0, 0, 3, 3, 0}, 1, 4},
    {12, 0, 0, 12, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {13, 0, 0, 1, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {14, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {15, 0, 0, 15, 1, {5, 0, 0, 5, 5, 0}, 3, 4},
    {16, 0, 0, 16, 1, {4, 0, 0, 4, 4, 0}, 3, 4}, {17, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {18, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {19, 0, 0, 0, 0, {6, 0, 0, 6, 6, 0}, 1, 4},
    {20, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {21, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {22, 0, 0, 14, 6, {6, 0, 0, 6, 6, 0}, 1, 4}, {23, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {24, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},  {25, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
    {26, 0, 0, 0, 3, {4, 0, 0, 4, 4, 0}, 1, 4},  {27, 0, 0, 0, 1, {1, 0, 0, 1, 5, 0}, 1, 4},
    {28, 0, 0, 0, 3, {1, 0, 0, 1, 5, 0}, 1, 4},  {29, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},
    {30, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
};

static const Unk020054e0B data_020dc784[31] = {
    {0, data_020e4c9c},         {1, data_020e4c9c},          {2, "stand2ObjDesc"},       {3, "walkObjDesc"},
    {4, "runObjDesc"},          {5, "damageObjDesc"},        {6, data_020e4c40},         {7, "flyObjDesc"},
    {8, "ladderObjDesc"},       {9, "ladder_upObjDesc"},     {10, "ladder_downObjDesc"}, {11, "landingObjDesc"},
    {12, data_020e4c4c},        {13, data_020e4c4c},         {14, data_020e4c4c},        {15, data_020e4c4c},
    {16, data_020e4c4c},        {17, "sleepObjDesc"},        {18, data_020e4c64},        {19, "pose_koObjDesc"},
    {20, "pose2ObjDesc"},       {21, "encountObjDesc"},      {22, data_020e4c8c},        {23, data_020e4c7c},
    {24, "dodostandObjDesc"},   {25, "dodowalkObjDesc"},     {26, "dododamageObjDesc"},  {27, "dodoriostandObjDesc"},
    {28, "dodoriowalkObjDesc"}, {29, "laplacestandObjDesc"}, {30, "laplacewalkObjDesc"},
};

static const Unk020dc730 data_020dc730[3] = {
    {1, 0},
    {2, 2},
    {0, 0},
};

const Unk020dcd54 data_020dcd54[64] = {
    {0, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {1, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {2, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1}},  {3, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {4, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {5, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {6, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {7, {1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0}},
    {8, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {9, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {10, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {11, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {12, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {13, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {14, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {15, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {16, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {17, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {18, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {19, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {20, {1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}}, {21, {0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}},
    {22, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {23, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {24, {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {25, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {26, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1}}, {27, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {28, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {29, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {30, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {31, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {32, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {33, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {34, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}}, {35, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
    {36, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {37, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {38, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}}, {39, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {40, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}}, {41, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {42, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {43, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {44, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {45, {0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {46, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {47, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {48, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {49, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {50, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {51, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1}},
    {52, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {53, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {54, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {55, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {56, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {57, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {58, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {59, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {60, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {61, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {62, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {63, {0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}},
};

static const Unk0200f410 data_020dc748[5] = {
    {0, 0, 0, 0},  {1, "pokemon/dodo.dat", 4, 9}, {2, "pokemon/dodorio.dat", 4, 10}, {3, "pokemon/laplace.dat", 4, 10},
    {4, "", 0, 0},
};

struct Unk0200fe80A {
    Vec3 m;
};

static inline void func_02012c6c_inline(Unk02003260A *a) {
    if (a->mUnk_480 != 0) {
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_480->mUnk_00 == a) {
            a->mUnk_480->mUnk_00 = a->mUnk_484;
        }
        a->mUnk_480 = 0;
    }
}

#pragma thumb off

void func_020140ac(Unk02003260A *a, s32 b) {
    a->mUnk_3cc = b;
    if (a->mUnk_418 & 0x800) {
        a->mUnk_6a8 = b;
        a->mUnk_694 = 0;
    }
}

void UnkStruct_02007bc4::func_02014094(s32 b) {
    if (mUnk_418 & 0x800) {
        mUnk_6b8.mUnk_1c = b;
        mUnk_6b8.mUnk_08 = 0;
    }
}

s32 func_02014038(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    enum Unk02014038A { Unk02014038A_0 };
    Unk02014038A g = (Unk02014038A) a->mUnk_5f0;
    return data_020dcd54[g].mUnk_04[0];
}

s32 func_02013fdc(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    enum Unk02013fdcA { Unk02013fdcA_0 };
    Unk02013fdcA g = (Unk02013fdcA) a->mUnk_5f0;
    return data_020dcd54[g].mUnk_04[1];
}

s32 func_02013f80(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if ((p != 0 ? p->mUnk_10 != 0 : 0) != 0) {
            return 0;
        }
    }
    enum Unk02013f80A { Unk02013f80A_0 };
    Unk02013f80A g = (Unk02013f80A) a->mUnk_5f0;
    return data_020dcd54[g].mUnk_04[15];
}

s32 func_02013f6c(UnkStruct_02007bc4 *a) {
    return (a->mUnk_604 & 0x80) != 0;
}

s32 UnkStruct_02007bc4::func_02013f54(s32 b) {
    return data_020dc87c[b].mUnk_04;
}

s32 UnkStruct_02007bc4::func_02013ef0() {
    s32 b;
    if (mUnk_464 != 0) {
        return 0;
    }
    if (mUnk_684 != 0) {
        return 0;
    }
    b = func_02013f54(mUnk_67c);
    if (b == 0) {
        return 0;
    }
    if (b == mUnk_67c) {
        return 0;
    }
    return ((s32 *) &mUnk_574)[b] != 0;
}

void UnkStruct_02007bc4::func_02013edc() {
    mUnk_3e8 = mUnk_550->mUnk_0f[0] << 9;
}

void UnkStruct_02007bc4::func_02013eb4() {
    s32 b = mUnk_550->mUnk_0f[1] << 9;
    mUnk_300 = b;
    mUnk_304 = func_02058668((s32) &mUnk_2fc, b);
}

void UnkStruct_02007bc4::func_02013948() {
    s32 b = mUnk_750;
    s32 c;
    mUnk_308 = 6;
    if (b == 1) {
        mUnk_630 = (mUnk_62c->mUnk_14 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_16 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_18 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_1a << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_1c << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_1e << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_20 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_22 << 9) / 0x3c;
        mUnk_30c = 4;
        c = mUnk_62c->mUnk_24 << 9;
        mUnk_300 = c;
        mUnk_304 = func_02058668((s32) &mUnk_2fc, c);
        mUnk_3e8 = mUnk_62c->mUnk_26 << 9;
    } else if (b == 2) {
        mUnk_630 = (mUnk_62c->mUnk_28 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_2a << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_2c << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_2e << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_30 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_32 << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_34 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_36 << 9) / 0x3c;
        mUnk_30c = 4;
        c = mUnk_62c->mUnk_38 << 9;
        mUnk_300 = c;
        mUnk_304 = func_02058668((s32) &mUnk_2fc, c);
        mUnk_3e8 = mUnk_62c->mUnk_3a << 9;
    } else if (b == 3) {
        mUnk_630 = (mUnk_62c->mUnk_3c * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_3e << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_40 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_42 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_44 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_46 << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_48 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_4a << 9) / 0x3c;
        mUnk_30c = -21;
        c = mUnk_62c->mUnk_4c << 9;
        mUnk_300 = c;
        mUnk_304 = func_02058668((s32) &mUnk_2fc, c);
        mUnk_3e8 = mUnk_62c->mUnk_4e << 9;
    } else if (b == 4) {
        mUnk_630 = 0xd6;
        mUnk_634 = (mUnk_62c->mUnk_52 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_54 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_56 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_58 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_5a << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_5c << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_5e << 9) / 0x3c;
        mUnk_30c = 4;
        c = mUnk_62c->mUnk_60 << 9;
        mUnk_300 = c;
        mUnk_304 = func_02058668((s32) &mUnk_2fc, c);
        mUnk_3e8 = mUnk_62c->mUnk_62 << 9;
    } else {
        mUnk_630 = (mUnk_62c->mUnk_00 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_02 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_04 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_06 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_08 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_0a << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_0c << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_0e << 9) / 0x3c;
        mUnk_30c = 4;
        func_02013eb4();
        func_02013edc();
    }
    mUnk_3dc = mUnk_630;
    if (mUnk_48c == 2 && vfunc_18c() != 0xff && mUnk_554 != 0) {
        mUnk_640 = (mUnk_554->mUnk_10 << 9) / 0x3c;
        mUnk_64c = mUnk_640 << 1;
    }
}

MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline Control::~Control() {
    mUnk_04 = 0;
}

inline PlayerPad::~PlayerPad() {}

static void func_020138ec_inline(PlayerPad *a) {
    a->~PlayerPad();
}

void func_020138e8(void) {}

#pragma thumb on

static inline Billboard *func_02012ef4_inline(Unk02003260A *p) {
    Billboard *q = (Billboard *) p;
    if (p != 0) {
        q = (Billboard *) ((u8 *) p + 8);
    }
    return q;
}

inline Unk02012ef4C::Unk02012ef4C() {
    Unk02012ef4C *p = this;
    p->mUnk_00 = (u32) data_020e48a8;
    p->mUnk_04 = 1;
    p->mUnk_00 = (u32) data_020e5070;
    p->mUnk_08 = 0;
    p->mUnk_0c = 0;
    p->mUnk_10 = 0;
    p->mUnk_14 = 0;
    p->mUnk_18 = 0;
    p->mUnk_19 = 0;
    p->mUnk_1b = 0;
    p->mUnk_1c = 0;
    p->mUnk_20 = 0;
    p->mUnk_24 = 0;
    p->mUnk_26 = 0;
    p->mUnk_28 = 1;
    p->mUnk_29 = 0;
    p->mUnk_2a = 0;
    p->mUnk_2b = 0;
    p->mUnk_40 = 0;
}

inline Unk02012ef4C::~Unk02012ef4C() {
    mUnk_00 = (u32) data_020e5070;
    mUnk_00 = (u32) data_020e48a8;
    mUnk_04 = 0;
}

inline Unk02012ef4E::Unk02012ef4E() {
    func_02090c04((Unk02090a0c *) this, 0);
}

Player::Player(Unk02003260D *b, Unk02003260C *c)
    : Character((Unk02040018E *) c), mUnk_480(0), mUnk_484(0), mUnk_488(0) {
    Unk02003260A *a = (Unk02003260A *) this;
    Vec3 v;
    s32 e;
    s32 f;
    s32 i;
    s32 h;
    u32 d;
    u32 k;
    a->mUnk_54c = 0;
    a->mUnk_600 = 1;
    a->mUnk_601 = 0;
    a->mUnk_604 = 0;
    a->mUnk_608 = 0;
    a->mUnk_60c = 0;
    a->mUnk_60d = 0;
    a->mUnk_60e = 0;
    a->mUnk_610 = 0;
    a->mUnk_612 = 0;
    a->mUnk_613 = 0;
    a->mUnk_614 = 0;
    a->mUnk_615 = 0;
    a->mUnk_616 = 0;
    a->mUnk_617 = 0;
    a->mUnk_618 = 0;
    a->mUnk_61a = 0;
    a->mUnk_650.x = a->mUnk_650.y = a->mUnk_650.z = 0;
    a->mUnk_67c = 0;
    a->mUnk_680 = 0;
    a->mUnk_684 = 0;
    a->mUnk_688 = 0;
    func_020079b0((Unk020079b0 *) &a->mUnk_68c);
    func_020079b0(&a->mUnk_6b8);
    a->mUnk_6e0 = 0;
    a->mUnk_702 = 0;
    a->mUnk_703 = 0;
    a->mUnk_738 = a->mUnk_73c = a->mUnk_740 = 0;
    a->mUnk_744 = a->mUnk_748 = a->mUnk_74c = 0;
    a->mUnk_750 = 0;
    a->mUnk_754.mUnk_00 = 0;
    a->mUnk_760 = 0;
    a->mUnk_7e8 = 0;
    a->mUnk_7ec = 0;
    a->mUnk_7fc = 0;
    if (c != 0) {
        Unk02003260G *g = &c->mUnk_1920;
        if (a->mUnk_480 != 0) {
            if (a->mUnk_488 != 0) {
                a->mUnk_488->mUnk_484 = a->mUnk_484;
            }
            if (a->mUnk_484 != 0) {
                a->mUnk_484->mUnk_488 = a->mUnk_488;
            }
            if (a->mUnk_480->mUnk_00 == a) {
                a->mUnk_480->mUnk_00 = a->mUnk_484;
            }
            a->mUnk_480 = 0;
        }
        a->mUnk_484 = g->mUnk_00;
        a->mUnk_488 = 0;
        if (g->mUnk_00 != 0) {
            g->mUnk_00->mUnk_488 = a;
        }
        g->mUnk_00 = a;
        a->mUnk_480 = g;
    }
    if (b != 0) {
        a->mUnk_62c = (Unk02003260L *) data_020f1898->mUnk_0c;
        a->mUnk_48c = b->mUnk_04;
        a->mUnk_5f4 = b->mUnk_0c.mUnk_00;
        a->mUnk_5f6 = b->mUnk_0c.mUnk_02;
        a->mUnk_5f8 = b->mUnk_0c.mUnk_04;
        a->mUnk_5fa = b->mUnk_0c.mUnk_06;
        a->mUnk_5fc = b->mUnk_0c.mUnk_08;
        a->mUnk_5fe = b->mUnk_0c.mUnk_0a;
        e = 0;
        f = b->mUnk_08;
        if (f == 4) {
            f = e;
        }
        if (a->mUnk_48c == 1) {
            a->mUnk_554 = *(Unk02003260M **) &b->mUnk_28;
            h = 0;
            a->mUnk_558 = (signed char) b->mUnk_00;
            *(u8 *) &a->mUnk_55a = 0;
            Unk02003260N *n;
            if (c == 0) {
                goto else_h;
            }
            n = c->mUnk_1a68;
            if (n != 0 && n->mUnk_16 != 0) {
                h = 1;
            }
            if (h != 0) {
                ((UnkStruct_02007bc4 *) a)->func_020102f4(4, 0);
                if (a->vfunc_24() == 0) {
                    e = 45;
                } else if (a->vfunc_24() == 1) {
                    e = 46;
                } else {
                    e = 45;
                }
            } else {
            else_h:
                if (b->mUnk_08 == 4) {
                    func_02016ea4(&data_020f18ac->mUnk_60dc[a->mUnk_558]);
                }
                for (i = 0; i < 3; i++) {
                    if ((s32) a->mUnk_554 == data_020dc730[i].mUnk_00) {
                        e = data_020dc730[i].mUnk_04;
                        break;
                    }
                }
            }
            a->mUnk_4a0 = b->mUnk_00;
            a->mUnk_418 |= 0x10000;
            a->mUnk_418 |= 0x20000;
        } else if (a->mUnk_48c == 2) {
            if (data_020f18b4 != 0) {
                a->mUnk_55a = b->mUnk_28;
                a->mUnk_55c = b->mUnk_2a;
                a->mUnk_558 = b->mUnk_00;
                Unk02003260M *m = 0;
                if (b->mUnk_28 != -1) {
                    Unk020f18b4B *t = data_020f18b4->mUnk_134;
                    if (t != 0) {
                        m = (Unk02003260M *) (t->mUnk_20 + b->mUnk_28 * 24);
                    }
                }
                a->mUnk_554 = m;
                a->mUnk_55e = 0x78;
                a->mUnk_564 = 0;
                a->mUnk_565 = 0;
                a->mUnk_566 = 0;
                if (a->mUnk_554 != 0) {
                    a->mUnk_8f = a->mUnk_554->mUnk_06;
                }
                a->mUnk_560 = b->mUnk_2c;
                if (b->mUnk_2c >= 0x1000) {
                    s32 k = b->mUnk_2c - 0x1000;
                    s32 n = 0;
                    Unk020f18b4B *t = data_020f18b4->mUnk_134;
                    Unk02059db8B *q = (t != 0) ? t->mUnk_1c : 0;
                    if (q != 0) {
                        if (q->mUnk_0c != 0 && q->mUnk_0e != 0) {
                            n = *(s32 *) ((u8 *) q + k * 0x5c + 0x28);
                        } else {
                            n = *(s32 *) ((u8 *) q + k * 0x50 + 0x1c);
                        }
                    }
                    if (n != 0) {
                        func_02002770(data_020f1884, (Unk02002708 *) a, n);
                    }
                }
                a->mUnk_63c = 0x58e;
                a->mUnk_648 = 0x58e;
                if (a->mUnk_554 != 0) {
                    e = a->mUnk_554->mUnk_04;
                } else {
                    e = a->mUnk_55c;
                }
            } else {
                e = 0;
                a->mUnk_55a = -1;
                a->mUnk_554 = 0;
            }
        }
        a->mUnk_550 = (Unk02003260O *) ((u8 *) data_020f1898->mUnk_08 + e * 20);
        if (a->mUnk_550->mUnk_05 != 0) {
            a->mUnk_8c |= 4;
        } else {
            a->mUnk_8c &= ~4;
        }
        if (a->mUnk_550->mUnk_04 == 0) {
            a->mUnk_404 = 1;
        } else if (a->mUnk_550->mUnk_04 == 1) {
            a->mUnk_404 = 3;
        } else if (a->mUnk_550->mUnk_04 == 2) {
            a->mUnk_404 = 4;
        } else if (a->mUnk_550->mUnk_04 == 3) {
            a->mUnk_404 = 2;
        } else if (a->mUnk_550->mUnk_04 == 4) {
            a->mUnk_404 = 2;
        }
        const void *y = a->mUnk_550->mUnk_00;
        if (c != 0 && c->mUnk_08 != 45 && c->mUnk_08 != 100 && c->mUnk_08 != 127 && c->mUnk_08 != 0x102 &&
            c->mUnk_08 != 0x103 && c->mUnk_08 != 0x109 && c->mUnk_08 != 37 && c->mUnk_08 != 203) {
            if (e == 0) {
                y = "player/hero_noride";
            } else if (e == 2) {
                y = "player/heroine_noride";
            }
        }
        func_02005420((Unk0206450cB *) &a->mUnk_45c, func_02012ef4_inline(a), y, (Unk020054e0B *) data_020dc784, 31,
                      (Unk02005450B **) &a->mUnk_574, 1);
        Billboard *z = func_02012ef4_inline(a);
        func_020079b0((Unk020079b0 *) &a->mUnk_68c);
        a->mUnk_68c = z;
        a->mUnk_690 = &a->mUnk_574;
        func_020b1468(&v, 0x10000, 0x10000, 0x1000);
        a->mUnk_78 = v.x;
        a->mUnk_7c = v.y;
        a->mUnk_80 = v.z;
        func_020071f8((Unk020071f8 *) ((u8 *) a + 8), 0, 0, 3, 21, 30, 0);
        if (f != 0) {
            ((UnkStruct_02007bc4 *) a)->func_020102f4(f, 0);
        }
        a->mUnk_418 |= 0x10;
        ((Unk02012ef4B *) &a->mUnk_344)->vfunc_08(a);
        a->mUnk_358 = 4;
        if (a->mUnk_48c == 1) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 0) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 1) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 0;
            a->mUnk_368 = d;
        } else if (a->mUnk_550->mUnk_08 == 2) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            k = (u32) a->mUnk_550->mUnk_0b >> 1;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 1;
            *(u16 *) &a->mUnk_368 = d;
            *(u16 *) ((u8 *) a + 0x36a) = k;
        }
        a->mUnk_61c = 0;
        a->mUnk_65c = 0;
        ((UnkStruct_02007bc4 *) a)->func_0200dc84();
        a->mUnk_620 = a->mUnk_624 = a->mUnk_628 = 0;
        a->mUnk_670 = a->mUnk_674 = a->mUnk_678 = 0;
        func_020140ac(a, b->mUnk_24);
        Vec3 w = b->mUnk_18;
        a->vfunc_128(&w);
        a->mUnk_390 = w.x;
        a->mUnk_394 = w.y;
        a->mUnk_398 = w.z;
        func_0200702c((Billboard *) &a->mUnk_08, &w);
        a->mUnk_3d0 = 0;
        a->mUnk_3dc = a->mUnk_630;
        Vec3 x;
        func_020b1468(&x, 0, 0, -(a->mUnk_550->mUnk_0e << 9));
        a->mUnk_3a8 = x.x;
        a->mUnk_3ac = x.y;
        a->mUnk_3b0 = x.z;
        ((UnkStruct_02007bc4 *) a)->func_02013edc();
        if (a->mUnk_48c == 1) {
            a->mUnk_2bc[0] = 1;
            a->mUnk_2bf |= 1;
        } else {
            a->mUnk_2bc[0] = 2;
            a->mUnk_2bf &= ~1;
        }
        a->mUnk_370 = a->mUnk_374 = a->mUnk_378 = 0;
        ((UnkStruct_02007bc4 *) a)->func_02013eb4();
        a->mUnk_66c = 0;
        a->mUnk_668 = 0;
        if (a->mUnk_48c == 2) {
            a->mUnk_308 |= 0x40;
        }
        func_02090a4c((Unk02090a0c *) &a->mUnk_4d4, a->mUnk_550->mUnk_07 << 9);
        ((UnkStruct_02007bc4 *) a)->func_02013948();
        ((UnkStruct_02007bc4 *) a)->func_02010114();
        if (a->mUnk_5fc != 0) {
            func_020050cc(a, 1);
        }
        if (a->mUnk_5f6 != 0) {
            ((UnkStruct_02007bc4 *) a)->func_02004fdc(1);
        }
        if (a->mUnk_5f8 != 0) {
            ((UnkStruct_02007bc4 *) a)->func_02004fb0(1);
        }
        if (a->mUnk_5fa != 0) {
            func_02004f14(a, 1);
            ((UnkStruct_02007bc4 *) a)->func_02010b58();
        }
        if ((a->mUnk_5fe & 1) > 0) {
            ((UnkStruct_02007bc4 *) a)->func_0200820c(0);
        }
        if (a->mUnk_48c == 2) {
            a->mUnk_418 |= 0x80000;
        }
        a->mUnk_60d = (func_02058524(&a->mUnk_2fc, a->vfunc_130()) & 0x90) ? 1 : 0;
        a->vfunc_114();
    }
}

#pragma thumb off

Player::~Player() {
    Unk02003260A *a = (Unk02003260A *) this;
    s32 i;
    if (a->mUnk_480 != 0) {
        func_02012c6c_inline(a);
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_4(0);
    }
    if (a->mUnk_760 != 0) {
        func_02064440(a->mUnk_760);
        a->mUnk_760 = 0;
    }
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
    }
}

void func_02012c50(UnkStruct_02007bc4 *a) {
    a->mUnk_4aa = 1;
    a->mUnk_4a9 = a->mUnk_4aa;
    a->mUnk_4a4 = 0;
}

void func_02012c44(UnkStruct_02007bc4 *a) {
    a->mUnk_4ab = 1;
}

s32 UnkStruct_02007bc4::func_02012b9c() {
    s32 b;
    u8 *c;
    if (mUnk_48c == 1) {
        return *((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[mUnk_558] * 0x9f0 + 0x56ec);
    } else if (mUnk_48c == 2) {
        b = vfunc_10();
        if (b < 0) {
            return 2;
        }
        if (data_020f18b4->mUnk_134 != 0) {
            c = data_020f18b4->mUnk_134->mUnk_20 + b * 24;
        } else {
            c = 0;
        }
        if (c != 0) {
            return *(s32 *) (c + 8);
        }
        return 2;
    }
    return 2;
}

void UnkStruct_02007bc4::func_02012b58(s32 b) {
    mUnk_41e = b;
    if (b == 255) {
        mUnk_418 = mUnk_418 & ~0x10000;
        mUnk_418 = mUnk_418 & ~0x20000;
    } else {
        mUnk_418 = mUnk_418 | 0x10000;
        mUnk_418 = mUnk_418 | 0x20000;
    }
}

s32 func_02012ac0(UnkStruct_02007bc4 *a) {
    if (a->mUnk_5f0 == 37) {
        return 0;
    }
    if (a->mUnk_5f0 == 36) {
        return 0;
    }
    if (a->mUnk_418 & 3) {
        return 0;
    }
    if (a->mUnk_464 != 0) {
        if (a->vfunc_b0() == 0) {
            return 0;
        }
    }
    if (a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        return 0;
    }
    return a->vfunc_18c() == 255;
}

void UnkStruct_02007bc4::func_02012a88(Vec3 *b) {
    mUnk_384 = b->x;
    mUnk_388 = b->y;
    mUnk_38c = b->z;
    if (mUnk_5f0 > 33) {
        func_02010114();
    }
}

s32 UnkStruct_02007bc4::func_02012810(s32 b) {
    s32 f;
    s32 c;
    s32 d;
    s32 e;
    f = 0;
    c = data_020dc87c[b].mUnk_00;
    if (mUnk_750 != 0) {
        c = data_020dc87c[b].mUnk_0c;
    }
    if (c == 14) {
        switch (mUnk_750) {
            case 1:
                c = 24;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 1;
                break;
        }
    } else if (c == 15) {
        switch (mUnk_750) {
            case 1:
                c = 25;
                break;
            case 2:
                c = 28;
                break;
            case 3:
                c = 30;
                break;
            default:
                c = 3;
                break;
        }
    } else if (c == 16) {
        switch (mUnk_750) {
            case 1:
                c = 26;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 3;
                break;
        }
    }
    d = ((s32 *) &mUnk_574)[c];
    if (d == 0 && c != data_020dc87c[b].mUnk_10) {
        f = func_02012810(data_020dc87c[b].mUnk_10);
    } else {
        if (d != 0) {
            if (mUnk_6ac != data_020dc87c[c].mUnk_14[mUnk_550->mUnk_04]) {
                mUnk_6ac = data_020dc87c[c].mUnk_14[mUnk_550->mUnk_04];
                mUnk_694 = 0;
            }
            mUnk_404 = data_020dc87c[c].mUnk_14[mUnk_550->mUnk_04];
            if (mUnk_68c != 0 && ((s32 *) mUnk_690)[c] != 0) {
                func_020070c8((Billboard *) mUnk_68c, (Unk02007048B *) ((s32 *) mUnk_690)[c]);
                mUnk_696 = c;
                mUnk_69c = -1;
                mUnk_69a = 0;
                mUnk_6a4 = 0;
                func_02007960((Unk02007960 *) &mUnk_68c);
            }
            f = 1;
        }
        if (mUnk_750 != 0 && mUnk_6b8.mUnk_00 != 0) {
            e = data_020dc87c[b].mUnk_20;
            if (mUnk_6b8.mUnk_20 != data_020dc87c[e].mUnk_24) {
                mUnk_6b8.mUnk_20 = data_020dc87c[e].mUnk_24;
                mUnk_6b8.mUnk_08 = 0;
            }
            if (mUnk_6b8.mUnk_00 != 0 && ((s32 *) mUnk_6b8.mUnk_04)[e] != 0) {
                func_020070c8((Billboard *) mUnk_6b8.mUnk_00, (Unk02007048B *) ((s32 *) mUnk_6b8.mUnk_04)[e]);
                mUnk_6b8.mUnk_0a = e;
                mUnk_6b8.mUnk_10 = -1;
                mUnk_6b8.mUnk_0e = 0;
                mUnk_6b8.mUnk_18 = 0;
                func_02007960((Unk02007960 *) &mUnk_6b8);
            }
        }
    }
    return f;
}

void UnkStruct_02007bc4::func_020127d0(s32 b) {
    if (mUnk_67c != b) {
        if (func_02012810(b) != 0) {
            func_0201276c(b);
        }
        mUnk_67c = b;
    }
}

void UnkStruct_02007bc4::func_0201276c(s32 b) {
    if (func_02013f54(b) == 0) {
        mUnk_688 = 0;
    } else {
        mUnk_688 = mUnk_62c->mUnk_c8 + func_020b2bd4(&data_020f44bc->mUnk_04, mUnk_62c->mUnk_ca - mUnk_62c->mUnk_c8);
    }
    mUnk_684 = 0;
}

void UnkStruct_02007bc4::func_020126c0() {
    s32 b;
    if (mUnk_684 != 0) {
        if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
            func_02012810(mUnk_67c);
            func_0201276c(mUnk_67c);
        }
    } else if (mUnk_688 != 0) {
        if (func_02013ef0() != 0) {
            mUnk_688 = mUnk_688 - 1;
            if (mUnk_688 == 0) {
                b = func_02013f54(mUnk_67c);
                if (func_02012810(b) != 0) {
                    mUnk_684 = b;
                }
            }
        }
    }
}

void UnkStruct_02007bc4::func_02012630(s32 b) {
    if (b == ((mUnk_418 & 0x800) != 0)) {
        return;
    }
    if (b != 0) {
        mUnk_418 = mUnk_418 | 0x800;
    } else {
        mUnk_418 = mUnk_418 & ~0x800;
    }
    if (b != 0) {
        func_020140ac(this, mUnk_6b4);
        if (mUnk_750 != 0 && mUnk_6b8.mUnk_00 != 0) {
            func_02014094(mUnk_6b4);
        }
    } else {
        mUnk_6b4 = vfunc_138();
    }
}

void UnkStruct_02007bc4::func_02012574() {
    Vec3 v = *vfunc_130();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *p = vfunc_130();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.z = v.z - (i << 9);
        if (func_02058510(&mUnk_2fc, &v, 6) != 0) {
            break;
        }
    }
    v.z = v.z - 0x800;
    mUnk_734 = vfunc_130()->z - v.z;
}

s32 UnkStruct_02007bc4::func_0201233c() {
    Vec3 v = *vfunc_130();
    Vec3 w;
    Vec3 q;
    Vec3 r;
    Unk0201233cA s;
    s32 i;
    s32 j;
    func_020b1468(&w, 0, 0, 0x400);
    Vec3 *p = vfunc_130();
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    r.z = q.z;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (func_02058510(&mUnk_2fc, &r, 246) == 0) {
            break;
        }
        func_020b144c(&q, &r);
        r.z = r.z + 0x1000;
    }
    if (i == 72) {
        mUnk_724 = v.x;
        mUnk_728 = v.y;
        mUnk_72c = v.z;
        return 0;
    }
    s = *(Unk0201233cA *) &mUnk_2fc;
    s.mUnk_04 = s.mUnk_04 + 0x400;
    s.mUnk_08 = func_02058668((s32) &s, s.mUnk_04);
    s.mUnk_0c.mUnk_00 = 246;
    for (j = 0; j < 20; j++) {
        if (func_020587c8(&s, &q) != 0) {
            break;
        }
        q.z = q.z + 0x200;
    }
    mUnk_724 = q.x;
    mUnk_728 = q.y;
    mUnk_72c = q.z;
    q.y = v.y + (mUnk_72c - v.z);
    mUnk_384 = q.x;
    mUnk_388 = q.y;
    mUnk_38c = q.z;
    mUnk_70c = (mUnk_62c->mUnk_ac << 9) / 3600;
    return 1;
}

s32 UnkStruct_02007bc4::func_02012310() {
    s32 r = func_0201233c();
    func_02005530(this, 0);
    return r;
}

s32 UnkStruct_02007bc4::func_020120f8(s32 b, s32 c, s32 d) {
    mUnk_704 = d;
    s32 e = (b << 12) / 2;
    s32 f = (c << 12) / 2;
    Vec3 v0;
    func_020b1468(&v0, e, 0, f);
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    Vec3 v1;
    Vec3 v2;
    v1.x = mUnk_718;
    v1.y = mUnk_71c;
    v1.z = mUnk_720;
    v1.x += (b * ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_07) << 12;
    v1.z += (c * ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_07) << 12;
    v2.x = v2.y = v2.z = 0;
    s32 i;
    for (i = 0; i < 24; i++) {
        func_020b144c(&v2, &v1);
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        v2.z += ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_06 << 12;
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        v2.z += ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_06 << 13;
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        func_020b1434(&v1, &v0);
    }
    if (i == 24) {
        return 0;
    }
    mUnk_724 = v2.x;
    mUnk_728 = v2.y;
    mUnk_72c = v2.z;
    mUnk_708 = (((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_00 << 9) / 60;
    mUnk_70c = (((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_02 << 9) / 3600;
    mUnk_714 = func_020c1734(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011fb8() {
    Vec3 v0;
    func_020b1468(&v0, 0, 0, 0x800);
    Vec3 v1 = *vfunc_130();
    Vec3 v2;
    Vec3 v3;
    v2 = v1;
    v2.z += 0x1000;
    v3.x = v3.y = v3.z = 0;
    s32 i;
    for (i = 0; i < 72; i++) {
        func_020b144c(&v3, &v2);
        if (func_020587c8(&mUnk_2fc, &v3) != 0) {
            break;
        }
        func_020b1434(&v2, &v0);
    }
    if (i == 72) {
        return 0;
    }
    mUnk_724 = v3.x;
    mUnk_728 = v3.y;
    mUnk_72c = v3.z;
    v3.y = mUnk_72c - v1.z;
    mUnk_384 = v3.x;
    mUnk_388 = v3.y;
    mUnk_38c = v3.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_7c << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011f04(Vec3 *b) {
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    mUnk_724 = b->x;
    mUnk_728 = b->y;
    mUnk_72c = b->z;
    mUnk_708 = 0;
    mUnk_708 = (mUnk_62c->mUnk_74 << 9) / 60;
    mUnk_70c = (mUnk_62c->mUnk_76 << 9) / 3600;
    mUnk_714 = func_020c1734(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011c64() {
    if (mUnk_60a < (mUnk_714 >> 12)) {
        s32 f;
        s32 m;
        Vec3 v0;
        Vec3 v1;
        Vec3 v2;
        Vec3 v9;
        Vec3 v10;
        Vec3 v11;
        Vec3 v14;
        Vec3 v13;
        Vec3 v12;
        v0.x = mUnk_724;
        v0.y = mUnk_728;
        v0.z = mUnk_72c;
        v9.x = mUnk_718;
        v9.y = mUnk_71c;
        v9.z = mUnk_720;
        func_020b141c(&v0, &v9);
        if (func_020b126c(&v0) > 0) {
            func_020140ac(this, func_020c1b28(-v0.x, -v0.z));
        }
        *(Unk02040480A *) &v1 = *(Unk02040480A *) vfunc_130();
        v1.y = 0;
        v2.x = v2.y = v2.z = 0;
        v10.x = mUnk_724;
        v10.y = mUnk_728;
        v10.z = mUnk_72c;
        func_020b144c(&v2, &v10);
        v11 = v1;
        func_020b141c(&v2, &v11);
        m = func_020c1734(VEC_Mag(&v2), mUnk_714 - (mUnk_60a << 12));
        f = vfunc_138();
        s32 s;
        if (f >= 0) {
            s = data_020df688[(((f << 16) / 0x6488) & 0xffff) >> 4 << 1];
        } else {
            s = -data_020df688[(((-f << 16) / 0x6488) & 0xffff) >> 4 << 1];
        }
        v12.x = -s;
        v12.y = 0;
        if (f < 0) {
            f = -f;
        }
        v12.z = -data_020df688[((((f << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
        *(Unk02040480A *) &v13 = *(Unk02040480A *) &v12;
        v14 = v13;
        func_020b144c(&mUnk_650, &v14);
        func_020b13b4(&mUnk_650, m);
        mUnk_708 = mUnk_708 - mUnk_70c;
        mUnk_710 = mUnk_710 + mUnk_708;
        mUnk_65c = mUnk_710 - vfunc_130()->y;
        return 0;
    }
    mUnk_65c = 0;
    func_0200dc84();
    mUnk_384 = mUnk_724;
    mUnk_388 = mUnk_728;
    mUnk_38c = mUnk_72c;
    return 1;
}

s32 UnkStruct_02007bc4::func_0201194c() {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 *p = vfunc_130();
    Vec3 *b;
    v0.x = p->x;
    v0.y = p->y;
    v0.z = p->z;
    v1.x = v0.x;
    v1.y = v0.y;
    v1.z = v0.z;
    s32 i;
    for (i = 1; i < 8; i++) {
        v1.x -= 0x600;
        if (func_02058510(&mUnk_2fc, &v1, 64) == 0) {
            v1.x += 0x600;
            break;
        }
    }

    v2.x = v0.x;
    v2.y = v0.y;
    v2.z = v0.z;
    for (i = 1; i < 8; i++) {
        v2.x += 0x600;
        if (func_02058510(&mUnk_2fc, &v2, 64) == 0) {
            v2.x -= 0x600;
            break;
        }
    }

    v0.x = v1.x + v2.x >> 1;
    v3.x = v0.x;
    v3.y = v0.y;
    v3.z = v0.z;
    s32 f = 1;
    for (i = 1; i < 3; i++) {
        v3.z += 0x1000;
        if (func_02058510(&mUnk_2fc, &v3, 64) == 0) {
            f = 0;
            break;
        }
    }

    s32 g = v0.z & -0x1000;
    v0.z = g;
    Vec3 v4 = v0;
    if (f != 0) {
        Vec3 v5;
        Vec3 v6;
        Vec3 v7;
        v5.x = v0.x;
        v5.y = v0.y;
        v5.z = g;
        for (i = 0; i < 24; i++) {
            v5.z += 0x1000;
            v6.x = v5.x;
            v6.y = v5.y;
            v6.z = v5.z;
            v6.x += 0x1000;
            v7.x = v5.x;
            v7.y = v5.y;
            v7.z = v5.z;
            v7.x -= 0x1000;
            if (func_02058510(&mUnk_2fc, &v5, 64) == 0 || func_02058510(&mUnk_2fc, &v6, 64) == 0 ||
                func_02058510(&mUnk_2fc, &v7, 64) == 0) {
                v5.z -= 0x1000;
            }
        }

        v5.z -= 0x1000;
        if (v5.z < v4.z) {
            v5.z = v4.z;
        }
        Vec3 *r = func_020b144c(&v0, &v5);
        mUnk_724 = r->x;
        mUnk_728 = r->y;
        mUnk_72c = r->z;
    } else {
        b = (Vec3 *) (&v4);
        mUnk_724 = b->x;
        mUnk_728 = v4.y;
        mUnk_72c = v4.z;
    }
    v0.y = mUnk_72c - v4.z;
    mUnk_384 = v0.x;
    mUnk_388 = v0.y;
    mUnk_38c = v0.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_7c << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011824(Vec3 *b) {
    s32 i;
    s32 c = mUnk_308 | 0x10000010;
    Vec3 v0;
    func_020b1468(&v0, 0, 0, 0x400);
    Vec3 *p = vfunc_130();
    Vec3 v1;
    v1.x = p->x;
    v1.y = p->y;
    v1.z = p->z;
    Vec3 v2;
    v2.x = v1.x;
    v2.y = v1.y;
    v2.z = v1.z;
    v2.z = v1.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (func_02058510(&mUnk_2fc, &v2, c) == 0) {
            break;
        }
        func_020b144c(&v1, &v2);
        v2.z += 0x1000;
    }
    if (i == 72) {
        return 0;
    }
    while (v1.z < v2.z) {
        if (func_02058510(&mUnk_2fc, &v1, c) == 0) {
            break;
        }
        v1.z += 0x80;
    }
    b->x = v1.x;
    b->y = v1.y;
    b->z = v1.z;
    return 1;
}

s32 UnkStruct_02007bc4::func_020117f4() {
    vfunc_134(0x3244);
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_020117bc() {
    vfunc_134(0x3244);
    func_02005530(this, 1);
    mUnk_660 = 0;
    return 1;
}

s32 UnkStruct_02007bc4::func_020111fc() {
    s32 b;
    s32 c;
    if (mUnk_600 != 0 && mUnk_5f0 != 0x26 && mUnk_5f0 != 0x28) {
        c = mUnk_604;
        if (c & 0x100) {
            b = 0x3244 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_64 * 7 && func_020051fc(this) < -0x2aa && func_020120f8(0, 1, 0) != 0) {
                vfunc_134(0x3244);
                func_0200fcb8();
                return 1;
            }
        } else if (c & 0x400) {
            b = -0x1922 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_64 * 7 && func_02005208(this) > 0x2aa && func_020120f8(1, 0, 0) != 0) {
                vfunc_134(-0x1922);
                func_0200fcb8();
                return 1;
            }
        } else if (c & 0x200) {
            b = 0x1922 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_64 * 7 && func_02005208(this) < -0x2aa && func_020120f8(-1, 0, 0) != 0) {
                vfunc_134(0x1922);
                func_0200fcb8();
                return 1;
            }
        } else if (c & 0x800) {
            b = 0x3244 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_70 * 7 && func_020051fc(this) < -0x2aa && func_020120f8(0, 1, 1) != 0) {
                vfunc_134(0x3244);
                func_0200fcb8();
                return 1;
            }
        } else if (c & 0x2000) {
            b = -0x1922 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_70 * 7 && func_02005208(this) > 0x2aa && func_020120f8(1, 0, 1) != 0) {
                vfunc_134(-0x1922);
                func_0200fcb8();
                return 1;
            }
        } else if (c & 0x1000) {
            b = 0x1922 - vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < mUnk_62c->mUnk_70 * 7 && func_02005208(this) < -0x2aa && func_020120f8(-1, 0, 1) != 0) {
                vfunc_134(0x1922);
                func_0200fcb8();
                return 1;
            }
        }
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_020110f0() {
    if (mUnk_600 != 0 && mUnk_5f0 != 40 && (mUnk_604 & 0x20)) {
        s32 b = 0x3244 - vfunc_138();
        if (b > 0x3244) {
            b -= ((b + 0x3244) / 0x6488) * 0x6488;
        } else if (b < -0x3244) {
            s32 c;
            if (b < 0) {
                c = -b;
            } else {
                c = b;
            }
            b += ((c + 0x3244) / 0x6488) * 0x6488;
        }
        if (b < 0) {
            b = -b;
        }
        if (b < 210 && func_020051fc(this) < -682 && func_02011fb8() != 0) {
            vfunc_134(0x3244);
            func_0200fc48();
            return 1;
        }
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_02011080() {
    if (mUnk_48c != 1) {
        return 0;
    }
    if (mUnk_60c != 0) {
        return 0;
    }
    if (mUnk_600 != 0 && mUnk_5f0 != 40 && (mUnk_604 & 0x40) && func_0201194c() != 0) {
        func_0200fb60();
        return 1;
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_02011018() {
    Vec3 v = *vfunc_130();
    v.z -= 0x4000;
    if ((func_02058524(&mUnk_2fc, &v) & 0x90) == 0) {
        if (func_020587c8(&mUnk_2fc, &v) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_02011004(Unk02003260A *a) {
    return (a->mUnk_604 & 0x90) == 0;
}

s32 func_02010fdc(s32 a) {
    if (a & 1) {
        return 24;
    }
    if (a & 2) {
        return 64;
    }
    if (a & 0x200) {
        return 26;
    }
    return 0;
}

void func_02010fd8() {}

void func_02010fb0(Unk02003260A *a, s32 b) {
    if (a->mUnk_64 != 0) {
        a->mUnk_64->vfunc_115(b);
    }
}

s32 func_02010fa8() {
    return 0;
}

s32 func_02010f7c(Unk02003260A *a) {
    if (a->mUnk_64 == 0) {
        return 0;
    }
    return a->mUnk_64->vfunc_66();
}

s32 UnkStruct_02007bc4::func_02010d84() {
    if (mUnk_600 != 0 && mUnk_5f0 != 7 && mUnk_5f0 != 34 && mUnk_5f0 != 35 && mUnk_5f0 != 30 && mUnk_5f0 != 31) {
        if (mUnk_604 & 4) {
            return 0;
        }
        if (func_02011004(this) == 0) {
            if (mUnk_60d != 0) {
                func_020117f4();
                func_0200ff9c();
                return 1;
            }
            Vec3 v;
            Vec3 w;
            Vec3 *p = vfunc_130();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            Vec3 *q = (Vec3 *) &mUnk_390;
            w.x = q->x;
            w.y = q->y;
            w.z = q->z;
            func_020b141c(&v, &w);
            v.y = 0;
            if (mUnk_48c == 1 && (mUnk_604 & 0x80)) {
                if (v.z > 0) {
                    data_020f18c8->vfunc_115(mUnk_558);
                    func_0200fcf8();
                } else {
                    if (data_020f18c8->vfunc_66() != 0) {
                        return 0;
                    }
                    data_020f18c8->vfunc_115(mUnk_558);
                    func_0200fd50();
                }
                return 1;
            }
            if (v.z > 0) {
                func_020117f4();
                func_0200fda4();
            } else {
                func_020117f4();
                func_0200ff9c();
                s32 r = func_020583fc(&mUnk_2fc, vfunc_130());
                mUnk_508.vfunc_2(func_02010fdc(r));
            }
            return 1;
        }
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_02010d18() {
    if (mUnk_2f8 != 0 && mUnk_2f8->mUnk_08 == 61 && mUnk_600 != 0 && (mUnk_5f0 == 1 || ((u32) (mUnk_5f0 - 3) <= 3)) &&
        func_020117bc() != 0) {
        func_0200ee28();
        return 1;
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_02010cdc(Vec3 *b, s32 c, s32 d) {
    Vec3 v;
    v.x = b->x + (c << 9);
    v.y = b->y;
    v.z = b->z + (d << 9);
    return func_020587c8(&mUnk_2fc, &v);
}

s32 func_02010c5c(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c) {
    s32 i = 1;
    s32 j = 1;
    s32 k = 1;
    while (i < 32) {
        s32 c = a->func_02010cdc(b, i, j);
        s32 d = a->func_02010cdc(b, -i, k);
        if (c != 0) {
            return 0x1000;
        }
        if (d != 0) {
            return -0x1000;
        }
        i += 4;
    }
    return 0;
}

void UnkStruct_02007bc4::func_02010bec(Unk02003260E b) {
    u16 c = mUnk_5fe;
    mUnk_5f4 = b.mUnk_00;
    mUnk_5f6 = b.mUnk_02;
    mUnk_5f8 = b.mUnk_04;
    mUnk_5fa = b.mUnk_06;
    mUnk_5fc = b.mUnk_08;
    mUnk_5fe = b.mUnk_0a;
    if ((c & 1) == 0 && (mUnk_5fe & 1) != 0) {
        func_0200820c(0);
    }
}

void UnkStruct_02007bc4::func_02010ba4() {
    u16 b = func_020b2bd4(&data_020f44bc->mUnk_04, 360) + 600;
    if (mUnk_5fa < b) {
        mUnk_5fa = b;
    }
    func_02010b58();
}

void UnkStruct_02007bc4::func_02010b58() {
    mUnk_6e4 = func_020b2bd4(&data_020f44bc->mUnk_04, 360) + 120;
    mUnk_6e6 = func_020b2bd4(&data_020f44bc->mUnk_04, 3);
}

void UnkStruct_02007bc4::func_02010b18() {
    u16 b = func_020b2bd4(&data_020f44bc->mUnk_04, 1200) + 1200;
    if (mUnk_5fc < b) {
        mUnk_5fc = b;
    }
}

void UnkStruct_02007bc4::vfunc_14c(Unk0206549c *b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f = b->mUnk_48;
    if (mUnk_615 != 0) {
        return;
    }
    if (mUnk_617 != 0) {
        return;
    }
    if (mUnk_61a != 0) {
        return;
    }
    e = d = c = 0;
    if (f & 0x100000) {
        c = 1;
    }
    if (f & 0x400000) {
        func_02010ba4();
        func_02004f14(this, 1);
        d = 1;
    }
    if (f & 0x80) {
        func_02010b18();
        func_02005008(this, 1);
        d = 1;
    }
    if (f & 0x80000) {
        e = 1;
    }
    Vec3 v;
    Vec3 w;
    Vec3 *p = vfunc_130();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    w.x = b->mUnk_00;
    w.y = b->mUnk_04;
    w.z = b->mUnk_08;
    func_020b141c(&v, &w);
    if (c != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, (mUnk_62c->mUnk_a8 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_aa << 9) / 60;
        if (mUnk_750 != 0) {
            func_0200f8f8(&v, (mUnk_62c->mUnk_ac << 9) / 3600);
        } else {
            func_0200f9dc(&v, (mUnk_62c->mUnk_ac << 9) / 3600);
        }
        func_02004ed4(1);
        mUnk_610 = mUnk_62c->mUnk_a4;
        s32 g = mUnk_62c->mUnk_ae;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (d != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, (mUnk_62c->mUnk_b4 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_b6 << 9) / 60;
        if (mUnk_750 != 0) {
            func_0200f8f8(&v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        } else {
            func_0200f9dc(&v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        }
        mUnk_610 = mUnk_62c->mUnk_b0;
        s32 g = mUnk_62c->mUnk_ba;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (e != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, 0x199);
        }
        v.y = 0x300;
        func_0200f628(&v);
    }
}

void func_02010828() {}

Vec3 UnkStruct_02007bc4::func_020107c0() {
    Vec3 v;
    Vec3 w;
    func_020b1468(&v, mUnk_550->mUnk_0c << 9, mUnk_550->mUnk_0d << 9, 0);
    w.x = mUnk_670;
    w.y = mUnk_674;
    w.z = mUnk_678;
    func_020b1434(&v, &w);
    return v;
}

void UnkStruct_02007bc4::func_020107b0() {
    mUnk_61a = 60;
}

void UnkStruct_02007bc4::func_02010718(s32 b) {
    func_02012c44(this);
    if (b == 3 || b == 4 || b == 1) {
        s32 c = mUnk_62c->mUnk_96;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    } else if (b == 2) {
        s32 c = mUnk_62c->mUnk_a2;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    }
}

s32 Player::func_v70(s32 b, s32 c) {
    Character::func_v70(b, c);
    return 1;
}

s32 UnkStruct_02007bc4::func_020105f4(s32 b) {
    Unk02059db8E *d;
    s32 e;
    s32 f;
    if (mUnk_48c == 2) {
        if (func_0200405c((Character *) this) == 0) {
            return 0;
        }
    }
    if (((Character *) this)->Character::func_02003e88(b) != 0) {
        return 1;
    }
    if (mUnk_48c != 1 && mUnk_48c == 2) {
        if (mUnk_560 != -1) {
            d = mUnk_2f8->mUnk_19e4;
            if (d != 0) {
                e = func_02058a94(d, mUnk_560);
                f = func_02058af4(d, mUnk_560);
                if (e != 0) {
                    data_020f18c8->vfunc_112(b, e, this, 0);
                    return 1;
                }
                if (f != 0) {
                    data_020f18c8->vfunc_30(b, f, this);
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Player::vfunc_14() {
    UnkStruct_02007bc4 *a = (UnkStruct_02007bc4 *) this;
    if (a->mUnk_2f8 != 0) {
        Unk02040018F q = func_020567c4(&a->mUnk_2f8, a->vfunc_130());
        s32 x = q.mUnk_00;
        s32 y = q.mUnk_04;
        if (a->mUnk_48c == 1) {
            a->mUnk_35c = x;
            a->mUnk_360 = *(s32 *) &q.mUnk_04 - 20;
        } else {
            s32 t = a->mUnk_550->mUnk_09;
            a->mUnk_35c = x;
            a->mUnk_360 = y - t;
        }
        a->mUnk_364 = a->vfunc_130()->z;
    }
}

s32 UnkStruct_02007bc4::func_02010558() {
    return mUnk_558;
}

void UnkStruct_02007bc4::func_02010554() {}

void func_02010534(Unk02003260I *a) {
    a->vfunc_2(47);
}

void func_02010514(Unk02003260I *a) {
    (a + 1)->vfunc_2(46);
}

void func_020104e4(Unk02003260I *a) {
    a->vfunc_2(11);
    (a + 1)->vfunc_4(0);
}

void UnkStruct_02007bc4::func_0201044c() {
    if (mUnk_750 != 0) {
        if (mUnk_760 != 0) {
            func_02064440(mUnk_760);
            mUnk_760 = 0;
        }
        if (mUnk_6e0 != 0) {
            func_02006dbc(data_020f1888, mUnk_6e0);
            mUnk_6e0 = 0;
        }
        func_020079b0(&mUnk_6b8);
        if (mUnk_550->mUnk_05 != 0) {
            mUnk_8c |= 4;
        } else {
            mUnk_8c &= ~4;
        }
    }
    mUnk_750 = 0;
    func_02013948();
}

void UnkStruct_02007bc4::func_020102f4(s32 b, s32 c) {
    Vec3 v;
    if (c != 0) {
        if (mUnk_750 != 0) {
            func_0201044c();
        }
        if (b != 0) {
            mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
            if (mUnk_6e0 != 0) {
                const Unk0200f410 *e = &data_020dc748[b];
                const void *d = e->mUnk_04;
                if (mUnk_760 == 0) {
                    mUnk_760 = new (&mUnk_764) Unk0206450cB;
                }
                func_02005420(mUnk_760, (Billboard *) mUnk_6e0, d, (Unk020054e0B *) data_020dc784, 31,
                              (Unk02005450B **) ((u8 *) this + 0x76c), 1);
                func_020b1468(&v, 0x10000, 0x10000, 0x1000);
                Billboard *q = (Billboard *) mUnk_6e0;
                q->mUnk_70 = v.x;
                q->mUnk_74 = v.y;
                q->mUnk_78 = v.z;
                func_020071f8((Unk020071f8 *) mUnk_6e0, 0, 0, 3, 21, 30, 0);
                Unk02006dbc *p = mUnk_6e0;
                func_020079b0(&mUnk_6b8);
                mUnk_6b8.mUnk_00 = (s32) p;
                mUnk_6b8.mUnk_04 = (u8 *) this + 0x76c;
            }
        }
    }
    mUnk_750 = b;
    mUnk_8c |= 4;
    func_02013948();
}

void UnkStruct_02007bc4::func_020102b4() {
    if (mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, mUnk_6e0);
        mUnk_6e0 = 0;
    }
    func_020079b0(&mUnk_6b8);
}

void UnkStruct_02007bc4::func_02010184() {
    Vec3 v;
    if (mUnk_6e0 != 0) {
        func_020102b4();
    }
    if (mUnk_5c0 != 0) {
        mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
        if (mUnk_6e0 != 0) {
            func_02005450((Unk02005450 *) mUnk_6e0, (Unk02005450B **) &mUnk_574, 31, 1);
            func_020b1468(&v, 0x10000, 0x10000, 0x1000);
            Billboard *q = (Billboard *) mUnk_6e0;
            q->mUnk_70 = v.x;
            q->mUnk_74 = v.y;
            q->mUnk_78 = v.z;
            func_020071f8((Unk020071f8 *) mUnk_6e0, 0, 0, 3, 21, 30, 0);
            Unk02006dbc *p = mUnk_6e0;
            func_020079b0(&mUnk_6b8);
            mUnk_6b8.mUnk_00 = (s32) p;
            mUnk_6b8.mUnk_04 = &mUnk_574;
            if (mUnk_6b8.mUnk_00 != 0) {
                Unk02007048B *r = *(Unk02007048B **) (mUnk_6b8.mUnk_04 + 0x4c);
                if (r != 0) {
                    func_020070c8((Billboard *) mUnk_6b8.mUnk_00, r);
                    mUnk_6b8.mUnk_0a = 19;
                    mUnk_6b8.mUnk_10 = -1;
                    mUnk_6b8.mUnk_0e = 0;
                    mUnk_6b8.mUnk_18 = 0;
                    func_02007960((Unk02007960 *) &mUnk_6b8);
                }
            }
        }
    }
}

void UnkStruct_02007bc4::func_0201014c() {
    mUnk_600 = 0;
    mUnk_616 = 0;
    mUnk_670 = mUnk_674 = mUnk_678 = 0;
    mUnk_702 = 0;
    mUnk_41f = 30;
    mUnk_3d0 = mUnk_640;
}

void UnkStruct_02007bc4::func_02010114() {
    mUnk_5f0 = 1;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_020100d8() {
    mUnk_5f0 = 2;
    mUnk_60a = 0;
    func_020127d0(20);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0201009c() {
    mUnk_5f0 = 3;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_02010060() {
    mUnk_5f0 = 4;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0201001c() {
    mUnk_5f0 = 5;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_0200ffd8() {
    mUnk_5f0 = 6;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_0200ff9c() {
    mUnk_5f0 = 7;
    mUnk_60a = 0;
    func_020127d0(8);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200fe80() {
    Unk0200fe80A v;
    Vec3 w;
    Vec3 x;
    mUnk_5f0 = 34;
    mUnk_60a = 0;
    func_020127d0(9);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    w = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_738, &w);
    mUnk_740 = mUnk_740 - 0x4000;
    x = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_744, &x);
    func_020b141c((Vec3 *) &mUnk_744, (Vec3 *) &mUnk_738);
    v = *(Unk0200fe80A *) vfunc_130();
    v.m.z = v.m.z - 0x3000;
    mUnk_384 = v.m.x;
    mUnk_388 = v.m.y;
    mUnk_38c = v.m.z;
}

void UnkStruct_02007bc4::func_0200fda4() {
    Vec3 v;
    Vec3 w;
    mUnk_5f0 = 35;
    mUnk_60a = 0;
    func_020127d0(10);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    v = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_738, &v);
    mUnk_740 = mUnk_740 + 0x4000;
    w = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_744, &w);
    func_020b141c((Vec3 *) &mUnk_744, (Vec3 *) &mUnk_738);
}

void UnkStruct_02007bc4::func_0200fd50() {
    mUnk_5f0 = 30;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    func_020140ac(this, 0);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200fcf8() {
    mUnk_5f0 = 31;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    func_020140ac(this, 0x3244);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200fcb8() {
    mUnk_5f0 = 38;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200fc80() {
    mUnk_5f0 = 39;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fc48() {
    mUnk_5f0 = 41;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fc10() {
    mUnk_5f0 = 42;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fbd8() {
    mUnk_5f0 = 43;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fba8() {
    mUnk_5f0 = 44;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
}

void UnkStruct_02007bc4::func_0200fb60() {
    mUnk_5f0 = 45;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    func_02010514(&mUnk_508);
}

void UnkStruct_02007bc4::func_0200fb18(u32 b) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    func_020127d0(11);
    func_0201014c();
    mUnk_600 = 1;
    mUnk_730 = b;
}

void UnkStruct_02007bc4::func_0200facc(u32 b) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_730 = b;
}

void UnkStruct_02007bc4::func_0200fa74() {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::func_0200f9dc(Vec3 *b, s32 c) {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f984() {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    func_020127d0(16);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::func_0200f8f8(Vec3 *b, s32 c) {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    func_020127d0(16);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f8b8() {
    mUnk_5f0 = 47;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f7e0(Vec3 *b) {
    mUnk_5f0 = 48;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    mUnk_610 = mUnk_62c->mUnk_8c;
    s32 c = mUnk_62c->mUnk_96;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::func_0200f6fc(Vec3 *b) {
    mUnk_5f0 = 49;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = mUnk_62c->mUnk_98;
    s32 c = mUnk_62c->mUnk_a2;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::func_0200f628(Vec3 *b) {
    mUnk_5f0 = 50;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = 0;
    mUnk_618 = 60;
    mUnk_615 = 1;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f5d4() {
    mUnk_5f0 = 51;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
    func_02004ed4(1);
}

void UnkStruct_02007bc4::func_0200f594() {
    mUnk_5f0 = 20;
    mUnk_60a = 0;
    func_020127d0(14);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f54c() {
    mUnk_5f0 = 21;
    mUnk_60a = 0;
    func_020127d0(15);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_0200f50c() {
    mUnk_5f0 = 18;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f4cc() {
    mUnk_5f0 = 19;
    mUnk_60a = 0;
    func_020127d0(12);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f410() {
    func_0201044c();
    mUnk_5f0 = 22;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    Unk02003260A *b = func_02008488();
    if (b != 0) {
        if (mUnk_75c != 0) {
            b->vfunc_70();
        } else {
            func_02017244(&data_020f18ac->mUnk_60dc[mUnk_558], b);
        }
    }
    func_02011f04(vfunc_130());
}
