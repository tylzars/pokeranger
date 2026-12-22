#include "main/code_020b60f8.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "code_020c52ec.h"
#include "code_020c833c.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020b60f8(Unk020b60f8 *handle, Unk020b5504B *ref, s32 format, s32 texels, u32 size, Unk020b60f8B *pieces,
                   s32 indexSize) {
    u32 address = ref->mUnk_04->mUnk_00;
    if (!(handle->mUnk_00 & 0x10)) {
        func_020b6750(data_020f5008, 0x84);
        if (format == TEXTURE_FORMAT_TWO_PART) {
            func_020b6674(data_020f5008, 0x85, texels, address, size);
            func_020b6674(data_020f5008, 0x85, (s32) pieces, (address >> 1) + 0x20000, indexSize);
        } else if (pieces != NULL) {
            do {
                func_020b6674(data_020f5008, 0x85, pieces->mUnk_00, address + pieces->mUnk_06, pieces->mUnk_04);
                if (pieces->mUnk_04 + pieces->mUnk_06 >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            func_020b6674(data_020f5008, 0x85, texels, address, size);
        }
        func_020b6750(data_020f5008, 0x86);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTex();
        if (format == TEXTURE_FORMAT_TWO_PART) {
            GX_LoadTex((const void *) texels, address, size);
            GX_LoadTex(pieces, (address >> 1) + 0x20000, indexSize);
        } else if (pieces != NULL) {
            do {
                GX_LoadTex((const void *) pieces->mUnk_00, address + pieces->mUnk_06, pieces->mUnk_04);
                if (pieces->mUnk_04 + pieces->mUnk_06 >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            GX_LoadTex((const void *) texels, address, size);
        }
        GX_EndLoadTex();
        handle->mUnk_00 |= 4;
    }
}
