#pragma once

#include "types.h"

class MessageBitmap;

void ScrollMessageRows(MessageBitmap *bitmap, s32 destY, s32 srcY, s32 rows, s32 clearRows);
void EraseMessageGlyph(MessageBitmap *bitmap, s32 code);
void DrawMessageGlyph(MessageBitmap *bitmap, s32 code);
