#pragma once

#include "main/code_020b27dc.h"
#include "types.h"
#include "main/code_0206fd84.h"
#include "main/code_0201dba4.h"
#include "main/code_020b1064.h"

class TextureVramMgr;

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
    Unk020011fc();
    ~Unk020011fc();

    /* 00000 */ Unk020f500c *mUnk_00;
    /* 00004 */ HSN::Controller mUnk_04;
    /* 0000c */ UnkStruct_020f1878 mUnk_0c;
    /* 000cc */ ModeMgr mUnk_cc;
    /* 146d8 */ void *mUnk_146d8;
    /* 146dc */ void (*mUnk_146dc)();
    /* 146e0 */ void *mUnk_146e0;
    /* 146e4 */ u32 mUnk_146e4;
    /* 146e8 */ u32 mUnk_146e8;
};

extern "C" void StopDmaSendPxiThenWaitForReset(u32 a);
extern "C" void VBlankIntrWait();
void func_020011fc();

extern TextureVramMgr *gTextureVramMgr;
extern Unk020f500c *data_020f500c;

class Unk02000b88C {
public:
    Unk02000b88C();
};

class UnkStruct_02001184 : public Unk02000b88C {
public:
    UnkStruct_02001184();
    virtual ~UnkStruct_02001184();
    virtual void func_v2();
};

class GameMainLoop : public UnkStruct_02001184 {
public:
    GameMainLoop();
    virtual ~GameMainLoop();
};
