#include "main/code_02002708.h"
#include "main/code_02003260.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

inline Control::~Control() {
    mUnk_04 = 0;
}

void RemoveCharacterScript(CharacterMgr *manager, Unk02003260A *character) {
    BOOL active = TRUE;
    ListNode *thread = (ListNode *) character->mUnk_474;
    if (thread == NULL) {
        if (character->mUnk_468 == NULL) {
            active = FALSE;
        }
    }
    if (active != 0) {
        if (thread != NULL) {
            if (data_020f475c != NULL) {
                StopScriptThread(data_020f475c, thread);
            }
            character->mUnk_474 = NULL;
        }
        if (character->mUnk_468 != NULL) {
            if (character->mUnk_468 != NULL) {
                character->mUnk_468->~Control();
            }
            character->mUnk_468 = NULL;
        }
    }
}
