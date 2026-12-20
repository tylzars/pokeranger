#include "code_020d2d28.h"

void func_020d2df0(u8 *a, u32 *b);

s32 func_020d2d28(FILE *a, u32 *b) {
    s32 r;
    s32 n;

    n = (s32) a->mBufferNext - (s32) a->mBuffer;
    if (n != 0) {
        a->mBufferRemaining = n;
        if (a->mNoNewlineConversion == 0) {
            func_020d2df0(a->mBuffer, &a->mBufferRemaining);
        }
        r = a->mWriteFunc(a->mWriteFuncFirstArg, a->mBuffer, &a->mBufferRemaining, a->mWriteFuncLastArg);
        if (b != 0) {
            *b = a->mBufferRemaining;
        }
        if (r != 0) {
            return r;
        }
        a->mPosition += a->mBufferRemaining;
    }
    FileResetBuffer(a);
    return 0;
}
