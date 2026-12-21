#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct Unk0207e554D;
class Unk0208fc40;
class UnkStruct_0208e818;

extern void *data_020eb848[];
extern void *data_020e8fec[];
extern void *data_020e9040[];

class Unk0208e19cB : public Unk020295fc {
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

void func_0208e160(Unk0208fc40 *a, s32 b);
Unk0208fc40 *func_0208e19c(Unk0208fc40 *a);
void func_0208e1d4(Unk0207e554D *a, s32 b, s32 c, s32 d, signed char e);
void func_0208e238(Unk0207e554D *a);
void func_0208e2a8(Unk0207e554D *a, s32 b, s32 c);
void func_0208e2c4(Unk0207e554D *a, u8 b);
void func_0208e2fc(Unk0207e554D *a, s32 b, s32 c);
void func_0208e334(Unk0207e554D *a, s32 b);
void func_0208e350(Unk0207e554D *a, s32 b);
Unk0207e554D *func_0208e3bc(Unk0207e554D *a);
Unk0207e554D *func_0208e404(Unk0207e554D *a);
void func_0208e448(Unk0208fc40 *a, Unk020295fc *b, s32 c, s32 d);
void func_0208e458(Unk0208fc40 *a);
void func_0208e468(Unk0208fc40 *a, s16 b, s16 c, u8 d, s16 e);
void func_0208e4a8(Unk0208fc40 *a);
Unk0208fc40 *func_0208e5cc(Unk0208fc40 *a, Unk0208fc40 *b);
Unk0208fc40 *func_0208e640(Unk0208fc40 *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g);
Unk0208fc40 *func_0208e698(Unk0208fc40 *a, s32 b);
void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c);
