#include "types.h"

typedef struct { u8 pad[8]; u8 *f8; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

extern BOOL SaveMenu_AllocateWorkBufferAndProbeBackup(u32 b);
extern s32 SaveMenu_ReadDirectoryBlocks(u32 a, u8 *g, u32 b);
extern s32 SaveMenu_GetLatestDirectoryIndex(u8 *g);
extern BOOL SaveMenu_ValidateDirectoryBlock(u8 *p, s32 *err);
extern s32 SaveMenu_FindSlotPayloadIndex(u8 *p, s32 v);
extern s32 SaveMenu_ReadAndDecodeMainPayload(u32 a, u32 idx, u8 *buf, u32 d);
extern s32 SaveMenu_ReadAndDecodeSecondaryPayload(u32 a, u32 idx, u8 *buf, u32 d);
extern s32 SaveMenu_WriteDirectoryBlock(u32 a, u8 *p, u32 n, u32 b);
extern void *SaveData_GetMainBlock(void);
extern void *SaveData_GetSecondaryBlock(void);
extern void MI_CpuCopy8(void *a, void *b, u32 n);

BOOL SaveMenu_LoadSlotTwoLinkedPayloads(u32 a, u32 b)
{
    s32 n;
    s32 idx;
    u8 *e;
    u8 *g;
    if (SaveMenu_AllocateWorkBufferAndProbeBackup(b) == 0) return 1;
    g = gSystemAgbCartridgeCompatibilityFlag.f8;
    if (SaveMenu_ReadDirectoryBlocks(a, g, b) == 1) return 1;
    n = SaveMenu_GetLatestDirectoryIndex(g);
    g = g + n * 0xdc;
    if (SaveMenu_ValidateDirectoryBlock(g, 0) == 0) return 1;
    idx = SaveMenu_FindSlotPayloadIndex(g, 2);
    if (idx < 0) return 1;
    e = g + 0x2c + idx * 0x2c;
    if (SaveMenu_ReadAndDecodeMainPayload(a, idx, gSystemAgbCartridgeCompatibilityFlag.f8 + 0x1b8, b) != 0) return 1;
    idx = (s8)e[7];
    if (idx < 0) return 1;
    if (SaveMenu_ReadAndDecodeSecondaryPayload(a, idx, gSystemAgbCartridgeCompatibilityFlag.f8 + 0x35c0, b) != 0) return 1;
    if ((s8)e[0x26] != 2) return 1;
    MI_CpuCopy8(gSystemAgbCartridgeCompatibilityFlag.f8 + 0x1c0, SaveData_GetMainBlock(), 0x3400);
    MI_CpuCopy8(gSystemAgbCartridgeCompatibilityFlag.f8 + 0x1c8 + 0x3400, SaveData_GetSecondaryBlock(), 0x1600);
    *(s8 *)(e + 7) = -1;
    return SaveMenu_WriteDirectoryBlock(a, g, n, b) == 1;
}
