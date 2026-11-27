#include "types.h"
typedef struct { u16 f0; u8 f2, f3; u32 f4; u16 f8; u8 pad[10]; } E;
typedef struct { u8 hdr[0x14]; E e[1]; } T;
typedef struct {
    u16 f0;
    u8 p2[2];
    u8 f4;
    u8 p5[2];
    u8 f7;
    u8 p8[4];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, rest : 23; } fl;
    u8 p10[0x20 - 0x10];
    u8 f20[0xd4 - 0x20];
    u32 fd4, fd8;
    u8 pdc[4];
    u16 fe0, fe2;
    u8 pe4[0xf4 - 0xe4];
    void *ff4;
    u8 pf8[0x104 - 0xf8];
    u32 f104;
    u8 p108[8];
    u8 f110[0x1a8 - 0x110];
    u16 fa8, faa;
    u8 pac[0x1ac - 0x1ac];
    u32 f1ac, f1b0, f1b4, f1b8, f1bc, f1c0, f1c4;
    u8 f1c8[4];
} G;
extern struct { G *p; s32 a; s32 b; } gMapControl;
extern T *gMapControlData;
extern s32 gMapDataArchiveIndex, gMapTextureArchiveIndex, gMapPaletteArchiveIndex;
extern u8 gMapCtrlAsyncPath[], gMapDataIndexAsyncPath[], gMapTextureIndexAsyncPath[], gMapPaletteIndexAsyncPath[], gMapDataEntryPathFormatStorage[], gMapDataArchivePath[], gMapTextureEntryPathFormatStorage[], gMapAlternateTextureArchivePathStorage[], gMapTextureDataArchivePath[], gMapPaletteEntryPathFormatStorage[], gMapPaletteDataArchivePath[];
extern s32 FileEntry_QueueAllocatedRead(void *, s32, s32, void *);
extern s32 FileEntry_PollFourLoadRecords(void *);
extern s32 FileEntry_QueuePackedAllocatedRead();
extern s32 TransferQueue_QueueNextChunk();
extern void OS_SPrintf(void *, void *, ...);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
extern void Mem_Free(void *);
extern void Map_InitializeResourceSectionsAndAnimations(void *, u32);
extern s32 Scene3D_InitializeEnvironmentContext(void *, u32, void *);
extern s32 Scene3D_IsEnvironmentReadyToActivate(void);
extern void Map_InitializeTileBoundsAndHighlightGrid(void *, void *);
extern void Map_FindInitialCursorTile(void *);
extern void Scene3D_ActivateEnvironmentIfReady(void);

static inline void fr(void *p) { if (p) Mem_Free(p); }

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
static inline s32 idle(G *g, s32 r4)
{
    return (FileEntry_PollFourLoadRecords(g->f1c8) == 0) ? 1 : r4;
}

