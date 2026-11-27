#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w[7];
    u16 h1c;
    u16 h1e;
    u32 w20;
} D;

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    s8 b6;
    s8 b7;
    D d;
} Rec;

typedef struct {
    u8 h0[4];
    u32 count;
    u8 pad8[2];
    s8 hA;
    u8 padB[0x2c - 0xb];
    Rec rec[4];
} Buf;

typedef struct {
    u32 w0;
    D d;
} E;

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad24[0x28 - 0x24 + 4];
    u32 w2c;
    u8 pad30[4];
    Buf buf[2];
    E e[1];
} G;

extern G *gSaveMenu;
extern u8 *gSaveMenuRewriteSourceBuffer;
extern u8 *gSaveMenuSlotIoBuffer;
extern u8 gSaveMenuBackupLockId[];

extern void Obj_ShowMessageAndWaitForClose(C *, u32, u32, u32, u32, u32, u32);
extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_GetMode(void);
extern s32 SaveMenu_SelectSlot(C *c, s32 a, s32 b);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern s32 SaveMenu_ReadDirectoryBlocks(C *c, void *buf, void *p);
extern void SaveMenu_ShowTerminalMessage(C *c, u32 a);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *buf);
extern s32 SaveMenu_ValidateDirectoryBlock(void *e, void *p);
extern void SaveMenu_HandleSlotReadError(C *c, u32 *p, s32 idx, u32 flag);
extern s32 SaveMenu_FindSlotPayloadIndex(void *e, s32 a);
extern void Text_SetPrimaryArgument(s32 a);
extern s32 SaveMenu_ReadAndDecodeMainPayload(C *c, s32 x, void *p, void *q);
extern s32 SaveMenu_WriteDirectoryBlock(C *c, void *e, s32 n, void *p);
extern void BitArray_Set(void *p, u32 a, u32 b);
extern s32 SaveMenu_FindFreePayloadIndex(void *b);
extern u32 SaveMenu_OpenMessageWindow(C *c, u32 a, u32 b);
extern void SaveMenu_EncodeMainPayload(void *a, void *b);
extern s32 SaveMenu_WriteEncodedMainPayload(C *c, s32 k, void *p, void *q);
extern void SaveMenu_HandleWriteError(C *c, u32 *p, s32 k);
extern void Obj_CloseAndDestroy(C *c, void *p, u32 a);
extern void SaveMenu_ShowMessageAndWait(C *c, u32 a);
extern void SaveMenu_SetRememberedSlotIndex(s8 a);
extern void SaveMenu_SetOperationStatus(s32 a);

u32 SaveMenu_RewriteSlotWithFlags(C *c)
{
    s32 k;
    s32 idx;
    s32 x;
    s32 n;
    s32 y;
    Buf *b;
    Rec *r;
    u32 local14;
    u32 local10;
    u8 *saved;

    Obj_ShowMessageAndWaitForClose(c, 0xcb94, 0x40, 1, 0, 0, 0);
    idx = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        idx = SaveMenu_SelectSlot(c, SaveMenu_GetMode(), idx);
        if (idx < 0) {
            if (Obj_RunMessagePromptAndCompareChoice(c, 0xcb95, 0x40, 0, 0, 0) == 0) {
                c->cb(8);
                return 0;
            }
            idx = gSaveMenu->w20;
            continue;
        }
        b = gSaveMenu->buf;
        if (SaveMenu_ReadDirectoryBlocks(c, b, gSaveMenuBackupLockId) == 1) {
            SaveMenu_ShowTerminalMessage(c, 0x90ab);
            return 4;
        }
        n = SaveMenu_GetLatestDirectoryIndex(b);
        b = &b[n];
        if (SaveMenu_ValidateDirectoryBlock(b, &local14) == 0) {
            SaveMenu_HandleSlotReadError(c, &local10, idx, 0);
            return 3;
        }
        x = SaveMenu_FindSlotPayloadIndex(b, idx);
        if (x >= 0) {
            Text_SetPrimaryArgument(idx + 1);
            if (Obj_RunMessagePromptAndCompareChoice(c, 0xcb85, 0x40, 0, 0, 0) != 0) {
                continue;
            }
            c->cb(8);
        }
        y = SaveMenu_ReadAndDecodeMainPayload(c, x, gSaveMenuRewriteSourceBuffer, gSaveMenuBackupLockId);
        if (y != 0) {
            if (y == 2 && x >= 0) {
                b->rec[x].b5 = 1;
                if (SaveMenu_WriteDirectoryBlock(c, b, n, gSaveMenuBackupLockId) == 1) {
                    SaveMenu_ShowTerminalMessage(c, 0x90a7);
                    return 4;
                }
            }
            SaveMenu_HandleSlotReadError(c, &local10, idx, y == 1);
            continue;
        }
        saved = gSaveMenuRewriteSourceBuffer;
        BitArray_Set(saved + 0x269c, 0xe, 1);
        k = SaveMenu_FindFreePayloadIndex(b);
        if (x >= 0) {
            b->rec[x].b5 = 1;
        }
        r = &b->rec[k];
        r->b4 = 1;
        r->b5 = 0;
        r->b6 = idx;
        r->b7 = -1;
        b->count++;
        b->hA = idx;
        gSaveMenu->w2c = 1;
        Text_SetPrimaryArgument(idx + 1);
        local10 = SaveMenu_OpenMessageWindow(c, 0x90a5, 0x40);
        b->rec[k].d = b->rec[x].d;
        b->rec[k].d.h1c |= 0x8000;
        SaveMenu_EncodeMainPayload(gSaveMenuSlotIoBuffer, saved + 8);
        if (SaveMenu_WriteEncodedMainPayload(c, k, gSaveMenuSlotIoBuffer, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(c, &local10, k);
            return 4;
        }
        if (SaveMenu_WriteDirectoryBlock(c, b, (n + 1) & 1, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(c, &local10, k);
            return 4;
        }
        gSaveMenu->e[idx].d = b->rec[k].d;
        gSaveMenu->e[idx].w0 = 1;
        gSaveMenu->w2c = 0;
        Obj_CloseAndDestroy(c, &local10, 0);
        Text_SetPrimaryArgument(idx + 1);
        SaveMenu_ShowMessageAndWait(c, 0xcb86);
        SaveMenu_SetRememberedSlotIndex(idx);
        SaveMenu_SetOperationStatus(0);
        return 0;
    }
}
