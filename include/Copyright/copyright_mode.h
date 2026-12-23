#pragma once

#include "types.h"
#include "Mode/capture_request_and_factory_calls.h"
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
