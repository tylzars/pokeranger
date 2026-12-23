#include "main/code_02006fb8.h"
#include "main/code_02007048.h"

#pragma thumb off

TextureVram *GetBillboardTexture(Billboard &billboard) {
    return &billboard.mTexture;
}
