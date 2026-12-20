#pragma once

#include "types.h"
#include "ov001/unk_types.h"
#include "ov001/code_020fd240.h"
#include "ov001/code_020fad9c.h"
#include "main/code_020346f0.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_0201f150.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b6714.h"
#include "main/code_020a604c.h"
#include "main/code_020d93b4.h"
#include "main/code_020dadac.h"
#include "main/code_020aef18.h"
#include "main/code_0209b7a8.h"
#include "main/code_020b46fc.h"
#include "code_020c1734.h"
#include "code_020c4954.h"
#include "code_020c5094.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "file_archive_access_7.h"

extern "C" void VBlankIntrWait();

extern u8 data_ov001_020feed8[];
extern s32 data_ov001_020feef4;
extern u8 data_ov001_020fede4[];
extern u8 data_ov001_020fedfc[];
extern u8 data_ov001_020fee14[];

void func_ov001_020facc4(s32 a, s32 b);
void func_ov001_020fac00(UnkStruct_020fb6cc *a);
void func_ov001_020fabd4(Unk020fab80 *a, s32 b, Unk020fab80B c);
void func_ov001_020fab80(Unk020fab80 *a, s32 b);
Unk020fab80 *func_ov001_020fab58(Unk020fab80 *a);
