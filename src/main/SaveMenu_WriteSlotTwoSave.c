#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct E { u8 pad[4]; u8 f4; u8 f5; u8 f6; u8 f7; u8 pad2[0x24]; } E;
typedef struct R { u8 pad0[4]; s32 f4; u8 pad8[0x24]; E e[1]; } R;

extern s32 SaveMenu_AllocateWorkBufferAndProbeBackup(u32 *p);
extern u8 *SaveMenu_GetWorkBuffer(void);
extern s32 SaveMenu_ReadDirectoryBlocks(T *t, u8 *b, u32 *p);
extern s32 SaveMenu_GetLatestDirectoryIndex(u8 *b);
extern s32 SaveMenu_ValidateDirectoryBlock(R *r, u32 *o);
extern void SaveMenu_InitializeDirectoryBlock(R *r, s32 a, s32 b);
extern s32 SaveMenu_FindSlotPayloadIndex(R *r, s32 a);
extern s32 SaveMenu_FindFreePayloadIndex(R *r);
extern u32 Obj_ShowMessageWindowAndWaitOpen(T *t, u32 a, u32 b);
extern void SaveMenu_BuildSlotSummary(u8 *e, s32 a);
extern u32 SaveData_GetMainBlock(void);
extern u32 SaveData_GetSecondaryBlock(void);
extern void SaveMenu_EncodeMainPayload(u8 *a, u32 b);
extern void SaveMenu_BuildEncodedSecondaryBlock(u8 *a, u32 b);
extern s32 SaveMenu_WriteEncodedMainPayload(T *t, s32 i, u8 *a, u32 *p);
extern s32 SaveMenu_WriteSlotDataBlock(T *t, s32 i, u8 *a, u32 *p);
extern s32 SaveMenu_WriteDirectoryBlock(T *t, R *r, s32 i, u32 *p);
extern void Obj_CloseAndDestroy(T *t, u32 *h, u32 f);
extern void SaveMenu_SetOperationStatus(s32);

#pragma opt_lifetimes off
s32 SaveMenu_WriteSlotTwoSave(T *t, u32 *p)
{
    u32 x;
    u32 h;
    s32 r4;
    s32 r5;
    s32 r6;
    R *r7;
    u8 *r8;
    s32 r11;
    E *q;

    if (SaveMenu_AllocateWorkBufferAndProbeBackup(p) == 0) return 1;
    r8 = SaveMenu_GetWorkBuffer();
    if (SaveMenu_ReadDirectoryBlocks(t, r8, p) == 1) return 1;
    r6 = 0;
    r5 = SaveMenu_GetLatestDirectoryIndex(r8);
    r7 = (R *)(r8 + r5 * 0xdc);
    if (SaveMenu_ValidateDirectoryBlock(r7, &x) == 0) {
        SaveMenu_InitializeDirectoryBlock(r7, 2, r5);
        r4 = r6;
        r6 = 1;
    } else {
        r11 = SaveMenu_FindSlotPayloadIndex(r7, 2);
        r4 = SaveMenu_FindFreePayloadIndex(r7);
        if (r11 >= 0) r7->e[r11].f5 = 1;
        q = &((E *)((u8 *)r7 + 0x2c))[r4];
        q->f4 = 1;
        q->f5 = 0;
        q->f6 = 2;
        q->f7 = r5;
        r7->f4 += 1;
        if (r7->f4 == 0) {
            r6 = 1;
            r7->f4 = 1;
        }
    }
    h = Obj_ShowMessageWindowAndWaitOpen(t, 0x90a5, 0x48);
    SaveMenu_BuildSlotSummary((u8 *)r7 + 0x34 + r4 * 0x2c, 2);
    SaveMenu_EncodeMainPayload(r8 + 0x1b8, SaveData_GetMainBlock());
    SaveMenu_BuildEncodedSecondaryBlock(r8 + 0x35c0, SaveData_GetSecondaryBlock());
    if (SaveMenu_WriteEncodedMainPayload(t, r4, r8 + 0x1b8, p) == 1) {
        Obj_CloseAndDestroy(t, &h, 0);
        return 1;
    }
    if (SaveMenu_WriteSlotDataBlock(t, r5, r8 + 0x35c0, p) == 1) {
        Obj_CloseAndDestroy(t, &h, 0);
        return 1;
    }
    if (SaveMenu_WriteDirectoryBlock(t, r7, (r5 + 1) & 1, p) == 1) {
        Obj_CloseAndDestroy(t, &h, 0);
        return 1;
    }
    if (r6 != 0) {
        r4 = 0;
        r7->f4 = r4;
        if (SaveMenu_WriteDirectoryBlock(t, r7, r5, p) == 1) {
            Obj_CloseAndDestroy(t, &h, r4);
            return 1;
        }
    }
    Obj_CloseAndDestroy(t, &h, 0);
    SaveMenu_SetOperationStatus(0);
    return 0;
}
