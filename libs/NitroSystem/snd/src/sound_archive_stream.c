#include "sound_archive_stream.h"

extern NNSFndList sFreeCommandList;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void NNS_FndAppendListObject(NNSFndList *list, void *object);

void FreeCommandBuffer(LoadCommand *command) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}
