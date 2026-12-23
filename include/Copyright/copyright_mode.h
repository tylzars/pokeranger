#pragma once

#include "types.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Message/text_printer.h"

// Mode that fades through the four /title pictures in two pairs, then goes to the next mode
class ModeCopyright : public Mode {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    ModeCopyright();
    virtual ~ModeCopyright();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ u32 mShownFrames;
};
