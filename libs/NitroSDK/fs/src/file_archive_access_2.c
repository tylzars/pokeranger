#include "file_archive_access_2.h"
#include "code_020caef8.h"
#include "callees_020ca000.h"
#include "code_020cb898.h"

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
