#pragma once

#include "types.h"
#include "main/code_02064648.h"
#include "ov011/code_020fb030.h"
#include "main/code_020b7ac8.h"

extern u8 data_ov011_020fb0a4[];
extern u8 data_ov011_020fb4c4[];
extern u16 data_ov011_020fb060[];

void func_ov011_020fabc4();

struct UnkStruct_020fb6e0 {
    UnkStruct_020fb6e0();
    ~UnkStruct_020fb6e0();

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

extern UnkStruct_020fb6e0 *data_ov011_020fb6e0;

class UnkStruct_020fada8 {
public:
    void func_ov011_020fada8(u32 a, u32 b, u32 c);
    void func_ov011_020facc4(s32 a, s32 b, s32 c);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

class UnkStruct_020fae20 : public UnkStruct_020fada8 {
public:
    UnkStruct_020fae20(s32 a, const char *b, s32 c, s32 d, const char *e, s32 f);
};

class UnkStruct_020faf74 : public UnkStruct_020fada8 {
public:
    UnkStruct_020faf74(s32 a, const u8 *b, s32 c, s32 d, const u16 *e, s32 f);
};

class UnkStruct_020fa8b4 : public UnkStruct_020fabdc {
public:
    UnkStruct_020fa8b4();
    virtual ~UnkStruct_020fa8b4();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 034 */ UnkStruct_020fb6e0 mUnk_034;
    /* 03c */ UnkStruct_020fae20 mUnk_03c;
    /* 050 */ UnkStruct_020fae20 mUnk_050;
    /* 064 */ UnkStruct_020fae20 mUnk_064;
    /* 078 */ UnkStruct_020fae20 mUnk_078;
    /* 08c */ UnkStruct_020faf74 mUnk_08c;
    /* 0a0 */ UnkStruct_020fae20 mUnk_0a0;
    /* 0b4 */ UnkStruct_02064648 mUnk_0b4;
    /* 0bc */ UnkStruct_02029434 mUnk_0bc;
    /* 10c */ UnkStruct_02029434 mUnk_10c;
    /* 15c */ u32 mUnk_15c;
    /* 160 */ UnkStruct_020b7ac8 mUnk_160;
    /* 170 */ u8 mUnk_170;
};
