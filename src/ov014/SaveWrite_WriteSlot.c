#include "types.h"

typedef struct { u32 w[9]; } D;
typedef struct {
    u8 pad[4];
    u8 f4;
    u8 f5;
    s8 f6;
    s8 f7;
    D d;
} E;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    s8 fa;
    u8 padb[0x2c - 0xb];
    E e[4];
} Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

extern s32 SaveMenu_ProbeBackupCapacity(s32 a);
extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_ReadDirectoryBlocks(void *self, void *p, s32 a);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *p);
extern s32 SaveMenu_ValidateDirectoryBlock(Q *q, s32 *out);
extern s32 SaveMenu_FindSlotPayloadIndex(Q *q, s32 a);
extern s32 SaveMenu_ReadAndDecodeMainPayload(void *self, s32 a, void *b, s32 c);
extern void BitArray_Set(void *p, s32 a, s32 b);
extern u32 Rand_NextU32(s32 a);
extern s32 SaveMenu_FindFreePayloadIndex(Q *q);
extern void Text_SetPrimaryArgument(s32 a);
extern s32 SaveWrite_ShowMessageWindow(void *self, s32 a, s32 b);
extern void SaveMenu_EncodeMainPayload(void *p, void *q);
extern s32 SaveMenu_WriteEncodedMainPayload(void *self, s32 a, void *b, s32 c);
extern s32 SaveMenu_WriteDirectoryBlock(void *self, Q *q, s32 a, s32 b);
extern void Obj_CloseAndDestroy(void *self, s32 *h, s32 v);
extern void SaveMenu_SetOperationStatus(s32 a);

#pragma opt_propagation off
s32 SaveWrite_WriteSlot(void *self, u8 *p, s32 arg)
{
    s32 t;
    s32 h;
    s32 n;
    s32 idx;
    s32 r4;
    s32 r5;
    Q *q;
    u8 *r7;
    E *ent;
    s32 r11;

    if (SaveMenu_ProbeBackupCapacity(arg) < 0) return 1;
    r4 = SaveMenu_GetRememberedSlotIndex();
    if (SaveMenu_ReadDirectoryBlocks(self, p, arg) == 1) return 1;
    idx = SaveMenu_GetLatestDirectoryIndex(p);
    q = &((Q *)p)[idx];
    if (SaveMenu_ValidateDirectoryBlock(q, &t) == 0) return 1;
    r5 = SaveMenu_FindSlotPayloadIndex(q, r4);
    r7 = p + 0x35c0;
    if (SaveMenu_ReadAndDecodeMainPayload(self, r5, r7, arg) == 1) return 1;
    r7 += 8;
    BitArray_Set(r7 + 0x2694, 0x38, 1);
    r7[0x2797] = Rand_NextU32(0) % 20;
    n = SaveMenu_FindFreePayloadIndex(q);
    if (r5 >= 0) {
        q->e[r5].f5 = 1;
    }
    r11 = 0x2c * n;
    ent = (E *)((u8 *)q->e + r11);
    ent->f4 = 1;
    ent->f5 = 0;
    ent->f6 = r4;
    ent->f7 = -1;
    q->f4 += 1;
    q->fa = r4;
    Text_SetPrimaryArgument(r4 + 1);
    h = SaveWrite_ShowMessageWindow(self, 0x90a5, 0x40);
    *(D *)((u8 *)q + r11 + 0x34) = q->e[r5].d;
    SaveMenu_EncodeMainPayload(p + 0x1b8, r7);
    if (SaveMenu_WriteEncodedMainPayload(self, n, p + 0x1b8, arg) == 1) {
        Obj_CloseAndDestroy(self, &h, 0);
        return 1;
    }
    if (SaveMenu_WriteDirectoryBlock(self, q, (idx + 1) & 1, arg) == 1) {
        Obj_CloseAndDestroy(self, &h, 0);
        return 1;
    }
    Obj_CloseAndDestroy(self, &h, 0);
    SaveMenu_SetOperationStatus(0);
    return 0;
}
#pragma opt_propagation reset
