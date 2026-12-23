#pragma once

#include "types.h"

struct Unk02007048B;
#include "main/code_02003260G.h"
#include "fixed_vector_math_4.h"
#include "main/code_020b2bfc.h"
#include "main/code_02007558.h"
#include "main/code_020b62ac.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_020075cc.h"
#include "main/code_02046e8c.h"
#include "main/code_020079b0.h"
#include "main/code_02058450.h"
#include "main/code_0206a318.h"
#include "main/code_0206450c.h"

struct Unk020dc6ac {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u32 mUnk_04;
};

class Map;
class UnkStruct_02007bc4;
struct MapSpawnMgr;
struct Billboard;
struct Unk02007048B;
struct Unk020f18b4B;
class Control;
struct CachedDataFileRef;
struct ScriptThread;
struct MissionState;

class Unk02003260I {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3();
    virtual void vfunc_4(s32 a);
    virtual s32 vfunc_5(s32 a);
    virtual s32 vfunc_6();
    virtual s32 vfunc_7(s32 a);
    virtual void vfunc_8(s32 a);
    /* 0x04 */ u8 mUnk_04[0x1c];
};

class Unk02003260H {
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
    virtual s32 vfunc_16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 vfunc_17(s32 a, s32 b, s32 c, s32 d);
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
    virtual s32 vfunc_32(u32 a);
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
    virtual s32 vfunc_51(s32 a, s32 b, s32 c);
    virtual s32 vfunc_52(s32 a, s32 b, s32 c);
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
    virtual s32 vfunc_66();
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
    virtual Vec3 vfunc_101(s32 a);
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
    virtual void vfunc_115(s32 a);
};

