#pragma once

#include "types.h"

class MessageScript;
class MsgWindowMgr;

s32 ExecMessageCommand(MessageScript *runner);
void UpdateMessageScript(MessageScript *runner);
void SetMessageDefaultColor(MessageScript *runner);
void SetMessageHighlightColor(MessageScript *runner);
