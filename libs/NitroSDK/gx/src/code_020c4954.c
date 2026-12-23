#include "code_020c4954.h"
#include "cpu_copy_fill.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void LoadBG0Scr(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG0ScrSub(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2S_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG1Scr(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG1ScrSub(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2S_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG2Scr(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG2ScrSub(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2S_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG3Scr(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG3ScrSub(const void *a, u32 b, u32 c) {
    u8 *screenBase = G2S_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, screenBase + b, c);
    } else {
        MIi_CpuCopy16(a, screenBase + b, c);
    }
}

void LoadBG0Char(const void *a, u32 b, u32 c) {
    u8 *charBase = G2_GetBG0CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG0CharSub(const void *a, u32 b, u32 c) {
    u8 *charBase = G2S_GetBG0CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG1Char(const void *a, u32 b, u32 c) {
    u8 *charBase = G2_GetBG1CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG1CharSub(const void *a, u32 b, u32 c) {
    u8 *charBase = G2S_GetBG1CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG2Char(const void *a, u32 b, u32 c) {
    u8 *charBase = G2_GetBG2CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG2CharSub(const void *a, u32 b, u32 c) {
    u8 *charBase = G2S_GetBG2CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG3Char(const void *a, u32 b, u32 c) {
    u8 *charBase = G2_GetBG3CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}

void LoadBG3CharSub(const void *a, u32 b, u32 c) {
    u8 *charBase = G2S_GetBG3CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, charBase + b, c);
    } else {
        MIi_CpuCopy32(a, charBase + b, c);
    }
}
