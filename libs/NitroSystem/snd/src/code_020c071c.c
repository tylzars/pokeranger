#include "code_020c071c.h"
#include "linked_list_ops.h"
#include "code_020bc154.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

extern NNSFndList sFreeCommandList;

LoadCommand *func_020c0768(NNSFndList *list) {
    u32 s;
    LoadCommand *c;

    s = OS_DisableInterrupts();
    c = NNS_FndGetNextListObject(list, 0);
    if (c != 0) {
        NNS_FndRemoveListObject(list, c);
        c->mPlayer->mCommandCount--;
    }
    OS_RestoreInterrupts(s);
    return c;
}

LoadCommand *func_020c071c(void) {
    u32 s;
    LoadCommand *c;

    s = OS_DisableInterrupts();
    c = NNS_FndGetNextListObject(&sFreeCommandList, 0);
    if (c != 0) {
        NNS_FndRemoveListObject(&sFreeCommandList, c);
    }
    OS_RestoreInterrupts(s);
    return c;
}
