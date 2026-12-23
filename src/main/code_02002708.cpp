#include "main/code_02002708.h"
#include "main/code_02003260.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

inline Control::~Control() {
    mInUse = 0;
}

void RemoveCharacterScript(CharacterMgr *manager, Character *character) {
    BOOL active = TRUE;
    ListNode *thread = (ListNode *) character->mScriptThread;
    if (thread == NULL) {
        if (character->mScriptControl == NULL) {
            active = FALSE;
        }
    }
    if (active != 0) {
        if (thread != NULL) {
            if (gScriptMgr != NULL) {
                StopScriptThread(gScriptMgr, thread);
            }
            character->mScriptThread = NULL;
        }
        if (character->mScriptControl != NULL) {
            if (character->mScriptControl != NULL) {
                character->mScriptControl->~Control();
            }
            character->mScriptControl = NULL;
        }
    }
}
