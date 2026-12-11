#include "file_archive_access_2.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
u32 FSi_GetPackedName(const u8 *name, s32 nameLen);
extern FSArchive *arc_list;

FSArchive *FS_FindArchive(const u8 *name, s32 nameLen) {
    OSIntrMode e;
    u32 g;
    FSArchive *f;

    g = FSi_GetPackedName(name, nameLen);
    e = OS_DisableInterrupts();
    f = arc_list;
    while (f != 0 && f->mName != g) {
        f = f->mNext;
    }
    OS_RestoreInterrupts(e);
    return f;
}
