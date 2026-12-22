#pragma once

#include "types.h"
#include "main/code_02096248.h"

struct Unk02101820B {
    Unk02101820B *func_ov000_02100ebc(s32 a, void *b, s32 c, s32 d, void *e, s32 f);
    Unk02101820B *func_ov000_02100d68(s32 a, const char *b, s32 c, s32 d, const char *e, s32 f);
    void func_ov000_02100c84(s32 b, s32 c, s32 d);
    void func_ov000_02100b68(s32 b, s32 c, s32 d, s32 e);

    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fdb7cB {
    Unk020fdb7cB();
    ~Unk020fdb7cB();
    void func_ov000_021005d0(s32 b);
    void func_ov000_02100500(s32 b, s32 c, s32 d, s32 e, s32 f);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02101820B mUnk_08;
    /* 1c */ Unk02101820B mUnk_1c;
};

extern u8 data_ov000_02101008[];
extern u8 data_ov000_02100fc4[];
extern Unk020fdb7cB *data_ov000_02101ec4;

#include "registers.h"
#include "main/code_02003260.h"

enum Unk020ffee4 { Unk020ffee4_0, Unk020ffee4_1, Unk020ffee4_2 };

static inline void func_ov000_020fdf3c_inline(Unk020ffee4 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000))) | (e << 16) | 0x20000000;
}

class UnkStruct_02101820 {
public:
    UnkStruct_02101820();
    virtual void func_v0(u32 a) = 0;
    void func_ov000_0210021c(s32 b);

    /* 04 */ Unk02101820B mUnk_04;
    /* 18 */ Unk02101820B mUnk_18;
    /* 2c */ Unk02101820B mUnk_2c;
    /* 40 */ Unk02101820B mUnk_40;
    /* 54 */ Unk02101820B mUnk_54;
    /* 68 */ Unk02101820B mUnk_68;
};

class UnkStruct_021017fc : public UnkStruct_02101820 {
public:
    UnkStruct_021017fc();
    virtual void func_v0(u32 b);
    void func_ov000_020ffcfc(s32 b, s16 c, s16 d);
    void func_ov000_020ffbf4(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
    /* f4 */ Unk02101820B mUnk_f4;
};

class UnkStruct_02101814 : public UnkStruct_02101820 {
public:
    UnkStruct_02101814();
    virtual void func_v0(u32 b);
    void func_ov000_020ff448(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void func_ov000_020ff5d8(s32 a, s32 b, s32 c, s32 d);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
};

class UnkStruct_021017f0 : public UnkStruct_02101820 {
public:
    UnkStruct_021017f0();
    virtual void func_v0(u32 a);
    void func_ov000_020fde14(s16 a, s16 b, s32 c, s16 d, s32 e, u8 f);
    void func_ov000_020fdf3c(s16 a, s16 b, s32 c, s32 d);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
    /* f4 */ Unk02101820B mUnk_f4;
    /* 108 */ Unk02101820B mUnk_108;
    /* 11c */ Unk02101820B mUnk_11c;
    /* 130 */ Unk02101820B mUnk_130;
    /* 144 */ Unk02101820B mUnk_144;
    /* 158 */ Unk02101820B mUnk_158;
    /* 16c */ Unk02101820B mUnk_16c;
    /* 180 */ Unk02101820B mUnk_180;
    /* 194 */ Unk02101820B mUnk_194;
};

inline Unk020fdb7cB::Unk020fdb7cB() : mUnk_00(0), mUnk_04(0) {
    data_ov000_02101ec4 = this;
    mUnk_08.func_ov000_02100d68(1, "/title/pokemonD_t.dat", 0x80, 0x80, "/title/pokemonD_p.dat", 0x40);
    mUnk_1c.func_ov000_02100d68(1, "/title/starC_t.dat", 0x20, 0x20, "/title/starC_p.dat", 0x40);
}

inline Unk020fdb7cB::~Unk020fdb7cB() {
    data_ov000_02101ec4 = 0;
}

inline UnkStruct_02101820::UnkStruct_02101820() {
    mUnk_04.func_ov000_02100d68(1, "/title/ranger_logo_final_t.dat", 0xc4, 0x66, "/title/ranger_logo_final_p.dat",
                                0x200);
    mUnk_18.func_ov000_02100d68(1, "/title/ranger_logo_final_back_t.dat", 0xb5, 0x73,
                                "/title/ranger_logo_final_back_p.dat", 0x200);
    mUnk_2c.func_ov000_02100d68(1, "/title/title_main_back_t.dat", 0x82, 0x5a, "/title/title_main_back_p.dat", 0x40);
    mUnk_40.func_ov000_02100d68(6, "/title/title_main_star_t.dat", 0xfd, 0x32, "/title/title_main_star_p.dat", 0x40);
    mUnk_54.func_ov000_02100ebc(6, data_ov000_02101008, 0x10, 8, data_ov000_02100fc4, 0x10);
    mUnk_68.func_ov000_02100d68(3, "/title/copyright_t.dat", 0x100, 0x20, "/title/copyright_p.dat", 0x20);
}

inline UnkStruct_021017fc::UnkStruct_021017fc() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonA_t.dat", 0x100, 0xc0, "/title/pokemonA_p.dat", 0x200);
    mUnk_90.func_ov000_02100d68(1, "/title/cloudA_t.dat", 0x6c, 0x2f, "/title/cloudA_p.dat", 0x40);
    mUnk_a4.func_ov000_02100d68(1, "/title/cloudB_t.dat", 0x6c, 0x2f, "/title/cloudB_p.dat", 0x40);
    mUnk_b8.func_ov000_02100d68(1, "/title/cloudC_t.dat", 0x6c, 0x2f, "/title/cloudC_p.dat", 0x40);
    mUnk_cc.func_ov000_02100d68(1, "/title/starA_t.dat", 0x12, 0x17, "/title/starA_p.dat", 0x40);
    mUnk_e0.func_ov000_02100d68(1, "/title/starB_t.dat", 6, 7, "/title/starB_p.dat", 0x40);
    mUnk_f4.func_ov000_02100d68(1, "/title/onidrill1_t.dat", 0x24, 0xb4, "/title/onidrill1_p.dat", 0x40);
}

inline UnkStruct_02101814::UnkStruct_02101814() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonB_t.dat", 256, 192, "/title/pokemonB_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/light_t.dat", 128, 150, "/title/light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(1, "/title/bubble_t.dat", 32, 32, "/title/bubble_p.dat", 64);
    mUnk_b8.func_ov000_02100d68(1, "/title/fish_t.dat", 32, 16, "/title/fish_p.dat", 64);
    mUnk_cc.func_ov000_02100d68(1, "/title/lovecass_t.dat", 16, 16, "/title/lovecass_p.dat", 64);
    mUnk_e0.func_ov000_02100d68(1, "/title/mantain_t.dat", 32, 16, "/title/mantain_p.dat", 64);
}

