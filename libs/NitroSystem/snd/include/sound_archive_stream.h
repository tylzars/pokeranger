#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "linked_list_ops.h"

// A command in a stream thread's mCommandList or in sFreeCommandList: its link and mPlayer, the stream player it
// belongs to.
typedef struct LoadCommand {
    /* 00 */ u8 mLink[8];
    /* 08 */ struct NNSSndStrmPlayer *mPlayer;
} LoadCommand;

#ifdef __cplusplus
extern "C" {
#endif

void FreeCommandBuffer(LoadCommand *command);

#ifdef __cplusplus
}
#endif
