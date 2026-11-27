#include "types.h"
typedef struct { s32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u8 pad[4]; } Ent;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } P;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
extern struct { u8 pad[0x1c]; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern struct { u8 pad[0x18]; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, s32);
extern s32 MenuGraphics_PollUnitResourceRead(u32 *, u32, s32, u32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(u8 *, u32 *, s32, s32);
extern void Graphics_Flip4bppTileHorizontally(u8 *);
extern void MI_CpuCopy8(void *, void *, s32);
extern s32 TransferQueue_Push(u32, u32, void *, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(P *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollMirroredUnitPreviewLoads(u8 *a, u32 b) {
    u8 buf[0x280];
    P p;
    s32 r;
    s32 i;
    s32 k;
    Ent *e;
    s32 j;
    r = 1;
    i = 0;
    goto cond;
body:
    {
        e = &gMenuGraphicsFirstUnitPreviewState[i];
        if (e->f0 == 2) {
            r = 0;
            goto next;
        }
        if (e->f0 == 3) {
            if (e->f10 == 0) {
                e->f18 = MenuGraphics_BeginUnitResourceRead(e->f4, &e->f10, &e->f14, 0);
            } else if (MenuGraphics_PollUnitResourceRead(&e->f10, b, 0, e->f18) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(a, &e->f18, 3, 1);
                k = 0;
                goto c1;
            b1:
                Graphics_Flip4bppTileHorizontally(a + k * 0x20);
                k++;
            c1:
                if (k < 0x14) goto b1;
                k = 0;
                goto c2;
            b2:
                {
                    j = k * 4;
                    MI_CpuCopy8(a + (j + 3) * 0x20, buf + k * 0x80, 0x20);
                    MI_CpuCopy8(a + (j + 2) * 0x20, buf + (j + 1) * 0x20, 0x20);
                    MI_CpuCopy8(a + (j + 1) * 0x20, buf + (j + 2) * 0x20, 0x20);
                    MI_CpuCopy8(a + k * 0x80, buf + (j + 3) * 0x20, 0x20);
                }
                k++;
            c2:
                if (k < 5) goto b2;
                MI_CpuCopy8(buf, a, 0x280);
                TransferQueue_Push(0x16, e->f1c, a, 0x280);
                TransferQueue_Push(0x1f, (i + 2) << 5, (void *)b, 0x20);
                e->f0 = 4;
            }
            r = 0;
            goto next;
        }
        if (e->f0 == 4) {
            if (GraphicsTransferQueue_ContainsTransfer((u32)a, e->f1c) != 0) goto next;
            if (GraphicsTransferQueue_ContainsTransfer(b, (i + 2) << 5) != 0) goto next;
            e->f0 = 5;
            if (i >= 5) goto next;
            if (gMenuGraphicsFirstUnitPreviewState[(u32)(i + 1)].f0 != 1) goto next;
            gMenuGraphicsFirstUnitPreviewState[(u32)(i + 1)].f0 = 2;
            p.f4 = ((Ent *)((u8 *)gMenuGraphicsFirstUnitPreviewState + 4))[(u32)(i + 1)].f0;
            p.f8 = gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c + 0x1680;
            p.fc = gMenuGraphicsUnitStripObjPaletteResource.f18 + 0xa0;
            MenuGraphics_QueueUnitResourceTransfers(&p);
        }
    }
next:
    i++;
cond:
    if (i < 6) goto body;
    return r;
}
