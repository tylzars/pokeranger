#include "main/code_0200e998.h"
#include "main/code_0200f410.h"

#pragma thumb off

void UnkStruct_02007bc4::EnterState24() {
    mUnk_5f0 = 24;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    Vec3 position = *GetCharacterHandlePosition(&mUnk_754);
    func_02011f04(&position);
}

void UnkStruct_02007bc4::EnterState25(Vec3 *goal) {
    Vec3 start;
    func_0201044c();
    mUnk_5f0 = 25;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    if (GetProbeTerrainBitsAt(&mUnk_2fc, vfunc_130(), 4) != 0) {
        start = *vfunc_130();
    } else {
        start = *vfunc_130();
        start.x += 0x6000;
        mUnk_384 = start.x;
        mUnk_388 = start.y;
        mUnk_38c = start.z;
    }
    func_0205bfa4(mUnk_2f8, &start);
    func_02011f04(goal);
}

void UnkStruct_02007bc4::EnterState9() {
    mUnk_5f0 = 9;
    mUnk_60a = 0;
    func_020127d0(18);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    func_02010184();
}

void UnkStruct_02007bc4::EnterState10() {
    mUnk_5f0 = 10;
    mUnk_60a = 0;
    func_020127d0(18);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    func_02010184();
}

void UnkStruct_02007bc4::EnterState52() {
    mUnk_5f0 = 52;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState53() {
    mUnk_5f0 = 53;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState54() {
    mUnk_5f0 = 54;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState62() {
    mUnk_5f0 = 62;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState55() {
    mUnk_5f0 = 55;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
    func_02004204(1);
    func_02012574();
}

void UnkStruct_02007bc4::EnterState56() {
    mUnk_5f0 = 56;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState57() {
    mUnk_5f0 = 57;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
    mUnk_734 = 0x2800;
    mUnk_702 = 30;
    mUnk_41f = 0;
}

void UnkStruct_02007bc4::EnterState58() {
    mUnk_5f0 = 58;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState59() {
    mUnk_5f0 = 59;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
}

void EnterState60(UnkStruct_02007bc4 *self, Vec3 *goal, s32 c, s32 d, s32 e) {
    self->mUnk_5f0 = 60;
    self->mUnk_60a = 0;
    self->func_020127d0(1);
    self->func_0201014c();
    self->mUnk_601 = FALSE;
    func_02005530(self, 0);
    self->mUnk_600 = TRUE;
    self->mUnk_734 = 0;
    self->mUnk_6f0 = goal->x;
    self->mUnk_6f4 = goal->y;
    self->mUnk_6f8 = goal->z;
    self->mUnk_6fc = c;
    if (d == 0) {
        d = 1;
    }
    self->mUnk_6fe = d;
    self->mUnk_700 = e;
}

void EnterState61(UnkStruct_02007bc4 *self, s32 b, s32 c) {
    self->mUnk_5f0 = 61;
    self->mUnk_60a = 0;
    self->func_020127d0(3);
    self->func_0201014c();
    self->mUnk_601 = FALSE;
    func_02005530(self, 0);
    self->mUnk_600 = TRUE;
    self->mUnk_734 = 0x4000;
    if (b == 0) {
        b = 1;
    }
    self->mUnk_700 = b;
    self->mUnk_6fe = c;
}

void UnkStruct_02007bc4::EnterState63() {
    mUnk_5f0 = 63;
    mUnk_60a = 0;
    func_020127d0(4);
    func_0201014c();
    mUnk_601 = TRUE;
    mUnk_600 = TRUE;
}

void UnkStruct_02007bc4::EnterState11() {
    mUnk_5f0 = 11;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = FALSE;
}

void UnkStruct_02007bc4::EnterState12() {
    mUnk_5f0 = 12;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = FALSE;
}

void UnkStruct_02007bc4::EnterState13() {
    mUnk_5f0 = 13;
    mUnk_60a = 0;
    func_020127d0(22);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = FALSE;
    func_020140ac(this, -0x25b3);
}

void UnkStruct_02007bc4::EnterState14() {
    mUnk_5f0 = 14;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = FALSE;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState15() {
    mUnk_5f0 = 15;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = FALSE;
    mUnk_65c = 0;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState16(s32 b) {
    mUnk_5f0 = 16;
    mUnk_60a = 0;
    func_020127d0(11);
    func_0201014c();
    mUnk_601 = FALSE;
    func_02005530(this, 0);
    mUnk_600 = TRUE;
    mUnk_730 = b;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState17() {
    mUnk_5f0 = 17;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = FALSE;
}

void UnkStruct_02007bc4::EnterState37(Vec3 *goal) {
    Vec3 offset;
    Vec3 position;
    mUnk_5f0 = 37;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = FALSE;
    func_02004204(0);
    offset = *goal;
    position = *vfunc_130();
    SubtractFromVec(&offset, &position);
    if (VEC_Mag(&offset) > 0) {
        func_020140ac(this, FX_Atan2(offset.x, offset.z));
    }
}

void UnkStruct_02007bc4::EnterState26() {
    mUnk_5f0 = 26;
    mUnk_60a = 0;
    func_020127d0(17);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::EnterState27() {
    mUnk_5f0 = 27;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    func_02005530(this, 0);
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState28() {
    mUnk_5f0 = 28;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = TRUE;
    func_02005530(this, 0);
    mUnk_618 = 120;
    mUnk_615 = TRUE;
}

void UnkStruct_02007bc4::EnterState29() {
    mUnk_5f0 = 29;
    mUnk_60a = 0;
    func_020127d0(23);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = FALSE;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mUnk_5fe = mUnk_5fe | 1;
}

s32 UnkStruct_02007bc4::EnterState32() {
    mUnk_5f0 = 32;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = FALSE;
    mUnk_600 = FALSE;
    func_02005530(this, 0);
}
