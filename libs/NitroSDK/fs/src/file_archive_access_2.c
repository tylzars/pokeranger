#include "file_archive_access_2.h"
#include "code_020caef8.h"
#include "callees_020ca000.h"
#include "code_020cb898.h"

FSArchive *FS_FindArchive(const u8 *name, s32 nameLen) {
    OSIntrMode enabled;
    u32 packedName;
    FSArchive *arc;

    packedName = FSi_GetPackedName(name, nameLen);
    enabled = OS_DisableInterrupts();
    arc = arc_list;
    while (arc != 0 && arc->mName != packedName) {
        arc = arc->mNext;
    }
    OS_RestoreInterrupts(enabled);
    return arc;
}
