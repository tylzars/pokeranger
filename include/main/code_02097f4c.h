#pragma once

#include "types.h"

#define MESSAGE_TAG_BEGIN 2
#define MESSAGE_TAG_END 3
#define MESSAGE_TAG_NAME 0x101
#define MESSAGE_TAG_POKEMON_1 0x201
#define MESSAGE_TAG_POKEMON_2 0x301
#define MESSAGE_TAG_POKEMON_3 0x401
#define MESSAGE_TAG_POKEMON_ARG 0x702
#define MESSAGE_TAG_YAKUMONO_1 0x501
#define MESSAGE_TAG_YAKUMONO_2 0x601
#define MESSAGE_TAG_NUMBER_1 0x801
#define MESSAGE_TAG_NUMBER_2 0x901
#define MESSAGE_TAG_MAP_NAME 0xff28
#define MESSAGE_TAG_SCENARIO_NAME 0xff29
#define MESSAGE_TAG_TEXT_1 0xff2a
#define MESSAGE_TAG_TEXT_2 0xff2b
#define MESSAGE_IF_END 0xff20
#define MESSAGE_IF_EQUAL 0xff21
#define MESSAGE_IF_LESS 0xff22
#define MESSAGE_IF_LESS_OR_EQUAL 0xff23
#define MESSAGE_IF_GREATER 0xff24
#define MESSAGE_IF_GREATER_OR_EQUAL 0xff25
#define MESSAGE_IF_NOT_EQUAL 0xff26
#define MESSAGE_IF_VARIABLE 0xff27
#define TEXT_ID_POKEMON_NAME 0x01f70000
#define TEXT_ID_YAKUMONO_NAME 0x01f50000
#define TEXT_ID_POKEMON_BUNRUI 0x01f80000
#define TEXT_ID_MAP_NAME 0x01f90000
#define TEXT_ID_SCENARIO_NAME 0x01f60000
struct Unk02097f4c {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
};

void CopyMessageArgs(Unk02097f4c *source, Unk02097f4c *dest);

class UnkStruct_02097f74 : public Unk02097f4c {
public:
    UnkStruct_02097f74();
    ~UnkStruct_02097f74();

    /* 2c */ u16 *mUnk_2c;
};

struct TextKindRow {
    /* 00 */ s32 mHasTags;
    /* 04 */ u32 mFileId;
    /* 08 */ u32 mShift;
};

struct TextFileRow {
    /* 00 */ u32 mFileId;
    /* 04 */ const char *mPath;
};

u16 *func_02097f74(UnkStruct_02097f74 *mgr, s32 kind, u32 index);
u16 *func_02097fc4(UnkStruct_02097f74 *mgr, u32 pokemonId, u8 variant);
u16 *func_02098000(UnkStruct_02097f74 *mgr, u32 pokemonId, u8 variant);

void SkipMessageBranch(void *args, u16 **source);
void CopyMessageBranch(void *args, u16 **dest, u16 **source);

BOOL TestMessageCondition(void *args, s32 code, s32 value, s32 operand, s32 compare);

u16 *ResolveMessageConditions(void *args, u16 *dest, u16 *source, ...);

struct Unk02097f4c;
class UnkStruct_02097f74;

struct Unk020982c0B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[1];
};

struct Unk020982c0C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[400];
};

u32 func_020982c0(Unk02097f4c *args, u32 textId, u16 *dest);
u16 *func_02098350(UnkStruct_02097f74 *mgr, Unk020982c0B *file, s32 index);
u32 ReadMessageText(Unk02097f4c *args, u32 textId, u16 *dest);
u16 *ExpandMessageTags(Unk02097f4c *args, u16 *source, u16 *dest);

s32 GetMessageCodeLength(void *args, s32 code);

u16 *AppendText(void *args, u16 *dest, u16 *source);

u16 *CopyText(void *args, u16 *dest, u16 *source);

struct Unk02097f4c;

void ResetModeMessageArgs(Unk02097f4c *args);

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        ResetModeMessageArgs(this);
    }
};

void func_02098950(Unk02097f4c *args);
void CopyAsciiText(u16 *dest, char *source);
const char *GetTextFilePath(u32 textId);
void FixNameCase(u16 *name);
