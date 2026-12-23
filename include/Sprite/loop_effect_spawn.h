#pragma once

#include "types.h"

struct CaptureLine;
struct Obj;
class Pokemon;

extern const s32 gDiscAlphaCycle[16];
extern u8 gObjHeights[3][4];
extern u8 gObjWidths[3][4];

extern "C" {
void DrawPokemonDisc(Pokemon *pokemon);
void DrawPokemonShadow(Pokemon *pokemon);
void QueueObjFrameChars(Obj *obj, s32 frameIndex);
void DrawObjTileParts(Obj *obj);
void DrawObjAttrParts(Obj *obj);
BOOL DoesSegmentCross(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY, s32 otherEndX,
                      s32 otherEndY);
BOOL ComputeLineCrossPoint(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY, s32 otherEndX,
                           s32 otherEndY, s32 *outX, s32 *outY);
void SpawnLoopEffects(CaptureLine *line, Pokemon *pokemon);
}
