#pragma once

#include "types.h"
#include "main/code_02074ad4.h"

struct Unk020b567c;
class UnkStruct_0200103c;

struct Unk02001378B;

struct Unk02001378 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk02001378B *mUnk_04;
    /* 08 */ Unk02001378 *mUnk_08;
    /* 0c */ Unk02001378 *mUnk_0c;
};

struct Unk02001378B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02001378 *mUnk_08;
    /* 0c */ Unk02001378 *mUnk_0c;
};

class UnkStruct_020011fcB {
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
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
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
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
};

typedef struct Unk020f500c {
    /* 00 */ u8 pad_00[0x8c];
    /* 8c */ NNSSndHeap *mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ NNSSndSeqPlayer *mUnk_94[2];
    /* 9c */ void *mUnk_9c;
    /* a0 */ u32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
} Unk020f500c;

struct Unk020011fc {
    /* 00000 */ Unk020f500c *mUnk_00;
    /* 00004 */ u8 pad_00004[0x8];
    /* 0000c */ UnkStruct_020f1878 mUnk_0c;
    /* 000cc */ u8 mUnk_cc[1];
    /* 000cd */ u8 pad_000cd[0x63];
    /* 00130 */ UnkStruct_020011fcB *mUnk_130;
    /* 00134 */ u8 pad_00134[0x1459c];
    /* 146d0 */ u8 mUnk_146d0;
    /* 146d1 */ u8 mUnk_146d1;
    /* 146d2 */ u8 pad_146d2[0xa];
    /* 146dc */ void (*mUnk_146dc)();
    /* 146e0 */ void *mUnk_146e0;
    /* 146e4 */ u32 mUnk_146e4;
    /* 146e8 */ u32 mUnk_146e8;
};

// Declared here until the code that defines them is added.
Unk020011fc *func_020015a4(Unk020011fc *a);

void func_0201eb84(void *a);
void func_020b5530();
extern "C" void StopDmaSendPxiThenWaitForReset(u32 a);
void func_020b1178();
extern "C" void VBlankIntrWait();
void func_020011fc();
void func_02001348(UnkStruct_0200103c *a);
u32 func_02001360(Unk02001378B *a);
u32 func_02001364(Unk02001378B *a);
void func_02001368(UnkStruct_0200103c *a, s32 b);
void func_02001378(Unk02001378 *a, Unk02001378B *b);
void func_02001398(Unk02001378 *a, Unk02001378B *b);
void func_020013bc(Unk02001378 *a);

extern Unk020b567c *data_020f5004;
extern Unk020f500c *data_020f500c;

class UnkStruct_02001184 {
public:
    UnkStruct_02001184();
    virtual ~UnkStruct_02001184();
    virtual void func_v2();
};

class UnkStruct_020011a4 : public UnkStruct_02001184 {
public:
    UnkStruct_020011a4();
    virtual ~UnkStruct_020011a4();
};
