#pragma once

#include "types.h"

struct Unk020fce18 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

extern Unk020fce18 data_ov014_020fce18[];
extern char data_ov014_020fd17c[];
extern char data_ov014_020fd19c[];
extern char data_ov014_020fd1b4[];
extern char data_ov014_020fd1c4[];
extern char data_ov014_020fd1e4[];
extern char data_ov014_020fd1f4[];
extern char data_ov014_020fd214[];

extern const char *data_ov014_020fce8c[];

#include "main/code_0208cca4.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02096af4.h"
#include "main/code_02097f74.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"

struct Unk0202ba08B;
class CursorObjBase;

extern char data_ov014_020fd234[];
extern char data_ov014_020fd254[];
extern char data_ov014_020fd26c[];
extern char data_ov014_020fd28c[];
extern char data_ov014_020fd2a4[];
extern char data_ov014_020fd2c4[];
extern char data_ov014_020fd2dc[];
extern char data_ov014_020fd2f4[];
extern char data_ov014_020fd304[];
extern char data_ov014_020fd320[];

void func_ov014_020fcd8c();

struct Unk020fc498B {
    /* 00 */ signed char mUnk_00;
    /* 01 */ signed char mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

class ModeDictionaryInit : public Mode {
public:
    ModeDictionaryInit();
    virtual ~ModeDictionaryInit();
};

class ModeDictionary : public ModeDictionaryInit {
public:
    ModeDictionary();
    virtual ~ModeDictionary();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    void func_ov014_020fbf08(u32 a);
    UnkStruct_0201e8d0B *func_ov014_020fa744(s32 a, s32 b);
    void func_ov014_020fa3a0(signed char a);
    s32 func_ov014_020faf70(s32 a, s32 b);
    s32 func_ov014_020fafd8(s32 a, s32 b);
    void func_ov014_020fb038(s32 a, u16 *b);
    void func_ov014_020fb344(u16 *a);
    void func_ov014_020fbf08(signed char a);
    void func_ov014_020fc03c();
    UnkStruct_0201e8d0B *func_ov014_020fa3c0();
    UnkStruct_0201e8d0B *func_ov014_020fa50c();
    UnkStruct_0201e8d0B *func_ov014_020fa628();
    void func_ov014_020fb1d8();
    void func_ov014_020fb494(u16 *a);
    void func_ov014_020fb7fc();
    void func_ov014_020fb964();
    void func_ov014_020fbb28();
    void func_ov014_020fbfe0();
    void func_ov014_020fc080();
    void func_ov014_020fc294();
    void func_ov014_020fc398();

    /* 0034 */ UnkStruct_02064648 mUnk_34;
    /* 003c */ BgMgr mUnk_3c;
    /* 008c */ UnkStruct_020b7ac8 mUnk_8c;
    /* 009c */ u32 mUnk_9c;
    /* 00a0 */ u8 pad_00a0[0x207c];
    /* 211c */ u32 mUnk_211c;
    /* 2120 */ u8 pad_2120[0xfc];
    /* 221c */ u32 mUnk_221c[0x170];
    /* 27dc */ u8 pad_27dc[0x1cc0];
    /* 449c */ Unk02096248 mUnk_449c;
    /* 44c0 */ UnkStruct_02096d18 mUnk_44c0;
    /* 7aa4 */ UnkStruct_02097f74 mUnk_7aa4;
    /* 7ad4 */ u8 mUnk_7ad4[0x800];
    /* 82d4 */ u8 mUnk_82d4[0x800];
    /* 8ad4 */ u8 mUnk_8ad4[0x800];
    /* 92d4 */ u8 mUnk_92d4;
    /* 92d5 */ u8 pad_92d5[0x7ff];
    /* 9ad4 */ void *mUnk_9ad4;
    /* 9ad8 */ void *mUnk_9ad8;
    /* 9adc */ void *mUnk_9adc;
    /* 9ae0 */ void *mUnk_9ae0;
    /* 9ae4 */ void *mUnk_9ae4;
    /* 9ae8 */ Bg mUnk_9ae8;
    /* 9b10 */ Bg mUnk_9b10;
    /* 9b38 */ Bg mUnk_9b38;
    /* 9b60 */ Bg mUnk_9b60;
    /* 9b88 */ Unk0202ba08B *mUnk_9b88;
    /* 9b8c */ Unk0202ba08B *mUnk_9b8c;
    /* 9b90 */ void *mUnk_9b90;
    /* 9b94 */ void *mUnk_9b94;
    /* 9b98 */ void *mUnk_9b98;
    /* 9b9c */ void *mUnk_9b9c;
    /* 9ba0 */ void *mUnk_9ba0;
    /* 9ba4 */ u8 *mUnk_9ba4;
    /* 9ba8 */ u8 *mUnk_9ba8;
    /* 9bac */ u8 *mUnk_9bac;
    /* 9bb0 */ u8 *mUnk_9bb0;
    /* 9bb4 */ u8 *mUnk_9bb4;
    /* 9bb8 */ CursorObjBase *mUnk_9bb8[6];
    /* 9bd0 */ Obj *mUnk_9bd0[6];
    /* 9be8 */ CursorObjBase *mUnk_9be8;
    /* 9bec */ Obj *mUnk_9bec;
    /* 9bf0 */ Obj *mUnk_9bf0;
    /* 9bf4 */ DictionaryScrollBarCtrl mUnk_9bf4;
    /* 9c28 */ void *mUnk_9c28;
    /* 9c2c */ Unk020fc498B *mUnk_9c2c;
    /* 9c30 */ u8 mUnk_9c30[0x50];
    /* 9c80 */ u8 mUnk_9c80;
    /* 9c81 */ u8 pad_9c81[0x3];
    /* 9c84 */ s32 mUnk_9c84;
    /* 9c88 */ s16 mUnk_9c88;
    /* 9c8a */ u8 mUnk_9c8a;
    /* 9c8b */ u8 pad_9c8b[0x1];
    /* 9c8c */ s32 mUnk_9c8c;
    /* 9c90 */ u8 mUnk_9c90;
    /* 9c91 */ u8 mUnk_9c91;
};

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

inline ModeDictionaryInit::~ModeDictionaryInit() {}