struct PlayerJumpData {
    /* 0x00 */ u16 mRiseSpeed;
    /* 0x02 */ u16 mGravity;
    /* 0x04 */ u8 pad_04[0x2];
    /* 0x06 */ u8 mShiftCellsZ;
    /* 0x07 */ u8 mDistanceCells;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

struct Unk02003260L {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u8 mUnk_10[0x4];
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u16 mUnk_1a;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u16 mUnk_1e;
    /* 0x20 */ u16 mUnk_20;
    /* 0x22 */ u16 mUnk_22;
    /* 0x24 */ u16 mUnk_24;
    /* 0x26 */ u16 mUnk_26;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u16 mUnk_2a;
    /* 0x2c */ u16 mUnk_2c;
    /* 0x2e */ u16 mUnk_2e;
    /* 0x30 */ u16 mUnk_30;
    /* 0x32 */ u16 mUnk_32;
    /* 0x34 */ u16 mUnk_34;
    /* 0x36 */ u16 mUnk_36;
    /* 0x38 */ u16 mUnk_38;
    /* 0x3a */ u16 mUnk_3a;
    /* 0x3c */ u16 mUnk_3c;
    /* 0x3e */ u16 mUnk_3e;
    /* 0x40 */ u16 mUnk_40;
    /* 0x42 */ u16 mUnk_42;
    /* 0x44 */ u16 mUnk_44;
    /* 0x46 */ u16 mUnk_46;
    /* 0x48 */ u16 mUnk_48;
    /* 0x4a */ u16 mUnk_4a;
    /* 0x4c */ u16 mUnk_4c;
    /* 0x4e */ u16 mUnk_4e;
    /* 0x50 */ u8 mUnk_50[0x2];
    /* 0x52 */ u16 mUnk_52;
    /* 0x54 */ u16 mUnk_54;
    /* 0x56 */ u16 mUnk_56;
    /* 0x58 */ u16 mUnk_58;
    /* 0x5a */ u16 mUnk_5a;
    /* 0x5c */ u16 mUnk_5c;
    /* 0x5e */ u16 mUnk_5e;
    /* 0x60 */ u16 mUnk_60;
    /* 0x62 */ u16 mUnk_62;
    /* 0x64 */ u16 mUnk_64;
    /* 0x66 */ u8 mUnk_66[0x2];
    /* 0x68 */ PlayerJumpData mUnk_68[2];
    /* 0x80 */ u8 mUnk_80[0x4];
    /* 0x84 */ u16 mUnk_84;
    /* 0x86 */ u16 mUnk_86;
    /* 0x88 */ u8 mUnk_88[0x4];
    /* 0x8c */ u16 mUnk_8c;
    /* 0x8e */ u8 mUnk_8e[0x2];
    /* 0x90 */ u16 mUnk_90;
    /* 0x92 */ u16 mUnk_92;
    /* 0x94 */ u8 mUnk_94[0x2];
    /* 0x96 */ u16 mUnk_96;
    /* 0x98 */ u16 mUnk_98;
    /* 0x9a */ u8 mUnk_9a[0x2];
    /* 0x9c */ u16 mUnk_9c;
    /* 0x9e */ u16 mUnk_9e;
    /* 0xa0 */ u8 mUnk_a0[0x2];
    /* 0xa2 */ u16 mUnk_a2;
    /* 0xa4 */ u16 mUnk_a4;
    /* 0xa6 */ u16 mUnk_a6;
    /* 0xa8 */ u16 mUnk_a8;
    /* 0xaa */ u16 mUnk_aa;
    /* 0xac */ u16 mUnk_ac;
    /* 0xae */ u16 mUnk_ae;
    /* 0xb0 */ u16 mUnk_b0;
    /* 0xb2 */ u8 mUnk_b2[0x2];
    /* 0xb4 */ u16 mUnk_b4;
    /* 0xb6 */ u16 mUnk_b6;
    /* 0xb8 */ u16 mUnk_b8;
    /* 0xba */ u16 mUnk_ba;
    /* 0xbc */ u8 mUnk_bc[0x2];
    /* 0xbe */ u16 mUnk_be;
    /* 0xc0 */ u8 mUnk_c0[4];
    /* 0xc4 */ u16 mUnk_c4;
    /* 0xc6 */ u16 mUnk_c6;
    /* 0xc8 */ u16 mUnk_c8;
    /* 0xca */ u16 mUnk_ca;
};

struct Unk02003260M {
    /* 0x00 */ u8 mUnk_00[0x4];
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 mUnk_0e[0x2];
    /* 0x10 */ u16 mUnk_10;
    /* 0x12 */ u8 pad_12[0x6];
};

struct Unk02003260O {
    /* 0x00 */ const void *mUnk_00;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ signed char mUnk_09;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ signed char mUnk_0c;
    /* 0x0d */ signed char mUnk_0d;
    /* 0x0e */ signed char mUnk_0e;
    /* 0x0f */ u8 mUnk_0f[0x5];
};

struct Unk02012ef4B {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(struct Unk02003260A *a);
    virtual s32 vfunc_0c();
    virtual s32 vfunc_10();
    virtual s32 vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20(u8 *a);
    virtual void vfunc_24(u8 *a);
};

class UnkStruct_020346f0;

struct Unk0201233cB {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
};

struct Unk02003260A {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual s32 vfunc_08();
    virtual s32 vfunc_0c();
    virtual s32 vfunc_10();
    virtual s32 vfunc_14(s32 a);
    virtual void vfunc_18();
    virtual s32 vfunc_1c();
    virtual void vfunc_20();
    virtual s32 vfunc_24();
    virtual s32 vfunc_28();
    virtual s32 vfunc_2c();
    virtual s32 vfunc_30();
    virtual s32 vfunc_34();
    virtual void vfunc_38(s32 a);
    virtual void vfunc_3c(s32 a);
    virtual s32 vfunc_40(s32 a);
    virtual s32 vfunc_44();
    virtual s32 vfunc_48();
    virtual void vfunc_4c(s32 a, s32 b);
    virtual s32 vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5c();
    virtual s32 vfunc_60();
    virtual s32 vfunc_64();
    virtual s32 vfunc_68(s32 a, s32 b, s32 c);
    virtual void vfunc_6c(s32 a, s32 b, s32 c);
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual s32 vfunc_78();
    virtual s32 vfunc_7c(Unk02003260A *a);
    virtual void vfunc_80();
    virtual s32 vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8c();
    virtual s32 vfunc_90();
    virtual s32 vfunc_94(Vec3 *a, s32 b);
    virtual void vfunc_98(Vec3 *a, s32 *b);
    virtual void vfunc_9c();
    virtual void vfunc_a0();
    virtual void vfunc_a4();
    virtual void vfunc_a8();
    virtual void vfunc_ac();
    virtual s32 vfunc_b0();
    virtual void vfunc_b4();
    virtual void vfunc_b8();
    virtual void vfunc_bc(s32 a);
    virtual void vfunc_c0(u32 a);
    virtual s32 vfunc_c4();
    virtual void vfunc_c8();
    virtual void vfunc_cc();
    virtual void vfunc_d0();
    virtual s32 vfunc_d4();
    virtual void vfunc_d8();
    virtual s32 vfunc_dc();
    virtual void vfunc_e0();
    virtual void vfunc_e4(Vec3 *a, s32 b);
    virtual s32 vfunc_e8();
    virtual void vfunc_ec();
    virtual void vfunc_f0();
    virtual void vfunc_f4();
    virtual void vfunc_f8(UnkStruct_02007bc4 *a);
    virtual void vfunc_fc(UnkStruct_02007bc4 *a, Vec3 *b);
    virtual void vfunc_100();
    virtual void vfunc_104();
    virtual void vfunc_108();
    virtual void vfunc_10c();
    virtual void vfunc_110();
    virtual void vfunc_114();
    virtual void vfunc_118();
    virtual void vfunc_11c();
    virtual void vfunc_120();
    virtual Vec3 vfunc_124();
    virtual void vfunc_128(Vec3 *a);
    virtual void vfunc_12c();
    virtual Vec3 *vfunc_130();
    virtual void vfunc_134(s32 a);
    virtual s32 vfunc_138();
    /* 0x004 */ u32 mUnk_04;
    /* 0x008 */ u32 mUnk_08;
    /* 0x00c */ u8 mUnk_0c[0x4];
    /* 0x010 */ Unk020f18b4B *mUnk_10;
    /* 0x014 */ u8 mUnk_14[0x10];
    /* 0x024 */ s32 mUnk_24;
    /* 0x028 */ u8 mUnk_28[0x4];
    /* 0x02c */ s32 mUnk_2c;
    /* 0x030 */ s32 mUnk_30;
    /* 0x034 */ u8 mUnk_34;
    /* 0x035 */ u8 mUnk_35[0x3];
    /* 0x038 */ Unk02007048B *mUnk_38;
    /* 0x03c */ u8 mUnk_3c[0x8];
    /* 0x044 */ Unk02007558 mUnk_44;
    /* 0x058 */ u8 mUnk_58[0xc];
    /* 0x064 */ Unk02003260H *mUnk_64;
    /* 0x068 */ u8 mUnk_68[0x10];
    /* 0x078 */ s32 mUnk_78;
    /* 0x07c */ s32 mUnk_7c;
    /* 0x080 */ s32 mUnk_80;
    /* 0x084 */ u8 mUnk_84[0x6];
    /* 0x08a */ s16 mUnk_8a;
    /* 0x08c */ u16 mUnk_8c;
    /* 0x08e */ u8 mUnk_8e;
    /* 0x08f */ u8 mUnk_8f;
    /* 0x090 */ u8 mUnk_90[0x4];
    /* 0x094 */ Unk02007558 mUnk_94;
    /* 0x0a8 */ u8 mUnk_a8[0x200];
    /* 0x2a8 */ u8 mUnk_2a8[0x4];
    /* 0x2ac */ s16 mUnk_2ac;
    /* 0x2ae */ u8 mUnk_2ae[0x9];
    /* 0x2b7 */ u8 mUnk_2b7;
    /* 0x2b8 */ u32 mUnk_2b8;
    /* 0x2bc */ u8 mUnk_2bc[0x3];
    /* 0x2bf */ u8 mUnk_2bf;
    /* 0x2c0 */ u8 mUnk_2c0[0x38];
    /* 0x2f8 */ Map *mUnk_2f8;
    /* 0x2fc */ MapColl mUnk_2fc;
    /* 0x344 */ u32 mUnk_344;
    /* 0x348 */ u8 mUnk_348[0x8];
    /* 0x350 */ u8 mUnk_350;
    /* 0x351 */ u8 mUnk_351[0x3];
    /* 0x354 */ s32 mUnk_354;
    /* 0x358 */ s32 mUnk_358;
    /* 0x35c */ s32 mUnk_35c;
    /* 0x360 */ s32 mUnk_360;
    /* 0x364 */ s32 mUnk_364;
    /* 0x368 */ s32 mUnk_368;
    /* 0x36c */ s32 mUnk_36c;
    /* 0x370 */ s32 mUnk_370;
    /* 0x374 */ s32 mUnk_374;
    /* 0x378 */ s32 mUnk_378;
    /* 0x37c */ Unk02003260A *mUnk_37c;
    /* 0x380 */ Unk02003260A *mUnk_380;
    /* 0x384 */ s32 mUnk_384;
    /* 0x388 */ s32 mUnk_388;
    /* 0x38c */ s32 mUnk_38c;
    /* 0x390 */ Vec3 mUnk_390;
    /* 0x39c */ s32 mUnk_39c;
    /* 0x3a0 */ s32 mUnk_3a0;
    /* 0x3a4 */ s32 mUnk_3a4;
    /* 0x3a8 */ s32 mUnk_3a8;
    /* 0x3ac */ s32 mUnk_3ac;
    /* 0x3b0 */ s32 mUnk_3b0;
    /* 0x3b4 */ Vec3 mUnk_3b4;
    /* 0x3c0 */ s32 mUnk_3c0;
    /* 0x3c4 */ s32 mUnk_3c4;
    /* 0x3c8 */ s32 mUnk_3c8;
    /* 0x3cc */ s32 mUnk_3cc;
    /* 0x3d0 */ s32 mUnk_3d0;
    /* 0x3d4 */ s32 mUnk_3d4;
    /* 0x3d8 */ s32 mUnk_3d8;
    /* 0x3dc */ s32 mUnk_3dc;
    /* 0x3e0 */ s32 mUnk_3e0;
    /* 0x3e4 */ s32 mUnk_3e4;
    /* 0x3e8 */ s32 mUnk_3e8;
    /* 0x3ec */ s32 mUnk_3ec;
    /* 0x3f0 */ u8 mUnk_3f0;
    /* 0x3f1 */ u8 mUnk_3f1[3];
    /* 0x3f4 */ u32 mUnk_3f4;
    /* 0x3f8 */ s32 mUnk_3f8;
    /* 0x3fc */ s32 mUnk_3fc;
    /* 0x400 */ s32 mUnk_400;
    /* 0x404 */ s32 mUnk_404;
    /* 0x408 */ s32 mUnk_408;
    /* 0x40c */ u16 mUnk_40c;
    /* 0x40e */ u16 mUnk_40e;
    /* 0x410 */ u16 mUnk_410;
    /* 0x412 */ u8 mUnk_412;
    /* 0x413 */ u8 pad_413;
    /* 0x414 */ s32 mUnk_414;
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u16 mUnk_41c;
    /* 0x41e */ u8 mUnk_41e;
    /* 0x41f */ u8 mUnk_41f;
    /* 0x420 */ ColorFade mUnk_420;
    /* 0x434 */ ColorFade mUnk_434;
    /* 0x448 */ u8 mUnk_448;
    /* 0x449 */ u8 mUnk_449;
    /* 0x44a */ u8 mUnk_44a;
    /* 0x44b */ u8 mUnk_44b;
    /* 0x44c */ Unk0206a318C mUnk_44c;
    /* 0x454 */ Unk0206a318C mUnk_454;
    /* 0x45c */ CachedDataFileRef mUnk_45c;
    /* 0x460 */ u8 mUnk_460[0x4];
    /* 0x464 */ Control *mUnk_464;
    /* 0x468 */ Control *mUnk_468;
    /* 0x46c */ s32 mUnk_46c;
    /* 0x470 */ s32 mUnk_470;
    /* 0x474 */ ScriptThread *mUnk_474;
    /* 0x478 */ u16 mUnk_478;
    /* 0x47a */ u8 mUnk_47a[0x6];
    /* 0x480 */ Unk02003260G *mUnk_480;
    /* 0x484 */ Unk02003260A *mUnk_484;
    /* 0x488 */ Unk02003260A *mUnk_488;
    /* 0x48c */ s32 mUnk_48c;
    union {
        /* 0x490 */ u32 mUnk_490;
        /* 0x490 */ class UnkStruct_02007bc4 *mUnk_490B;
    };
    /* 0x494 */ u8 mUnk_494;
    /* 0x495 */ u8 mUnk_495[0x3];
    /* 0x498 */ s32 mUnk_498;
    /* 0x49c */ s32 mUnk_49c;
    /* 0x4a0 */ s32 mUnk_4a0;
    /* 0x4a4 */ s32 mUnk_4a4;
    /* 0x4a8 */ u8 mUnk_4a8;
    /* 0x4a9 */ u8 mUnk_4a9;
    /* 0x4aa */ u8 mUnk_4aa;
    /* 0x4ab */ u8 mUnk_4ab;
    /* 0x4ac */ u8 mUnk_4ac;
    /* 0x4ad */ u8 mUnk_4ad[0x3];
    /* 0x4b0 */ s32 mUnk_4b0;
    /* 0x4b4 */ s16 mUnk_4b4;
    /* 0x4b6 */ s16 mUnk_4b6;
    /* 0x4b8 */ u8 mUnk_4b8;
    /* 0x4b9 */ u8 mUnk_4b9;
    /* 0x4ba */ u8 mUnk_4ba;
    /* 0x4bb */ u8 mUnk_4bb;
    /* 0x4bc */ u8 mUnk_4bc[0x14];
    /* 0x4d0 */ s32 mUnk_4d0;
    /* 0x4d4 */ u8 mUnk_4d4;
    /* 0x4d5 */ u8 mUnk_4d5[0x3];
    /* 0x4d8 */ Vec3 mUnk_4d8;
    /* 0x4e4 */ u8 pad_4e4[0x10];
    /* 0x4f4 */ u8 mUnk_4f4;
    /* 0x4f5 */ u8 mUnk_4f5[0x10];
    /* 0x505 */ u8 mUnk_505;
    /* 0x506 */ u8 pad_506;
    /* 0x507 */ u8 mUnk_507;
    /* 0x508 */ Unk02003260I mUnk_508;
    /* 0x528 */ Unk02003260I mUnk_528;
    /* 0x548 */ s32 mUnk_548;
    /* 0x54c */ s32 mUnk_54c;
    /* 0x550 */ Unk02003260O *mUnk_550;
    /* 0x554 */ Unk02003260M *mUnk_554;
    /* 0x558 */ s16 mUnk_558;
    /* 0x55a */ s16 mUnk_55a;
    /* 0x55c */ s16 mUnk_55c;
    /* 0x55e */ u16 mUnk_55e;
    /* 0x560 */ s32 mUnk_560;
    /* 0x564 */ u8 mUnk_564;
    /* 0x565 */ u8 mUnk_565;
    /* 0x566 */ u8 mUnk_566;
    /* 0x567 */ u8 mUnk_567[0xd];
    /* 0x574 */ Unk02007048B *mUnk_574[31];
    /* 0x5f0 */ s32 mUnk_5f0;
    /* 0x5f4 */ u16 mUnk_5f4;
    /* 0x5f6 */ u16 mUnk_5f6;
    /* 0x5f8 */ u16 mUnk_5f8;
    /* 0x5fa */ u16 mUnk_5fa;
    /* 0x5fc */ u16 mUnk_5fc;
    /* 0x5fe */ u16 mUnk_5fe;
    /* 0x600 */ u8 mUnk_600;
    /* 0x601 */ u8 mUnk_601;
    /* 0x602 */ u8 mUnk_602[0x2];
    /* 0x604 */ s32 mUnk_604;
    /* 0x608 */ u16 mUnk_608;
    /* 0x60a */ s16 mUnk_60a;
    /* 0x60c */ u8 mUnk_60c;
    /* 0x60d */ u8 mUnk_60d;
    /* 0x60e */ u8 mUnk_60e;
    /* 0x60f */ u8 mUnk_60f;
    /* 0x610 */ u16 mUnk_610;
    /* 0x612 */ u8 mUnk_612;
    /* 0x613 */ u8 mUnk_613;
    /* 0x614 */ u8 mUnk_614;
    /* 0x615 */ u8 mUnk_615;
    /* 0x616 */ u8 mUnk_616;
    /* 0x617 */ u8 mUnk_617;
    /* 0x618 */ u16 mUnk_618;
    /* 0x61a */ u16 mUnk_61a;
    /* 0x61c */ s32 mUnk_61c;
    /* 0x620 */ s32 mUnk_620;
    /* 0x624 */ s32 mUnk_624;
    /* 0x628 */ s32 mUnk_628;
    /* 0x62c */ Unk02003260L *mUnk_62c;
    /* 0x630 */ s32 mUnk_630;
    /* 0x634 */ s32 mUnk_634;
    /* 0x638 */ s32 mUnk_638;
    /* 0x63c */ s32 mUnk_63c;
    /* 0x640 */ s32 mUnk_640;
    /* 0x644 */ s32 mUnk_644;
    /* 0x648 */ s32 mUnk_648;
    /* 0x64c */ s32 mUnk_64c;
    /* 0x650 */ Vec3 mUnk_650;
    /* 0x65c */ s32 mUnk_65c;
    /* 0x660 */ s32 mUnk_660;
    /* 0x664 */ s32 mUnk_664;
    /* 0x668 */ u8 mUnk_668;
    /* 0x669 */ u8 mUnk_669[0x3];
    /* 0x66c */ s32 mUnk_66c;
    /* 0x670 */ s32 mUnk_670;
    /* 0x674 */ s32 mUnk_674;
    /* 0x678 */ s32 mUnk_678;
    /* 0x67c */ s32 mUnk_67c;
    /* 0x680 */ u16 mUnk_680;
    /* 0x682 */ u8 mUnk_682[0x2];
    /* 0x684 */ s32 mUnk_684;
    /* 0x688 */ u16 mUnk_688;
    /* 0x68a */ u8 mUnk_68a[0x2];
    /* 0x68c */ BillboardAnimator mUnk_68c;
    /* 0x6b4 */ s32 mUnk_6b4;
    /* 0x6b8 */ BillboardAnimator mUnk_6b8;
    /* 0x6e0 */ Billboard *mUnk_6e0;
    /* 0x6e4 */ u16 mUnk_6e4;
    /* 0x6e6 */ u16 mUnk_6e6;
    /* 0x6e8 */ s32 mUnk_6e8;
    /* 0x6ec */ s32 mUnk_6ec;
    /* 0x6f0 */ s32 mUnk_6f0;
    /* 0x6f4 */ s32 mUnk_6f4;
    /* 0x6f8 */ s32 mUnk_6f8;
    /* 0x6fc */ u16 mUnk_6fc;
    /* 0x6fe */ u16 mUnk_6fe;
    /* 0x700 */ u16 mUnk_700;
    /* 0x702 */ u8 mUnk_702;
    /* 0x703 */ u8 mUnk_703;
    /* 0x704 */ u8 mUnk_704;
    /* 0x705 */ u8 mUnk_705[0x3];
    /* 0x708 */ s32 mUnk_708;
    /* 0x70c */ s32 mUnk_70c;
    /* 0x710 */ s32 mUnk_710;
    /* 0x714 */ s32 mUnk_714;
    /* 0x718 */ s32 mUnk_718;
    /* 0x71c */ s32 mUnk_71c;
    /* 0x720 */ s32 mUnk_720;
    /* 0x724 */ s32 mUnk_724;
    /* 0x728 */ s32 mUnk_728;
    /* 0x72c */ s32 mUnk_72c;
    /* 0x730 */ u32 mUnk_730;
    /* 0x734 */ s32 mUnk_734;
    /* 0x738 */ Vec3 mUnk_738;
    /* 0x744 */ Vec3 mUnk_744;
    /* 0x750 */ s32 mUnk_750;
    /* 0x754 */ Unk02003260G mUnk_754;
    /* 0x75c */ u8 mUnk_75c;
    /* 0x75d */ u8 mUnk_75d[0x3];
    /* 0x760 */ CachedDataFileRef *mUnk_760;
    /* 0x764 */ u8 mUnk_764[0x8];
    /* 0x76c */ Unk02007048B *mUnk_76c[31];
    /* 0x7e8 */ Unk0206a318C mUnk_7e8;
    /* 0x7f0 */ s32 mUnk_7f0;
    /* 0x7f4 */ s32 mUnk_7f4;
    /* 0x7f8 */ s32 mUnk_7f8;
    /* 0x7fc */ u8 mUnk_7fc;
    /* 0x7fd */ u8 mUnk_7fd[0x123];
};

struct Unk02003260B {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual s32 vfunc_18();
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05[0x6f];
};

struct CharacterMgr {
    CharacterMgr(u32 b);
    virtual ~CharacterMgr();

