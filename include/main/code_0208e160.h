#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0206facc.h"

struct Unk0207e554D;
class UnkStruct_0208e818;

extern void *data_020eb848[];
extern void *data_020e8fec[];
extern void *data_020e9040[];

class Unk0208e19cB : public Obj {
public:
    ~Unk0208e19cB();
    virtual void vfunc_00();
};

class Unk0208e19cA : public Unk0208e19cB {
public:
    ~Unk0208e19cA();
    virtual void vfunc_00();
};

inline Unk0208e19cB::~Unk0208e19cB() {}
inline Unk0208e19cA::~Unk0208e19cA() {}

void func_0208e160(CursorObjBase *a, s32 b);
CursorObjBase *func_0208e19c(CursorObjBase *a);
void func_0208e1d4(Unk0207e554D *a, s32 b, s32 c, s32 d, signed char e);
void func_0208e238(Unk0207e554D *a);
void func_0208e2a8(Unk0207e554D *a, s32 b, s32 c);
void func_0208e2c4(Unk0207e554D *a, u8 b);
void func_0208e2fc(Unk0207e554D *a, s32 b, s32 c);
void func_0208e334(Unk0207e554D *a, s32 b);
void func_0208e350(Unk0207e554D *a, s32 b);
Unk0207e554D *func_0208e3bc(Unk0207e554D *a);
Unk0207e554D *func_0208e404(Unk0207e554D *a);
CursorObjBase *func_0208e5cc(CursorObjBase *a, CursorObjBase *b);
CursorObjBase *func_0208e640(CursorObjBase *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g);
CursorObjBase *func_0208e698(CursorObjBase *a, s32 b);
void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d);
void func_0208e458(CursorObjBase *a);
void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e);
void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c);
