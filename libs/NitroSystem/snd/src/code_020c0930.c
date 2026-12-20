#include "code_020c0930.h"
#include "code_020c08a8.h"
#include "code_020c0d4c.h"
#include "code_020bf8c4.h"
#include "code_020c0380.h"

extern NNSFndList data_020f630c;

void func_020c0930(NNSSndStrmPlayer *player) {
    if (!player->mActiveFlag) {
        return;
    }
    func_020c08a8(player);
    player->mUnk_160(player);
    RemoveCommandByPlayer(&data_020f630c, player);
    if (data_020f5ab0 != 0) {
        RemoveCommandByPlayer((NNSFndList *) ((u8 *) data_020f5ab0 + 0x4ac), player);
    }
    func_020c0d4c(player);
}