s32 Map_StepResourceLoadState(void)
{
    s32 r4 = 0;
    s32 r5, r6;
    u8 b90[0x40];
    u8 b50[0x40];
    u8 b10[0x40];
    s32 vc;
    s32 v8;
    if (gMapControl.p == 0) return 1;
    switch (gMapControl.p->f0) {
    case 0:
        if (gMapControl.a != 0) gMapControl.p->f0 = 2;
        if ((void *)gMapControlData == 0) gMapControlData = (T *)FileEntry_QueueAllocatedRead(gMapControl.p->f1c8, 6, (s32)gMapCtrlAsyncPath, 0);
        if ((void *)gMapControlData != 0) gMapControl.p->f0 = 1;
        break;
    case 1:
        if (idle(gMapControl.p, r4) == 0) {
            r4 = 1;
        } else {
            gMapControl.a = 1;
            gMapControl.p->f0 = 2;
        }
        break;
    case 2:
        r4 = 1;
        break;
    case 3:
        r5 = r4;
        r6 = r4;
        if (gMapControl.b != 0) {
            if (gMapControl.p->fl.b8 != 0) gMapControl.p->f0 = 6;
            else gMapControl.p->f0 = 5;
        } else {
            if (gMapDataArchiveIndex == 0) gMapDataArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.p->f1c8, r4, (s32)gMapDataIndexAsyncPath, (void *)r4);
            if (gMapDataArchiveIndex != 0) r4 = 1;
            if (gMapTextureArchiveIndex == 0) gMapTextureArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.p->f1c8, 0, (s32)gMapTextureIndexAsyncPath, 0);
            if (gMapTextureArchiveIndex != 0) r5 = 1;
            if (gMapPaletteArchiveIndex == 0) gMapPaletteArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.p->f1c8, 0, (s32)gMapPaletteIndexAsyncPath, 0);
            if (gMapPaletteArchiveIndex != 0) r6 = 1;
            if (r4 != 0 && r5 != 0 && r6 != 0) gMapControl.p->f0 = 4;
            r4 = 1;
        }
        break;
    case 4:
        if (idle(gMapControl.p, r4) != 0) {
            gMapControl.b = 1;
            if (gMapControl.p->fl.b8 != 0) gMapControl.p->f0 = 6;
            else gMapControl.p->f0 = 5;
        } else {
            r4 = 1;
        }
        break;
    case 5:
        if (gMapControl.p->f1bc != 0) {
            if (idle(gMapControl.p, r4) == 0) r4 = 1;
            else gMapControl.p->f0 = 6;
        } else {
            r6 = gMapControl.p->fa8;
            OS_SPrintf(b90, gMapDataEntryPathFormatStorage, r6);
            r5 = (s32)gMapControl.p;
            gMapControl.p->f1bc = FileEntry_QueuePackedAllocatedRead(((G *)r5)->f1c8, 6, gMapDataArchiveIndex, gMapDataArchivePath, r6, 0);
        }
        break;
    case 6:
        if (gMapControl.p->f1c0 != 0) {
            if (idle(gMapControl.p, r4) == 0) r4 = 1;
            else gMapControl.p->f0 = 7;
        } else {
            r5 = r4;
            r6 = r4;
            goto c6;
        l6:
            r5 += gMapControlData->e[r6].f2;
            r6++;
        c6:
            if (r6 < ((volatile G *)gMapControl.p)->fa8) goto l6;
            OS_SPrintf(b50, gMapTextureEntryPathFormatStorage, r5);
            r6 = (s32)gMapControl.p;
            if (((G *)r6)->fl.b8 != 0) {
                gMapControl.p->f1c0 = FileEntry_QueuePackedAllocatedRead(((G *)r6)->f1c8, 5, gMapTextureArchiveIndex, gMapAlternateTextureArchivePathStorage, r5, &vc);
            } else {
                gMapControl.p->f1c0 = FileEntry_QueuePackedAllocatedRead(((G *)r6)->f1c8, 6, gMapTextureArchiveIndex, gMapTextureDataArchivePath, r5, &vc);
            }
            gMapControl.p->fd8 = vc;
        }
        break;
    case 7:
        if (gMapControl.p->f1c4 != 0) {
            if (idle(gMapControl.p, r4) == 0) r4 = 1;
            else gMapControl.p->f0 = 8;
        } else {
            s32 i;
            r5 = r4;
            i = r4;
            goto c7;
        l7:
            r5 += gMapControlData->e[i].f3;
            i++;
        c7:
            if (i < ((volatile G *)gMapControl.p)->fa8) goto l7;
            if (gMapControl.p->f4 < (*(T * volatile *)&gMapControlData)->e[i].f3) r5 += gMapControl.p->f4;
            OS_SPrintf(b10, gMapPaletteEntryPathFormatStorage, r5);
            r6 = (s32)gMapControl.p;
            gMapControl.p->f1c4 = FileEntry_QueuePackedAllocatedRead(((G *)r6)->f1c8, 5, gMapPaletteArchiveIndex, gMapPaletteDataArchivePath, r5, &v8);
            gMapControl.p->fe2 = v8;
        }
        break;
    case 8:
        gMapControl.p->f1b0 = 0;
        gMapControl.p->f1b8 = 0;
        gMapControl.p->f1ac = gMapControlData->e[gMapControl.p->fa8].f4;
        gMapControl.p->f0 = 9;
        break;
    case 9:
        if (gMapControl.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.p->f1b0, gMapControl.p->f1b4) != 0) { r4 = 1; break; }
        }
        gMapControl.p->f1b0 = gMapControl.p->f1c0 + gMapControl.p->f1b8;
        gMapControl.p->f1b4 = gMapControl.p->fd4 + gMapControl.p->f1b8;
        if (TransferQueue_QueueNextChunk(0, gMapControl.p->fd4, gMapControl.p->f1c0, gMapControl.p->f1ac, &gMapControl.p->f1b8) != 0) {
            gMapControl.p->f1b8 = 0;
            gMapControl.p->faa = gMapControlData->e[gMapControl.p->fa8].f8;
            gMapControl.p->f0 = 10;
        }
        break;
    case 10:
        if (gMapControl.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.p->f1b0, gMapControl.p->f1b4) != 0) { r4 = 1; break; }
        }
        gMapControl.p->f1b0 = gMapControl.p->f1c4 + gMapControl.p->f1b8;
        gMapControl.p->f1b4 = gMapControl.p->fe0 + gMapControl.p->f1b8;
        if (TransferQueue_QueueNextChunk(1, gMapControl.p->fe0, gMapControl.p->f1c4, gMapControl.p->faa, &gMapControl.p->f1b8) != 0) {
            gMapControl.p->f0 = 11;
        }
        break;
    case 11:
        if (gMapControl.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.p->f1b0, gMapControl.p->f1b4) != 0) { r4 = 1; break; }
        }
        if (gMapControl.p->f1c0 != 0) { fr((void *)gMapControl.p->f1c0); gMapControl.p->f1c0 = 0; }
        if (gMapControl.p->f1c4 != 0) { fr((void *)gMapControl.p->f1c4); gMapControl.p->f1c4 = 0; }
        gMapControl.p->f1b0 = 0;
        if (gMapControl.p->fl.b8 == 0) {
            gMapControl.p->f0 = 12;
        } else {
            gMapControl.p->f0 = 0x10;
            r4 = 1;
            gMapControl.p->fl.b8 = 0;
        }
        break;
    case 12:
        Map_InitializeResourceSectionsAndAnimations(gMapControl.p->f20, gMapControl.p->f1bc);
        gMapControl.p->f0 = 13;
        break;
    case 13:
        gMapControl.p->fl.b5 = Scene3D_InitializeEnvironmentContext(gMapControl.p->f110, gMapControl.p->f104, &gMapControl.p->f4) & 1;
        if (gMapControl.p->fl.b5 != 0) gMapControl.p->f0 = 14;
        else gMapControl.p->f0 = 15;
        break;
    case 14:
        if (Scene3D_IsEnvironmentReadyToActivate() == 0) {
            r4 = 1;
        } else {
            gMapControl.p->f0 = 15;
        }
        break;
    case 15:
        Map_InitializeTileBoundsAndHighlightGrid((u8 *)gMapControl.p + 0x10, gMapControl.p->ff4);
        Map_FindInitialCursorTile((u8 *)gMapControl.p + 7);
        if (gMapControl.p->fl.b5 != 0) Scene3D_ActivateEnvironmentIfReady();
        r4 = 1;
        gMapControl.p->f0 = 0x10;
        break;
    default:
        break;
    }
    return r4;
}
