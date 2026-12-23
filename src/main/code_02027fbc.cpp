#include "main/code_02027fbc.h"
#include "main/code_02007048.h"
#include "main/code_0200568c.h"
#include "main/code_020b62ac.h"

#pragma thumb off

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}

Billboard *DeleteLineBillboard(Billboard *billboard) {
    *(void **) billboard = data_020e6338;
    billboard->Billboard::~Billboard();
    ::operator delete(billboard);
    return billboard;
}
