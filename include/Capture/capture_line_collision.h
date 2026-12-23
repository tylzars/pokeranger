#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"
#include "Capture/capture_line_geometry.h"

BOOL CollideLineWithHitAreas(CaptureLine *line);
BOOL CollideLineWithCharacters(CaptureLine *line);
