#include "code_020c4954.h"
#include "cpu_copy_fill.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void LoadBG0Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG0ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG1Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG1ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG2Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG2ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG3Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG3ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG0Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG0CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG0CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG0CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG1Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG1CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG1CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG1CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG2Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG2CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG2CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG2CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG3Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG3CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG3CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG3CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}
