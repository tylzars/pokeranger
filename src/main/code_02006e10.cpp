#include "main/code_02006e10.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"

#pragma thumb off

inline Billboard::Billboard(ObjDescEntry *data) {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
    SetBillboardDataAndRestart(*this, data);
}

Billboard *CreateBillboard(BillboardPool *pool, ObjDescEntry *data) {
    Billboard *billboard = AllocBillboard(pool);
    if (billboard != NULL) {
        new (billboard) Billboard(data);
        return billboard;
    }
    return NULL;
}
