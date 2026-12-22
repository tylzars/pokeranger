#include "main/code_0205611c.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "code_020c833c.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

Unk020f44d0 *data_020f44d0;

s32 func_020567b8(Unk02040018E **a, s32 b) {
    return func_0205008c(*a, b);
}

s32 func_020567ac(Unk02040018E **a, s32 b) {
    return func_02050008(*a, b);
}

s32 func_020567a0(Unk02040018E **a, s32 b) {
    return func_0204ff84(*a, b);
}

u32 func_02056784(Unk02040018E **a) {
    if (*a != NULL) {
        return func_0204ff1c((MapSnatch *) *a);
    }
    return 0x7fff;
}

u32 func_02056768(Unk02040018E **a) {
    if (*a != NULL) {
        return func_0204ff50((MapSnatch *) *a);
    }
    return 0x7fff;
}

Vec3 func_0205675c(Unk02040018E **map, s32 unused) {
    return func_0204fd64(*map);
}

s32 func_02056750(Unk02040018E **map, u32 mask) {
    return func_0204fca8(*map, mask);
}

static inline BOOL IsGeneListFileOpen(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02048accD::Unk02048accD() {
    FSFile f;
    Unk020b4f84 g;
    u32 n;
    u8 *q;
    mUnk_00.mUnk_00 = 7;
    mUnk_00.mUnk_04 = 7;
    mUnk_08 = 0;
    data_020f44d0 = (Unk020f44d0 *) this;
    func_020b46d8(&f, "map/gene_csv");
    mUnk_08 = (u8 *) func_020b20e8(func_020b4554(&f) * (this != 0 ? 1 : 1));
    func_020b44a0(&f, mUnk_08, 0);
    DC_FlushRange(mUnk_08, func_020b4554(&f));
    n = func_020b4554(&f);
    q = mUnk_08;
    func_020b5124(&g);
    func_020b5148(&g, q, n);
    mUnk_0c = (Unk02048accK *) func_020b4fb0(&g, "genelist");
    mUnk_10 = (Unk02048accL *) func_020b4fb0(&g, "SCORE");
    if (IsGeneListFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

Unk02048accD::~Unk02048accD() {
    data_020f44d0 = NULL;
    if (mUnk_08 != NULL) {
        func_020b20b0(mUnk_08);
    }
}

u32 func_02056650(Unk02048accD *list, s32 row) {
    s32 total = 0;
    s32 roll;
    Unk02048accK *entry = &list->mUnk_0c[row];
    Unk02048accM *item = entry->mUnk_04;
    Unk02048accM *pick;
    while (item->mUnk_00 != 0) {
        total += item->mUnk_02;
        item++;
    }

    roll = func_020b2bd4(&list->mUnk_00, total);
    for (pick = entry->mUnk_04; pick->mUnk_00 != 0; pick++) {
        if (roll > pick->mUnk_02) {
            roll -= pick->mUnk_02;
        } else {
            return pick->mUnk_00;
        }
    }

    return 0;
}

u32 func_02056634(Unk02048accD *list, u32 geneId) {
    Unk02048accL *entry = list->mUnk_10;
    if (entry != NULL) {
        while (entry->mUnk_00 != 0) {
            if (entry->mUnk_00 == geneId) {
                return entry->mUnk_02;
            }
            entry++;
        }
    }
    return 0;
}

Unk02059db8I *func_0205658c(Unk02059db8I *geneState) {
    s32 i;
    geneState->mUnk_00 = 0;
    for (i = 0; i < 36; i++) {
        geneState->mUnk_08[i].mUnk_00 = 0;
        geneState->mUnk_08[i].mUnk_01 = 0;
        geneState->mUnk_08[i].mUnk_02 = 0;
        geneState->mUnk_08[i].mUnk_03 = 0;
        geneState->mUnk_08[i].mUnk_04 = 0;
        geneState->mUnk_08[i].mUnk_05 = 0;
        geneState->mUnk_08[i].mUnk_08 = 0;
        geneState->mUnk_08[i].mUnk_0c = 0;
        geneState->mUnk_08[i].mUnk_0e = 0;
    }
    geneState->mUnk_05 = func_0201a62c(data_020f18b0, 0x11200018) > 0x1388 ? 1 : 0;
    geneState->mUnk_04 = func_0201a62c(data_020f18b0, 0x11200016) > 0xdac ? 1 : 0;
    geneState->mUnk_06 = func_0201a62c(data_020f18b0, 0x11200014) > 0xc350 ? 1 : 0;
    geneState->mUnk_07 = func_0201a62c(data_020f18b0, 0x1100001c) != 0 ? 1 : 0;
    return geneState;
}

void func_02056588(Unk02059db8I *geneState) {}

s32 func_02056584() {
    return 0;
}

s32 func_02056580() {
    return 0;
}

s32 func_0205657c() {
    return 0;
}

void func_020561ec(Unk02059db8I *geneState, Map *map) {
    Unk02048accK *row;
    s32 activated = 0;
    s32 anyBlocked = 0;
    s32 i;
    s32 j;
    s32 slot;
    geneState->mUnk_00++;
    for (i = 0; i < 36; i++) {
        Unk02059db8K *e = &geneState->mUnk_08[i];
        if (e->mUnk_04 != 0 && e->mUnk_00 == 0 && e->mUnk_03 == 0) {
            s32 k = 1;
            row = &((Unk02048accK *) data_020f44d0->mUnk_0c)[i];
            if (row->mUnk_0a != 0 && e->mUnk_05 == 0) {
                k = 0;
            }
            if (row->mUnk_0d == 1) {
                if (geneState->mUnk_04 == 0) {
                    k = 0;
                }
            } else if (row->mUnk_0d == 2) {
                if (geneState->mUnk_05 == 0) {
                    k = 0;
                }
            } else if (row->mUnk_0d == 3) {
                if (geneState->mUnk_06 == 0) {
                    k = 0;
                }
            } else if (row->mUnk_0d == 4) {
                if (geneState->mUnk_07 == 0) {
                    k = 0;
                }
            }
            if (row->mUnk_0b == 1) {
                Unk0205611cA *o = (Unk0205611cA *) map->mUnk_1ae0;
                if ((o != NULL ? o->vfunc_25() : 0) == 0) {
                    k = 0;
                }
            } else if (row->mUnk_0b == 2) {
                Unk0205611cA *o = (Unk0205611cA *) map->mUnk_1ae0;
                if ((o != NULL ? o->vfunc_24() : 0) == 0) {
                    k = 0;
                }
            } else if (row->mUnk_0b == 3) {
                Unk0205611cA *o = (Unk0205611cA *) map->mUnk_1ae0;
                if ((o != NULL ? o->vfunc_23() : 0) == 0) {
                    k = 0;
                }
            }
            if (row->mUnk_0c != 0 && map->mUnk_1a2b == 0) {
                k = 0;
            }
            if (row->mUnk_12 != 0 && geneState->mUnk_08[row->mUnk_12].mUnk_00 == 0) {
                k = 0;
            }
            if (row->mUnk_1c != 0 && row->mUnk_1e != 0 && row->mUnk_1c > e->mUnk_0c) {
                k = 0;
            }
            if (row->mUnk_0e != 0 && row->mUnk_0e * 60 > geneState->mUnk_00) {
                k = 0;
            }
            if (k != 0) {
                e->mUnk_08++;
            } else {
                e->mUnk_08 = 0;
            }
            if (row->mUnk_10 != 0 && row->mUnk_10 * 60 > e->mUnk_08) {
                k = 0;
            }
            if (k != 0) {
                e->mUnk_01 = 1;
                e->mUnk_0c = 0;
                e->mUnk_08 = 0;
                activated = 1;
            }
        }
    }
    if (activated != 0) {
        for (slot = 0; slot < 36; slot++) {
            Unk02059db8K *e = &geneState->mUnk_08[slot];
            if (e->mUnk_01 != 0) {
                row = &((Unk02048accK *) data_020f44d0->mUnk_0c)[slot];
                if (row->mUnk_22 != 0) {
                    for (s32 m = 0; m < 36; m++) {
                        s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                        if (t == row->mUnk_22) {
                            geneState->mUnk_08[m].mUnk_02 = 1;
                            anyBlocked = 1;
                        }
                    }
                }
                if (row->mUnk_24 != 0) {
                    geneState->mUnk_08[row->mUnk_24].mUnk_02 = 1;
                    anyBlocked = 1;
                }
                if (row->mUnk_26 != 0) {
                    for (s32 m = 0; m < 36; m++) {
                        s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                        if (t == row->mUnk_26) {
                            geneState->mUnk_08[m].mUnk_03 = 1;
                            anyBlocked = 1;
                        }
                    }
                }
                if (row->mUnk_28 != 0) {
                    geneState->mUnk_08[row->mUnk_28].mUnk_03 = 1;
                    anyBlocked = 1;
                }
                e->mUnk_02 = 0;
                e->mUnk_00 = 1;
                e->mUnk_01 = 0;
                e->mUnk_0e++;
            }
        }
    }
    if (anyBlocked != 0) {
        for (j = 0; j < 36; j++) {
            Unk02059db8K *e = &geneState->mUnk_08[j];
            if (e->mUnk_00 != 0) {
                if (e->mUnk_02 != 0 || e->mUnk_03 != 0) {
                    row = &((Unk02048accK *) data_020f44d0->mUnk_0c)[j];
                    if (row->mUnk_2a != 0) {
                        if (row->mUnk_22 != 0) {
                            for (s32 m = 0; m < 36; m++) {
                                s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                                if (t == row->mUnk_22) {
                                    geneState->mUnk_08[m].mUnk_02 = 0;
                                }
                            }
                        }
                        if (row->mUnk_24 != 0) {
                            geneState->mUnk_08[row->mUnk_24].mUnk_02 = 0;
                        }
                    }
                    if (row->mUnk_2b != 0) {
                        if (row->mUnk_26 != 0) {
                            for (s32 m = 0; m < 36; m++) {
                                s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                                if (t == row->mUnk_26) {
                                    geneState->mUnk_08[m].mUnk_03 = 0;
                                }
                            }
                        }
                        if (row->mUnk_28 != 0) {
                            geneState->mUnk_08[row->mUnk_28].mUnk_03 = 0;
                        }
                    }
                }
                if (e->mUnk_03 != 0) {
                    e->mUnk_00 = 0;
                }
                e->mUnk_0e++;
            }
        }
    }
    if (geneState->mUnk_00 % 60 == 0) {
        for (i = 0; i < 36; i++) {
            if (geneState->mUnk_08[i].mUnk_0e > 5) {
                break;
            }
        }
        for (j = 0; j < 36; j++) {
            geneState->mUnk_08[j].mUnk_0e = 0;
        }
    }
}

BOOL func_020561bc(Unk02059db8I *geneState, s32 index) {
    if (geneState->mUnk_08[index].mUnk_00 != 0 && geneState->mUnk_08[index].mUnk_02 == 0) {
        if (((Unk02048accK *) data_020f44d0->mUnk_0c)[index].mUnk_08 != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_0205611c(Unk02059db8I *geneState, Unk02003260A *object, s32 row) {
    s32 kind = object->vfunc_10();
    u32 geneId = ((Unk02048accK *) data_020f44d0->mUnk_0c)[row].mUnk_00;
    s32 i;
    for (i = 0; i < 36; i++) {
        Unk02059db8K *entry = &geneState->mUnk_08[i];
        if (entry->mUnk_04 != 0) {
            Unk02048accK *entryRow = &((Unk02048accK *) data_020f44d0->mUnk_0c)[i];
            if (entryRow->mUnk_1e == 1) {
                u16 wanted = entryRow->mUnk_14;
                if ((wanted != 0 && wanted == geneId) || entryRow->mUnk_16 == kind || entryRow->mUnk_18 == kind ||
                    entryRow->mUnk_1a == kind) {
                    entry->mUnk_0c++;
                }
            } else if (entryRow->mUnk_1e == 2) {
                u16 wanted = entryRow->mUnk_14;
                if ((wanted != 0 && wanted == geneId) || entryRow->mUnk_16 == kind || entryRow->mUnk_18 == kind ||
                    entryRow->mUnk_1a == kind) {
                    entry->mUnk_0c++;
                } else {
                    entry->mUnk_0c = 0;
                }
            }
        }
    }
}
