#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[0xa]; u16 fa; } Obj;
typedef struct { s32 f0; Obj *f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u8 pad[4]; } Ent;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
extern s32 MenuGraphics_PollUnitResourceRead(u32 *, u8 *, s32, u32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(u8 *, u32 *, s32, s32);
extern void Graphics_Flip4bppTileHorizontally(u8 *);
extern void MI_CpuCopy8(void *, void *, s32);
extern s32 TransferQueue_Push(u32, u32, void *, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
#pragma opt_strength_reduction off
s32 MenuGraphics_FinishMirroredUnitBg2Images(u8 *a, u8 *b) {
    s32 i;
    s32 k;
    u8 *tgt;
    s32 r;
    u8 buf[0x280];
    u8 *blk;
    Ent *e;
    s32 j;
    r = 1;
    i = 0;
    goto cond;
body:
    e = &gMenuGraphicsFirstUnitPreviewState[i];
    blk = a + i * 0x280;
    tgt = b + i * 0x20;
    if (e->f4 == 0) goto next;
    if ((e->f4->fa & 0x100) == 0) goto next;
    if (e->f0 == 3) {
        if (MenuGraphics_PollUnitResourceRead(&e->f10, tgt, 0, e->f18) != 0) {
            MenuGraphics_CopyUnitImageFromReadBuffer(blk, &e->f18, 3, 1);
            k = 0;
            goto c1;
        b1:
            Graphics_Flip4bppTileHorizontally(blk + k * 0x20);
            k++;
        c1:
            if (k < 0x14) goto b1;
            k = 0;
            goto c2;
        b2:
            j = k * 4;
            MI_CpuCopy8(blk + (j + 3) * 0x20, buf + k * 0x80, 0x20);
            MI_CpuCopy8(blk + (j + 2) * 0x20, buf + (j + 1) * 0x20, 0x20);
            MI_CpuCopy8(blk + (j + 1) * 0x20, buf + (j + 2) * 0x20, 0x20);
            MI_CpuCopy8(blk + k * 0x80, buf + (j + 3) * 0x20, 0x20);
            k++;
        c2:
            if (k < 5) goto b2;
            MI_CpuCopy8(buf, blk, 0x280);
            TransferQueue_Push(0x16, e->f1c, blk, 0x280);
            TransferQueue_Push(0x1f, (i + 2) << 5, tgt, 0x20);
            e->f0 = 4;
        }
        r = 0;
    } else if (e->f0 == 4) {
        if (GraphicsTransferQueue_ContainsTransfer((u32)blk, e->f1c) == 0 && GraphicsTransferQueue_ContainsTransfer((u32)tgt, (i + 2) << 5) == 0) {
            e->f0 = 6;
            goto next;
        }
        r = 0;
    }
next:
    i++;
cond:
    if (i < 6) goto body;
    return r;
}
