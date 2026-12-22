#include "code_020d2d28.h"
#include "code_020d2df0.h"

// Writes the buffered bytes of a file and resets the buffer.
s32 FileFlushBuffer(FILE *file, u32 *written) {
    s32 result;
    s32 pending;

    pending = (s32) file->mBufferNext - (s32) file->mBuffer;
    if (pending != 0) {
        file->mBufferRemaining = pending;
        if (file->mNoNewlineConversion == 0) {
            ConvertNewlinesNop(file->mBuffer, &file->mBufferRemaining);
        }
        result =
            file->mWriteFunc(file->mWriteFuncFirstArg, file->mBuffer, &file->mBufferRemaining, file->mWriteFuncLastArg);
        if (written != 0) {
            *written = file->mBufferRemaining;
        }
        if (result != 0) {
            return result;
        }
        file->mPosition += file->mBufferRemaining;
    }
    FileResetBuffer(file);
    return 0;
}
