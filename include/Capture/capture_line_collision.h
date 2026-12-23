#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Capture/capture_line_edges_and_touch.h"

BOOL CollideLineWithHitAreas(CaptureLine *line);
BOOL CollideLineWithCharacters(CaptureLine *line);
