#pragma once

#include "types.h"

class MessageTextReader {
public:
    MessageTextReader(s32 bufferSize);
    ~MessageTextReader();

    /* 000 */ u8 pad_000[0x40];
    /* 040 */ u8 *mTextBuffer;
    /* 044 */ s32 mUnk_044;
    /* 048 */ u8 pad_048[0x10];
    /* 058 */ s32 mUnk_058;
    /* 05c */ s32 mUnk_05c;
    /* 060 */ s32 mUnk_060;
    /* 064 */ s32 mUnk_064;
    /* 068 */ s32 mUnk_068;
    /* 06c */ s32 mUnk_06c;
    /* 070 */ s32 mUnk_070;
};

class MessageTextReader;

u8 *ReadBufferedMessageText(MessageTextReader *reader, s32 textId, s32 fileId);
