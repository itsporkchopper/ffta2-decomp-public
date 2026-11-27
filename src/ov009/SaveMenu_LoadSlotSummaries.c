#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w[9];
} D;

typedef struct {
    u32 flag;
    D d;
} Ent;

typedef struct {
    u8 pad[0x1c];
    u32 w1c;
    u32 w20;
    u8 pad24[0x1ec - 0x24];
    Ent ent[3];
} G;

typedef struct {
    u8 pad0[0xa];
    s8 b0a;
    u8 pad0b[0x2c - 0xb];
    struct { u8 pad[8]; D d; } s[4];
    u8 padend[0xdc - 0x2c - 4 * 0x2c];
} E;

extern G *gSaveMenu;
extern u8 gSaveMenuBackupLockId[];

extern s32 SaveMenu_ReadDirectoryBlocks(C *c, void *buf, void *p);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *buf);
extern s32 SaveMenu_ValidateDirectoryBlock(void *e, s32 *out);
extern s32 SaveMenu_FindSlotPayloadIndex(void *e, s32 a);
extern void SaveMenu_SetRememberedSlotIndex(s32 a);
extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

#pragma opt_strength_reduction off
void SaveMenu_LoadSlotSummaries(C *self, s32 *out)
{
    s32 a;
    s32 b;
    E *e;
    s32 zero;
    s32 i;
    G *g;
    s32 local;

    e = (E *)((u8 *)gSaveMenu + 0x34);
    i = 0;
    *out = i;
    zero = i;
    goto c1;
b1:
    gSaveMenu->ent[i].flag = zero;
    i++;
c1:
    if (i < 3) goto b1;
    if (SaveMenu_ReadDirectoryBlocks(self, e, gSaveMenuBackupLockId) == 1) {
        gSaveMenu->w20 = 0;
        gSaveMenu->w1c = 1;
        *out = 4;
        return;
    }
    e += SaveMenu_GetLatestDirectoryIndex(e);
    if (SaveMenu_ValidateDirectoryBlock(e, &local) == 0) {
        if (local == 3) {
            *out = 3;
        }
        SaveMenu_SetRememberedSlotIndex(0);
        gSaveMenu->w20 = 0;
        gSaveMenu->w1c = 1;
        return;
    }
    a = SaveMenu_FindSlotPayloadIndex(e, 0);
    b = SaveMenu_FindSlotPayloadIndex(e, 1);
    g = gSaveMenu;
    if (a < 0) {
        g->ent[0].flag = 0;
        MI_CpuFill8(&g->ent[0].d, 0, 0x24);
    } else {
        g->ent[0].flag = 1;
        g->ent[0].d = e->s[a].d;
        ((u8 *)g)[0x201] = 0;
    }
    g = gSaveMenu;
    if (b < 0) {
        g->ent[1].flag = 0;
        MI_CpuFill8(&g->ent[1].d, 0, 0x24);
    } else {
        g->ent[1].flag = 1;
        g->ent[1].d = e->s[b].d;
        ((u8 *)g)[0x229] = 0;
    }
    if (SaveMenu_GetRememberedSlotIndex() < 0) {
        s32 v = e->b0a;
        if (v >= 2) v = 0;
        if (v == 0) {
            if (a < 0) v = 1;
        }
        if (v == 1) {
            if (b < 0) v = 0;
        }
        SaveMenu_SetRememberedSlotIndex(v);
    }
    gSaveMenu->w1c = 1;
    gSaveMenu->w20 = SaveMenu_GetRememberedSlotIndex();
}
