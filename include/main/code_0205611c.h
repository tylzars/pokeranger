#pragma once

#include "types.h"

struct Unk02003260A;
class Map;
struct GeneList;
#define GENE_CAPTURES_TOTAL 1
#define GENE_CAPTURES_IN_A_ROW 2
struct GeneConditions;
class Map;

void AddGeneConditionHits(GeneConditions *geneState, Unk02003260A *object, s32 row);
BOOL CanPickGeneListItem(GeneConditions *geneState, s32 index);
void AdvanceGeneConditions(GeneConditions *geneState, Map *map);
s32 NopIsTideKind0();
s32 NopIsTideKind1();
s32 NopIsTideKind2();
void NopGeneConditions(GeneConditions *geneState);
GeneConditions *InitGeneConditions(GeneConditions *geneState);
u32 GetGeneScore(GeneList *list, u32 geneId);
u32 PickGeneListItem(GeneList *list, s32 row);
s32 GetTerrainStepFgm(Map **map, u32 mask);
Vec3 GetMapRecordOrCenter(Map **map, s32 unused);
u32 GetMapTintColor3(Map **map);
u32 GetMapTintColor0(Map **map);
s32 GetTerrainDecelScale(Map **map, s32 terrain);
s32 GetTerrainAccelScale(Map **map, s32 terrain);
s32 GetTerrainSpeedScale(Map **map, s32 terrain);

extern GeneList *gGeneList;