inline UnkStruct_021017f0::UnkStruct_021017f0() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonC_t.dat", 256, 192, "/title/pokemonC_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/sun_light_t.dat", 217, 160, "/title/sun_light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(3, "/title/treeA_00_t.dat", 100, 116, "/title/treeA_00_p.dat", 32);
    mUnk_b8.func_ov000_02100d68(3, "/title/treeA_01_t.dat", 108, 141, "/title/treeA_01_p.dat", 32);
    mUnk_cc.func_ov000_02100d68(3, "/title/treeB_00_t.dat", 256, 118, "/title/treeB_00_p.dat", 32);
    mUnk_e0.func_ov000_02100d68(3, "/title/treeC_00_t.dat", 57, 110, "/title/treeC_00_p.dat", 32);
    mUnk_f4.func_ov000_02100d68(3, "/title/treeC_01_t.dat", 72, 119, "/title/treeC_01_p.dat", 32);
    mUnk_108.func_ov000_02100d68(3, "/title/treeD_00_t.dat", 155, 78, "/title/treeD_00_p.dat", 32);
    mUnk_11c.func_ov000_02100d68(3, "/title/treeE_00_t.dat", 55, 31, "/title/treeE_00_p.dat", 32);
    mUnk_130.func_ov000_02100d68(3, "/title/treeE_01_t.dat", 45, 36, "/title/treeE_01_p.dat", 32);
    mUnk_144.func_ov000_02100d68(3, "/title/treeE_02_t.dat", 80, 50, "/title/treeE_02_p.dat", 32);
    mUnk_158.func_ov000_02100d68(3, "/title/treeE_03_t.dat", 74, 44, "/title/treeE_03_p.dat", 32);
    mUnk_16c.func_ov000_02100d68(3, "/title/leaf_00_t.dat", 25, 22, "/title/leaf_00_p.dat", 32);
    mUnk_180.func_ov000_02100d68(1, "/title/onidrill2_t.dat", 32, 32, "/title/onidrill2_p.dat", 64);
    mUnk_194.func_ov000_02100d68(1, "/title/manky_t.dat", 35, 189, "/title/manky_p.dat", 64);
}

void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h);

extern s32 data_ov000_02101788;
extern s32 data_ov000_021017a4;

struct Unk020fdb7cB;
struct Unk02101820B;

extern s32 data_ov000_02101790;
extern s32 data_ov000_02101794;
extern s32 data_ov000_02101798;
extern s32 data_ov000_0210179c;
extern s32 data_ov000_021017a0;

void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i);
void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e);
void func_ov000_020ffb78(s32 a, s16 b, s16 c);

struct Unk02101820B;

extern "C" s32 _s32_div_f(s32 a, s32 b);
s16 func_ov000_02100f84(s32 a);
s16 func_ov000_02100f6c(s32 a);
s32 func_ov000_02100fa0(s32 a);
