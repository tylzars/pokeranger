#pragma once

#include "types.h"

class TPTarget;
class TPTargetMgr;

void UnlinkTPTarget(TPTargetMgr *list, TPTarget *node);
void LinkTPTarget(TPTargetMgr *list, TPTarget *node);
