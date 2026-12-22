#include "main/code_02006e10.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"

#pragma thumb off

inline Billboard::Billboard(Unk02007048B *data) {
    func_020b6494(&mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
    func_020070c8(this, data);
}

Billboard *func_02006e10(Unk02006e80 *pool, Unk02007048B *data) {
    Billboard *billboard = func_02006e80(pool);
    if (billboard != NULL) {
        new (billboard) Billboard(data);
        return billboard;
    }
    return NULL;
}