    /* 0x0004 */ u32 mUnk_04;
    /* 0x0008 */ Unk02003260A *mUnk_08;
    /* 0x000c */ Unk02003260B *mUnk_0c;
    /* 0x0010 */ Unk02003260G *mUnk_10;
    /* 0x0014 */ Unk02003260G *mUnk_14;
    /* 0x0018 */ s32 mUnk_18;
    /* 0x001c */ Unk02003260A *mUnk_1c;
    /* 0x0020 */ Unk02003260A *mUnk_20;
    /* 0x0024 */ s32 mUnk_24;
    /* 0x0028 */ s32 mUnk_28;
    /* 0x002c */ u32 mUnk_2c;
    /* 0x0030 */ ColorFade mUnk_30[5];
    /* 0x0094 */ Unk020b63a0 mUnk_94[5];
    /* 0x00d0 */ u16 mUnk_d0[5][64];
};

class Map;

struct Unk02003260W {
    /* 0x00 */ u32 mUnk_00[4];
};

struct Unk02003260V {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ Unk02003260W mUnk_08;
};

struct Unk02003260U {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk02003260V mUnk_04;
};

struct Unk02003260X {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ Unk02003260V mUnk_0c;
};

struct Unk02003260Z {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 pad_07;
};

struct Unk02003260P {
    /* 0x00 */ const char *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 pad_0f;
    /* 0x10 */ u8 mUnk_10;
    /* 0x11 */ u8 pad_11[0x2];
    /* 0x13 */ u8 mUnk_13;
    /* 0x14 */ u8 mUnk_14;
    /* 0x15 */ u8 mUnk_15;
    /* 0x16 */ u8 mUnk_16;
    /* 0x17 */ u8 mUnk_17;
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u16 mUnk_1a;
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d;
    /* 0x1e */ u8 mUnk_1e;
    /* 0x1f */ u8 pad_1f;
    /* 0x20 */ struct Unk02003260U *mUnk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ s32 mUnk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ Unk02003260Z mUnk_3c[4];
};

struct Unk02003260S {
    /* 0x00 */ s32 mUnk_00[8];
};

struct Unk02003260T {
    /* 0x00 */ s32 mUnk_00[12];
};

struct Unk02003260Q {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ Unk02003260S mUnk_08;
    /* 0x28 */ Unk02003260T mUnk_28;
};

struct Unk02003260R {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ Unk02003260T mUnk_0c;
};

class MapMgr;

struct Unk02003260E {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

struct Unk02003260D {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ u8 mUnk_02[2];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk02003260E mUnk_0c;
    /* 0x18 */ Vec3 mUnk_18;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s16 mUnk_28;
    /* 0x2a */ s16 mUnk_2a;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ Unk02003260E mUnk_30;
};

extern CharacterMgr *data_020f1884;
extern u16 data_020f1880;
extern MapMgr *data_020f44bc;
extern MissionState *gMissionState;
extern u8 data_020e4554[];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];
extern u8 data_020e48a8[];
extern const Unk020dc6ac data_020dc6ac[5];

s32 func_02003260(CharacterMgr *a, u32 b, Vec3 *c, s32 d);
s32 func_0200345c(CharacterMgr *a, u32 b);
s32 func_02003568(CharacterMgr *a, u32 b);
s32 func_02003674(CharacterMgr *a, u32 b, Vec3 *c);
Unk02003260A *func_02003758(CharacterMgr *a, s32 b);
s32 func_02003810(CharacterMgr *a, Unk02003260A *b);
Unk02003260B *func_02003878(CharacterMgr *a);
inline void *operator new(unsigned long a, CharacterMgr *b) {
    return func_02003878(b);
}
Unk02003260A *func_020038b0(CharacterMgr *a);
class UnkStruct_02053f40;
void func_020038c8(CharacterMgr *a, UnkStruct_02053f40 *b, s32 c);
void func_020039e0(CharacterMgr *a, Unk02003260A *b);
void func_02003a20(CharacterMgr *a, Unk02003260A *b);
void func_02003a4c(CharacterMgr *a, Unk02003260A *b);
void func_02003a78(void *a);
void func_02003c88(Unk02003260B *a);
void func_02003ca0(u32 *a);
Unk02003260A *func_02003ca8(Unk02003260A *a);
s32 func_02003ce0(Unk02003260A *a);
s32 func_02003d04(Unk02003260A *a, u32 b, s32 c);
void func_02003d4c(Unk02003260A *a, s32 b);
s32 func_02003e48(Unk02003260A *a);

// callees without a header yet
BOOL IsCharacterHandleValid(void *self);
Vec3 *GetCharacterHandlePosition(Unk02003260G *handle);
Vec3 *SubtractFromVec(Vec3 *vec, Vec3 *other);
void operator delete(void *a);
void SetColorFadeValue(struct ColorFade *fade, u32 color, u32 alpha);

#include "main/code_020077e0.h"
#include "main/code_02053a20.h"

#include "main/code_02048acc.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
