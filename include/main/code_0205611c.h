#pragma once

#include "types.h"

struct Unk02003260A;
class Unk02040018E;
struct Unk02048accD;
struct Unk02059db8I;
class Map;

void func_0205611c(Unk02059db8I *geneState, Unk02003260A *object, s32 row);
BOOL func_020561bc(Unk02059db8I *geneState, s32 index);
void func_020561ec(Unk02059db8I *geneState, Map *map);
s32 func_0205657c();
s32 func_02056580();
s32 func_02056584();
void func_02056588(Unk02059db8I *geneState);
Unk02059db8I *func_0205658c(Unk02059db8I *geneState);
u32 func_02056634(Unk02048accD *list, u32 geneId);
u32 func_02056650(Unk02048accD *list, s32 row);
s32 func_02056750(Unk02040018E **map, u32 mask);
Vec3 func_0205675c(Unk02040018E **map, s32 unused);
u32 func_02056768(Unk02040018E **a);
u32 func_02056784(Unk02040018E **a);
s32 func_020567a0(Unk02040018E **a, s32 b);
s32 func_020567ac(Unk02040018E **a, s32 b);
s32 func_020567b8(Unk02040018E **a, s32 b);

extern Unk02048accD *data_020f44d0;
