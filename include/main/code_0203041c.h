#pragma once

#include "types.h"
#include "main/code_020b132c.h"
#include "main/code_020346f0.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_0203ffe0.h"
#include "main/code_02040018.h"
#include "main/code_02041078.h"
#include "main/code_02042d84.h"
#include "main/code_02067cc0.h"

class UnkStruct_0203041c;

struct UnkStruct_0203041cC {
    /* 00 */ u8 mUnk_00[7];
    /* 07 */ u8 mUnk_07;
};

struct UnkStruct_0203041cB {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05[0xf];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u8 mUnk_16[0x12];
    /* 28 */ UnkStruct_0203041cC *mUnk_28;
};

struct UnkStruct_0203041cD {
    /* 00 */ u8 mUnk_00[0x30];
    /* 30 */ s32 mUnk_30;
    /* 34 */ u8 mUnk_34;
};

class UnkStruct_0203041cE {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31(int a, UnkStruct_0203041c *b, UnkStruct_0203041c *c);
};

class UnkStruct_0203041c {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual int vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual int vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual Vec3 *vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual Vec3 *vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();

    void func_0203041c(Vec3 *p);
    void func_02030648(Vec3 *p);
    void func_02030684(Vec3 *p);
    void func_0203071c(Vec3 *p);
    void func_020307ac(Vec3 *p);
    void func_0203097c(Vec3 *p);
    void func_02030a20(Vec3 *p);
    void func_02030a78(Vec3 *p);
    void func_02030b74(Vec3 *q);
    void func_02030be0(Vec3 *p);
    void func_02030d64();
    int func_02030de8(int a);
    int func_02030e2c(int a);
    void func_02030e4c(Vec3 *p);
    void func_02030f0c(Vec3 *p);
    UnkStruct_0203041c *func_02031034();

    /* 04 */ u8 mUnk_04[0x34];
    /* 38 */ void *mUnk_38;
    /* 3c */ u8 mUnk_3c[0x3c];
    /* 78 */ Vec3 mUnk_78;
    /* 84 */ u8 mUnk_84[0x224];
    /* 2a8 */ u8 mUnk_2a8[0x16];
    /* 2be */ u8 mUnk_2be;
    /* 2bf */ u8 mUnk_2bf[0x159];
    /* 418 */ u32 mUnk_418;
    /* 41c */ u8 mUnk_41c[0x70];
    /* 48c */ UnkStruct_0203041c **mUnk_48c;
    /* 490 */ UnkStruct_0203041c *mUnk_490;
    /* 494 */ u8 mUnk_494[0xc];
    /* 4a0 */ s32 mUnk_4a0;
    /* 4a4 */ u8 mUnk_4a4[4];
    /* 4a8 */ u32 mUnk_4a8;
    /* 4ac */ u8 mUnk_4ac[0xc];
    /* 4b8 */ UnkStruct_0203041cB *mUnk_4b8;
    /* 4bc */ u8 mUnk_4bc[0x20];
    /* 4dc */ s32 mUnk_4dc;
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ u8 mUnk_4ec[0x108];
    /* 5f4 */ s32 mUnk_5f4;
    /* 5f8 */ Vec3 mUnk_5f8;
    /* 604 */ u32 mUnk_604;
    /* 608 */ UnkStruct_0203041c *mUnk_608;
    /* 60c */ u8 mUnk_60c[4];
    /* 610 */ UnkStruct_0203041cD *mUnk_610;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u16 mUnk_618;
    /* 61a */ u16 mUnk_61a;
    /* 61c */ u16 mUnk_61c;
    /* 61e */ u8 mUnk_61e[2];
    /* 620 */ u8 mUnk_620;
    /* 621 */ u8 mUnk_621[9];
    /* 62a */ u8 mUnk_62a;
    /* 62b */ u8 mUnk_62b[0x12];
    /* 63d */ u8 mUnk_63d;
    /* 63e */ u8 mUnk_63e[0x1e];
    /* 65c */ u8 mUnk_65c;
    /* 65d */ u8 mUnk_65d[0xf];
    /* 66c */ u8 mUnk_66c;
    /* 66d */ u8 mUnk_66d[2];
    /* 66f */ u8 mUnk_66f;
    /* 670 */ u8 mUnk_670[2];
    /* 672 */ u8 mUnk_672;
    /* 673 */ u8 mUnk_673[0xd];
    /* 680 */ u16 mUnk_680;
    /* 682 */ u16 mUnk_682;
    /* 684 */ u8 mUnk_684[4];
    /* 688 */ s32 mUnk_688;
    /* 68c */ s32 mUnk_68c;
    /* 690 */ s32 mUnk_690;
    /* 694 */ u8 mUnk_694[0xc];
    /* 6a0 */ s32 mUnk_6a0;
    /* 6a4 */ s32 mUnk_6a4;
    /* 6a8 */ s32 mUnk_6a8;
    /* 6ac */ s32 mUnk_6ac;
    /* 6b0 */ u8 mUnk_6b0[0xc];
    /* 6bc */ s32 mUnk_6bc;
    /* 6c0 */ u8 mUnk_6c0[0xc];
    /* 6cc */ s32 mUnk_6cc;
    /* 6d0 */ u8 mUnk_6d0[0x40];
    /* 710 */ s32 mUnk_710;
};

struct UnkStruct_0203041cF {
    /* 00 */ UnkStruct_0203041cD *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

void func_02043ba8(void *a);
void func_02043bcc(void *a, int b);
void func_02043c00(void *a, UnkStruct_020346f0 *b);
void func_02043a2c(UnkStruct_020346f0 *a);
int func_020415d8(UnkStruct_020346f0 *a);
void func_02041424(UnkStruct_020346f0 *a, int b);
int func_02044844(int a);
void func_0204371c(void *a, int b);
int func_02067c70(void *a);
UnkStruct_0203041cF func_020676ec(void *a, Vec3 *b, Vec3 *c, UnkStruct_020346f0 *d, int e, int f, int g, int h);
int func_02042b8c(UnkStruct_020346f0 *a);
void func_020426a4(UnkStruct_020346f0 *a);
Vec3 func_02041028(UnkStruct_020346f0 *a, int b);
Vec3 func_020447c0(s32 a);
void func_020375f0(UnkStruct_020346f0 *a, void *b, int c, int d, Vec3 *e);
void func_0203fe78(UnkStruct_020346f0 *a);
void func_02041de0(UnkStruct_020346f0 *a);
void func_02040eb0(UnkStruct_020346f0 *a);
int func_0202c42c(void *a, int b);
int func_02043d44(UnkStruct_020346f0 *a);