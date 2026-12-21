#pragma once

#include "types.h"
#include "ov014/code_020fc080.h"

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

inline ModeDictionaryInit::~ModeDictionaryInit() {}
