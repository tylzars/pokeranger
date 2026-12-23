#pragma once

#include "types.h"
#include "main/code_02000f90.h"
#include "code_020c6950.h"
#include "code_020cf470.h"

#pragma push
#pragma thumb off

struct Unk020f4fd0;

extern Unk020f4fd0 *data_020f4fd0;

struct Unk02000b88B;
struct CallQueue;
class TextureVramMgr;
class FileSystem;
class Microphone;

extern "C" {
u32 OS_GetLockID();
}

extern CallQueue *gCallQueue;

void func_020b0dc0();
void func_020b0e14();
void *func_020b0e4c(s32 a, s32 b, ...);

inline void *operator new(unsigned long a, s32 b) {
    return func_020b0e4c(a, b);
}
void func_020b0e6c(Unk020b0e6cB *a, s32 b, void *c, ...);
void *func_020b0e98(Unk020b0e6cB *a, s32 b, s32 c, ...);
u32 *func_020b0ef0(Unk020b0e6cB *a, u32 b, ...);
u32 *func_020b0f08(Unk020b0e6cB *a, u32 b, OSArenaId c, ...);
s32 func_020b0f78(void *a, OSArenaId b, u32 c, ...);
void func_020b0fa4(Unk020b0e6cB *a, u32 b, ...);
void func_020b1018(void *a, Unk020b0e6cB *b, OSArenaId c, u32 d, ...);
void func_020b104c(void *a);

namespace HSN {

class ControllerStd;

class InitializeStd : public Initialize {
public:
    InitializeStd();
    InitializeStd(Unk02000b88B *a);
    virtual ~InitializeStd();
    virtual void func_02000fe0();
    void func_020b0c68();

    /* 38 */ TextureVramMgr *mUnk_38;
    /* 3c */ ControllerStd *mUnk_3c;
    /* 40 */ FileSystem *mUnk_40;
    /* 44 */ CallQueue *mUnk_44;
    /* 48 */ u8 pad_48[0x4];
    /* 4c */ Microphone *mUnk_4c;
};

} // namespace HSN

#pragma pop
