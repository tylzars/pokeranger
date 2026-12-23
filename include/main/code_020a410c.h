#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02005fe8.h"

struct ScriptThread;

typedef void (ScriptThread::*Unk020a410cC)();
typedef s32 (ScriptThread::*Unk020a410cB)(s32 a);

s32 func_020a4e54(ScriptThread *a, s32 b);
u32 func_020a50f8(ScriptThread *a);
u32 func_020a5128(ScriptThread *a);
u32 func_020a5140(ScriptThread *a);
void func_020a5288(ScriptThread *a);
void func_020a52fc(ScriptThread *a);
s32 func_020a5304(s32 a);
void func_020a5320(s32 a, s32 b);
s32 func_020a53b0(s32 a);
void func_020a546c(s32 a, s32 b);
void func_020a54ec(s32 a, s32 b, s32 c);
s32 func_020a555c(s32 a);
s32 func_020a5570(s32 a);
