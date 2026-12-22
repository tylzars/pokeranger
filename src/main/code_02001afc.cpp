#include "main/code_02001afc.h"
#include "main/code_020b2c1c.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_020b3b5c.h"
#include "main/code_020147d4.h"
#include "main/code_02001418.h"

#pragma thumb on

static char data_020e41ec[] = "wren.tsd";
static char data_020e41f8[] = "hazel.tsd";
static char data_020e4204[] = "siskin.tsd";

const char *func_020020a8(u32 a) {
    switch (a) {
        case 0:
            return data_020e4204;
        case 1:
            return data_020e41ec;
        case 2:
            return data_020e41f8;
        default:
            return 0;
    }
}

Unk020f187c::Unk020f187c() {
    mUnk_78 = 0;
    InitSaveStore(&mUnk_7c);
    data_020f187c = this;
    func_02001c34();
}

Unk020f187c::~Unk020f187c() {
    data_020f187c = 0;
    ReleaseSaveStore(&mUnk_7c);
}

s32 func_02002000(Unk020f187c *a, void *b, u32 c, const char *d) {
    SaveFileRef e;
    s32 f = a->func_02001c50();
    if (f == 5) {
        a->mUnk_78 = 1;
    }
    if (f == 0) {
        InitSaveFileRefByName(&e, d);
        if (IsSaveFileFound(&e) != 0) {
            if (GetSaveFileRefSize(&e) > c) {
                return 2;
            }
            switch (ReadSaveFileRef(&e, b)) {
                case 0:
                    DC_FlushRange(b, c);
                    return 0;
                case 3:
                    return 2;
                default:
                    return 5;
            }
        } else {
            return 2;
        }
    }
    return f;
}

s32 func_02001fd4(Unk020f187c *a, const char *b) {
    SaveFileRef c;
    InitSaveFileRefByName(&c, b);
    if (IsSaveFileFound(&c) != 0) {
        if (EraseSaveFileRef(&c) != 0) {
            return 0;
        }
        return 3;
    }
    return 1;
}

s32 func_02001fb0(Unk020f187c *a, const char *b) {
    SaveFileRef c;
    InitSaveFileRefByName(&c, b);
    if (IsSaveFileFound(&c) != 0) {
        return GetSaveFileRefSize(&c);
    }
    return 0;
}

s32 func_02001f94(Unk020f187c *a, void *b, u32 c, u32 d) {
    return func_02002000(a, b, c, func_020020a8(d));
}

s32 Unk020f187c::func_02001f80() {
    s32 b = func_02001c50();
    if (b == 5) {
        mUnk_78 = 1;
    }
    return b;
}

s32 func_02001f54(Unk020f187c *a, void *b, u32 c) {
    SaveFileRef d;
    InitSaveFileRefByName(&d, func_020020a8(c));
    if (WriteSaveFileRefTail(&d, b) != 0) {
        return 0;
    }
    return 3;
}

s32 Unk020f187c::func_02001ecc(void *b, u32 c, const char *d, u8 e) {
    SaveFileRef f;
    s32 g = func_02001f80();
    if (g == 0 || g == 1 || g == 5) {
        g = func_02001cc4();
        if (g == 0) {
            InitSaveFileRefByName(&f, d);
            DC_FlushRange(b, c);
            if (IsSaveFileFound(&f) != 0) {
                if (IsSaveFileReadable(&f) == 0) {
                    return 4;
                }
                if (e == 0) {
                    if (WriteSaveFileRef(&f, b, 1) != 0) {
                        return 0;
                    }
                    return 3;
                } else {
                    if (WriteSaveFileRefExceptTail(&f, b) != 0) {
                        return 0;
                    }
                    return 3;
                }
            } else {
                return 2;
            }
        }
    }
    return g;
}

s32 Unk020f187c::func_02001e8c(void *b, u32 c, const char *d, s32 e) {
    s32 f = GetSaveStoreStatus(&mUnk_7c);
    if (f == 1) {
        if (func_02001bec(b, c, d, e) != 0) {
            return 6;
        }
        return 3;
    } else if (f == 0) {
        return 0;
    }
    return 3;
}

