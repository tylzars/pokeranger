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
// Rows of gTextKindTable: the file a text is read from.
#define TEXT_KIND_YAKUMONO_NAME 0x1
#define TEXT_KIND_YAKUMONO_TEXT 0x2
#define TEXT_KIND_MAP_NAME 0x5
#define TEXT_KIND_MAP_TEXT 0x6
#define TEXT_KIND_SCENARIO_NAME 0x7
#define TEXT_KIND_SCENARIO_TEXT 0x8
#define TEXT_KIND_NPC_NAME 0x9
#define TEXT_KIND_TRIAL_NAME 0xc
#define TEXT_KIND_TRIAL_RANKNAME 0xd
#define TEXT_KIND_TRIAL_TYPENAME 0xe
#define TEXT_KIND_TRIAL_TEXT 0xf
#define TEXT_KIND_COMMU 0x11
#define TEXT_KIND_DICTIONARY 0x12
#define TEXT_KIND_RECORD 0x13
#define TEXT_KIND_POKEWAZA 0x14
#define TEXT_KIND_NAMESELECT 0x15
#define TEXT_KIND_MENU 0x16
#define MSG_CODE_END 0
#define MSG_CODE_HIGHLIGHT_ON 4
#define MSG_CODE_HIGHLIGHT_OFF 5
#define MSG_CODE_PAUSE 6
#define MSG_CODE_CHAR_FRAMES 7
#define MSG_CODE_SOUND 11
#define MSG_CODE_STOP 24
#define MSG_CODE_COLORS_FF01 0xff01
#define MSG_CODE_COLORS_FF02 0xff02
#define MSG_CODE_COLORS_FF03 0xff03
#define MSG_CODE_COLORS_FF04 0xff04
#define MSG_CODE_TEXT_COLORS 0xff05
#define MSG_CODE_HIGHLIGHT_FF06 0xff06
#define MSG_CODE_HIGHLIGHT_FF07 0xff07
#define MSG_CODE_SOUND_FF08 0xff08
#define MSG_CODE_DEFAULT_CHAR_FRAMES 0xff0b
#define MSG_CODE_ICON 0xff0c
#define MSG_CODE_STREAM_SOUND 0xff0d
#define MSG_CODE_STYLE 0xff10
#define MSG_CODE_BLINK 0xfff0
#define MSG_CODE_SAVE_PEN 0xfff1
#define MSG_CODE_RESTORE_PEN 0xfff2
#define MSG_CODE_BLINK_END 0xfff3
#define MSG_CODE_DICTIONARY_ENTRY 0xfff4
#define MSG_CODE_SET_VARIABLE 0xfff5
struct MessageArgs {
    /* 0x00 */ u8 mNoZeroPad;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ s32 mDigitCount;
    /* 0x08 */ u16 mSpeciesNo1;
    /* 0x0a */ u16 mSpeciesNo2;
    /* 0x0c */ u16 mSpeciesNo3;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ u32 mYakumonoId1;
    /* 0x14 */ u32 mYakumonoId2;
    /* 0x18 */ u32 mNumber1;
    /* 0x1c */ u32 mNumber2;
    /* 0x20 */ u16 *mText1;
    /* 0x24 */ u16 *mText2;
    /* 0x28 */ u16 mLength;

    u16 *CopyText(u16 *dest, u16 *source);
    u16 *AppendText(u16 *dest, u16 *source);
    s32 GetMessageCodeLength(s32 code);
    u16 *ResolveMessageConditions(u16 *dest, u16 *source, ...);
    BOOL TestMessageCondition(s32 code, s32 value, s32 operand, s32 compare);
    void CopyMessageBranch(u16 **dest, u16 **source);
    void SkipMessageBranch(u16 **source);
};

void CopyMessageArgs(MessageArgs *source, MessageArgs *dest);

class MessageTextMgr : public MessageArgs {
public:
    MessageTextMgr();
    ~MessageTextMgr();

    /* 2c */ u16 *mTextBuffer;
};

struct TextKindRow {
    /* 00 */ BOOL mHasTags;
    /* 04 */ u32 mFileId;
    /* 08 */ u32 mShift;
};

struct TextFileRow {
    /* 00 */ u32 mFileId;
    /* 04 */ const char *mPath;
};

u16 *GetKindText(MessageTextMgr *mgr, s32 kind, u32 index);
u16 *GetPokemonBunrui(MessageTextMgr *mgr, u32 speciesNo, u8 variant);
u16 *GetPokemonName(MessageTextMgr *mgr, u32 speciesNo, u8 variant);

struct MessageArgs;
class MessageTextMgr;

struct TextFile {
    /* 0x00 */ s32 mTableSize;
    /* 0x04 */ u16 mOffsets[1];
};

struct TextFileBuffer {
    /* 0x00 */ s32 mTableSize;
    /* 0x04 */ u16 mOffsets[400];
};

u32 LoadMessageText(MessageArgs *args, u32 textId, u16 *dest);
u16 *GetTextFileEntry(MessageTextMgr *mgr, TextFile *file, s32 index);
u32 ReadMessageText(MessageArgs *args, u32 textId, u16 *dest);
u16 *ExpandMessageTags(MessageArgs *args, u16 *source, u16 *dest);

void ResetModeMessageArgs(MessageArgs *args);

struct ModeMessageArgs : public MessageArgs {
    ModeMessageArgs() {
        ResetModeMessageArgs(this);
    }
};

void ResetMessageArgs(MessageArgs *args);
void CopyAsciiText(u16 *dest, char *source);
const char *GetTextFilePath(u32 textId);
void FixNameCase(u16 *name);

class MessageString {
public:
    MessageString() {
        ResetMessageArgs(&mArgs);
    }

    /* 00 */ MessageArgs mArgs;
};
