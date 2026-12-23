#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_0200db4c.h"
#include "main/code_0206549c.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"

struct MapChangeOption {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mMapId;
    /* 0c */ const char *mRecordName;
};

struct MapChangeSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ MapChangeOption *mOption;
};