s32 func_02001dd8(Unk020f187c *a, void *b, u32 c, s32 d, u8 e) {
    u32 f;
    SaveFileRef g;
    s32 h = a->func_02001e8c(b, c, 0, d);
    if (h != 0) {
        return h;
    }
    h = a->func_02001ecc(b, c, func_020020a8(d), e);
    if (h != 2) {
        return h;
    }
    InitSaveFileRef(&g);
    switch (d) {
        case 0:
            f = CreateSaveFileRef(&g, data_020e4204, b, c, 2, 0, 1);
            break;
        case 1:
            f = CreateSaveFileRef(&g, data_020e41ec, b, c, 2, 0, 1);
            break;
        case 2:
            f = CreateSaveFileRef(&g, data_020e41f8, b, c, 2, 0, 1);
            break;
    }
    if (f != 0) {
        return 0;
    }
    return 3;
}

s32 func_02001d80(Unk020f187c *a, void *b, u32 c, const char *d) {
    s32 e = a->func_02001e8c(b, c, d, 3);
    if (e != 0) {
        return e;
    }
    e = a->func_02001ecc(b, c, d, 0);
    if (e != 2) {
        return e;
    }
    SaveFileRef g;
    InitSaveFileRef(&g);
    if (CreateSaveFileRef(&g, d, b, c, 1, 0, 1) != 0) {
        return 0;
    }
    return 3;
}

s32 func_02001d70(Unk020f187c *a) {
    return func_02001fd4(a, data_020e41f8);
}

u32 func_02001d0c(Unk020f187c *a) {
    switch (GetSaveStoreStatus(&a->mUnk_7c)) {
        case 0: {
            Unk02001bbcB *b = a->func_02001bbc();
            if (b != 0) {
                switch (b->mUnk_00) {
                    case 3:
                        func_02001d80(a, b->mUnk_08, b->mUnk_04, b->mUnk_0c);
                        break;
                    default:
                        func_02001dd8(a, b->mUnk_08, b->mUnk_04, *(u32 *) b, 0);
                        break;
                }
                b->mUnk_00 = 4;
                b->mUnk_0c[0] = 0;
                return 6;
            }
            return 0;
        }
        case 1:
            return 6;
        default:
            return 3;
    }
}

s32 Unk020f187c::func_02001cc4() {
    if (mUnk_78 == 1) {
        switch (FormatSaveStore(&mUnk_7c)) {
            case 0:
                mUnk_78 = 2;
                return 0;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                mUnk_78 = 2;
                return 3;
        }
    }
    return 0;
}

s32 Unk020f187c::func_02001c50() {
    u32 c;
    if (mUnk_78 == 0) {
        SaveStoreParams b = {"PKR-059", "a00", 0x1202, 10};
        switch (MountSaveStore(&mUnk_7c, &b)) {
            case 0:
                mUnk_78 = 2;
                return 0;

            case 2:
                mUnk_78 = 1;
                return 1;

            case 6:
                return 5;

            case 4:
                return 4;

            default:
                return 5;
        }
    }
    c = mUnk_78;
    switch (c) {
        case 2:
            return 0;

        default:
            return 1;
    }
}

void Unk020f187c::func_02001c34() {
    s32 i;
    for (i = 0; i < 3; i++) {
        mUnk_00[i].mUnk_00 = 4;
        mUnk_00[i].mUnk_0c[0] = 0;
    }
}

s32 Unk020f187c::func_02001bec(void *b, u32 c, const char *d, s32 e) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Unk02001bbcB *f = &mUnk_00[i];
        if (f->mUnk_0c[0] == 0) {
            f->mUnk_00 = e;
            f->mUnk_04 = c;
            f->mUnk_08 = b;
            if (d != 0) {
                CopyPaddedString(&mUnk_7c, f->mUnk_0c, d, 28);
            }
            return 1;
        }
    }
    return 0;
}

Unk02001bbcB *Unk020f187c::func_02001bbc() {
    s32 i;
    for (i = 0; i < 3; i++) {
        Unk02001bbcB *b = &mUnk_00[i];
        if (b->mUnk_00 != 4 || b->mUnk_0c[0] != 0) {
            return b;
        }
    }
    return 0;
}

u32 func_02001ba4(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 1;
    }
    return 0;
}

s32 func_02001b84(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0x4001;
    }
    return 0x4000;
}

s32 func_02001b68(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0x40;
    }
    return 0x400;
}

s32 func_02001b50(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0x80;
    }
    return 2;
}

s32 func_02001b34(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0x20;
    }
    return 0x800;
}

s32 func_02001b1c(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0x10;
    }
    return 1;
}

u32 func_02001b18(Unk02001af4 *a) {
    return 8;
}

s32 func_02001afc(Unk02001af4 *a) {
    if (data_020f18ac->mUnk_0001 == 1) {
        return 0xc00;
    }
    return 0x50;
}

#pragma thumb off
