#include "main/code_020053c8.h"
#include "main/code_020070c8.h"
#include "main/code_02002398.h"

#pragma thumb on

BOOL SetCharacterObjDesc(Character *character, int descIndex) {
    ObjDescEntry **descs = character->func_020023fc();
    if (descs != NULL && descs[descIndex] != NULL) {
        SetBillboardDataAndRestart(OFFSET_PTR(Billboard, character, 8), descs[descIndex]);
        character->mAnimation = descIndex;
        return TRUE;
    }
    return FALSE;
}
