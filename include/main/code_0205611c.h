#pragma once

#include "types.h"

struct Unk02003260A;
class Map;
struct GeneList;
struct Unk02059db8I;
class Map;

void AddGeneConditionHits(Unk02059db8I *geneState, Unk02003260A *object, s32 row);
BOOL CanPickGeneListItem(Unk02059db8I *geneState, s32 index);
void AdvanceGeneConditions(Unk02059db8I *geneState, Map *map);
s32 func_0205657c();
s32 func_02056580();
s32 func_02056584();
void NopGeneConditions(Unk02059db8I *geneState);
Unk02059db8I *InitGeneConditions(Unk02059db8I *geneState);
u32 GetGeneScore(GeneList *list, u32 geneId);
u32 PickGeneListItem(GeneList *list, s32 row);
s32 func_02056750(Map **map, u32 mask);
Vec3 GetMapRecordOrCenter(Map **map, s32 unused);
u32 func_02056768(Map **a);
u32 func_02056784(Map **a);
s32 func_020567a0(Map **a, s32 b);
s32 func_020567ac(Map **a, s32 b);
s32 func_020567b8(Map **a, s32 b);

extern GeneList *gGeneList;
