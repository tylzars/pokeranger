#include "main/code_020b7ac8.h"
#include "main/code_020b7ca4.h"
#include "main/code_020b7cb8.h"
#include "main/code_02001184.h"

#pragma thumb on
#pragma optimization_level 0

UnkStruct_020b7ac8::UnkStruct_020b7ac8() : mUnk_04(0), mUnk_08(-1) {
    InitSoundHandle((s32) data_020f500c, &mUnk_0c);
}

UnkStruct_020b7ac8::~UnkStruct_020b7ac8() {
    ReleaseSoundHandle((s32) data_020f500c, &mUnk_0c);
}
