#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    s8 b[0x2c];
} Sub;

typedef struct {
    Sub s[5];
} Ent;

typedef struct {
    Ent e[2];
} Buf;

typedef struct {
    u8 pad[0x2c];
    u32 w2c;
} G;

extern G *gSaveMenu;
extern void *gSaveMenuSlotIoBuffer;
extern u8 gSaveMenuBackupLockId[];
extern s8 gSaveMenuReturnSceneId;

extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_GetMode(void);
extern s32 SaveMenu_SelectSlot(C *c, s32 a, s32 b);
extern void Text_SetPrimaryArgument(s32 a);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern u32 SaveMenu_OpenMessageWindow(C *c, u32 a, u32 b);
extern s32 SaveMenu_ReadDirectoryBlocks(C *c, void *buf, void *p);
extern void SaveMenu_CloseAndHandleSlotReadError(C *c, u32 *p, s32 idx, u32 flag);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *buf);
extern s32 SaveMenu_ValidateDirectoryBlock(void *e, u32 a);
extern s32 SaveMenu_FindSlotPayloadIndex(void *e, s32 a);
extern s32 SaveMenu_ReadAndDecodeMainPayload(C *c, s32 x, void *p, void *q);
extern s32 SaveMenu_WriteDirectoryBlock(C *c, void *e, s32 n, void *p);
extern void SaveMenu_ShowTerminalMessage(C *c, u32 a);
extern void *SaveData_GetMainBlock(void);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
extern void SaveMenu_SanitizeMetadataByteArrays(void);
extern s32 EventScript_QueueSceneEntry(s32 a);
extern void Obj_CloseAndDestroy(C *c, void *p, u32 a);
extern void SaveMenu_ShowMessageAndWait(C *c, u32 a);
extern void SaveMenu_SetRememberedSlotIndex(s8 a);
extern void SaveMenu_SetOperationStatus(s32 a);
extern void WorldMap_ResetMenuResumeStates(void);

u32 SaveMenu_LoadSlot(C *c)
{
    Buf buf;
    u32 local;
    s32 n;
    s32 x;
    Ent *e;
    s32 idx;
    s32 y;

    idx = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        idx = SaveMenu_SelectSlot(c, SaveMenu_GetMode(), idx);
        if (idx < 0) {
            return 0;
        }
        Text_SetPrimaryArgument(idx + 1);
        if (Obj_RunMessagePromptAndCompareChoice(c, 0xcb88, 0x40, 0, 0, 0) != 0) {
            continue;
        }
        c->cb(8);
        gSaveMenu->w2c = 1;
        local = SaveMenu_OpenMessageWindow(c, 0xcb89, 0x40);
        if (SaveMenu_ReadDirectoryBlocks(c, &buf, gSaveMenuBackupLockId) == 1) {
            SaveMenu_CloseAndHandleSlotReadError(c, &local, idx, 1);
            return 0;
        }
        n = SaveMenu_GetLatestDirectoryIndex(&buf);
        e = &buf.e[n];
        if (SaveMenu_ValidateDirectoryBlock(e, 0) == 0) {
            SaveMenu_CloseAndHandleSlotReadError(c, &local, idx, 0);
            return 0;
        }
        x = SaveMenu_FindSlotPayloadIndex(e, idx);
        if (x < 0) {
            SaveMenu_CloseAndHandleSlotReadError(c, &local, idx, 0);
            continue;
        }
        y = SaveMenu_ReadAndDecodeMainPayload(c, x, gSaveMenuSlotIoBuffer, gSaveMenuBackupLockId);
        if (y != 0) {
            if (y == 2 && x >= 0) {
                e->s[x].b[0x31] = 1;
                if (SaveMenu_WriteDirectoryBlock(c, e, n, gSaveMenuBackupLockId) == 1) {
                    SaveMenu_ShowTerminalMessage(c, 0x90a7);
                    return 4;
                }
            }
            SaveMenu_CloseAndHandleSlotReadError(c, &local, idx, y == 1);
            continue;
        }
        MI_CpuCopy8((u8 *)gSaveMenuSlotIoBuffer + 8, SaveData_GetMainBlock(), 0x3400);
        SaveMenu_SanitizeMetadataByteArrays();
        c->cb(0x1e);
        gSaveMenuReturnSceneId = e->s[x].b[0x52];
        if (SaveMenu_GetMode() == 3) {
            gSaveMenuReturnSceneId = EventScript_QueueSceneEntry(7);
        }
        Obj_CloseAndDestroy(c, &local, 0);
        gSaveMenu->w2c = 0;
        Text_SetPrimaryArgument(idx + 1);
        SaveMenu_ShowMessageAndWait(c, 0xcb8a);
        SaveMenu_SetRememberedSlotIndex(idx);
        SaveMenu_SetOperationStatus(2);
        WorldMap_ResetMenuResumeStates();
        return 1;
    }
}
