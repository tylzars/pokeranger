#include "main/code_020459c4.h"
#include "main/code_02044af8.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"

#pragma thumb on

// Animation names by body part; sebire is the fourth, which alternates with body in the Haganeil chain.
static char gStandNeckName[] = "stand_neck";
static char gStandBodyName[] = "stand_body";
static char gStandTailName[] = "stand_tail";
static char gStandSebireName[] = "stand_sebire";
static char gAbilityTailName[] = "ability_tail";
static char gAbilityBodyName[] = "ability_body";
static char gAbilityNeckName[] = "ability_neck";
static char gAbilitySebireName[] = "ability_sebire";
static const char *gSegmentAnimNames[2][4] = {
    {gStandBodyName, gStandNeckName, gStandTailName, gStandSebireName},
    {gAbilityBodyName, gAbilityNeckName, gAbilityTailName, gAbilitySebireName},
};
static char gSegmentDescName[0x20];
SegmentChainSlot gSegmentChainSlots[3];

// Animation name of one body part for the stand or ability set.
char *BuildSegmentDescName(s32 animSet, s32 part) {
    strcpy(gSegmentDescName, gSegmentAnimNames[animSet][part]);
    strcat(gSegmentDescName, "ObjDesc");
    return gSegmentDescName;
}
