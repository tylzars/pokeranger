#include "code_020bf9d8.h"

u32 CloseFileStrm(NNSSndStrmPlayer *a) {
    return FS_CloseFile(&a->mFile);
}
