#include "types.h"

extern s32 gTextInlineItemIconTextureOffsetStorage[];
extern s32 gTextInlineItemIconPaletteOffsets[];
extern u8 *gTextInlineItemIconTextureBuffers[];
extern u8 *gTextInlineItemIconPaletteBuffers[];
extern struct { u32 pad0; u32 pad4; s32 f8; s32 state; u32 f10; } gTextInlineGraphicsAndWindowResumeStorage;
extern s32 ItemIcon_GetPaletteData(void);
extern void ItemIcon_StartPaletteLoad(s32 a);
extern u8 *Mem_AllocSigned(s32 a, s32 b);
extern u32 ItemIcon_StartTextureRead(s32 a, u32 b);
extern s32 ItemIcon_PollLoads(void);
extern s32 Heap_AllocById(s32 a, s32 b);
extern void GraphicsTransfer_QueueBuffer(u8 *a, s32 b, s32 c, s32 d);
extern void GraphicsTransfer_QueuePaletteBuffer(u8 *a, s32 b, s32 c, s32 d);
extern void MI_CpuCopy8(s32 a, u8 *b, s32 c);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 a, s32 b);

s32 Text_LoadInlineItemIcon(u32 a, s32 i)
{
    switch (gTextInlineGraphicsAndWindowResumeStorage.state) {
    case 0:
        if (ItemIcon_GetPaletteData() == 0) {
            gTextInlineGraphicsAndWindowResumeStorage.f8 = 1;
            ItemIcon_StartPaletteLoad(5);
        } else {
            gTextInlineGraphicsAndWindowResumeStorage.f8 = 0;
        }
        gTextInlineItemIconTextureBuffers[i] = Mem_AllocSigned(3, 0x80);
        gTextInlineGraphicsAndWindowResumeStorage.f10 = ItemIcon_StartTextureRead((s32)gTextInlineItemIconTextureBuffers[i], a);
        gTextInlineGraphicsAndWindowResumeStorage.state = 1;
        break;
    case 1:
        if (ItemIcon_PollLoads() != 0) {
            gTextInlineGraphicsAndWindowResumeStorage.state = 2;
        }
        break;
    case 2:
        gTextInlineItemIconTextureOffsetStorage[i] = Heap_AllocById(1, 0x80);
        GraphicsTransfer_QueueBuffer(gTextInlineItemIconTextureBuffers[i], gTextInlineItemIconTextureOffsetStorage[i], 0x80, 0);
        gTextInlineItemIconPaletteBuffers[i] = Mem_AllocSigned(3, 0x20);
        {
            s32 base = ItemIcon_GetPaletteData();
            MI_CpuCopy8(base + ((gTextInlineGraphicsAndWindowResumeStorage.f10 << 5) & ~1), gTextInlineItemIconPaletteBuffers[i], 0x20);
        }
        if (a == 0x27b) {
            *(u16 *)(gTextInlineItemIconPaletteBuffers[i] + 4) = 0x318c;
        }
        gTextInlineItemIconPaletteOffsets[i] = Heap_AllocById(9, 0x20);
        GraphicsTransfer_QueuePaletteBuffer(gTextInlineItemIconPaletteBuffers[i], gTextInlineItemIconPaletteOffsets[i], 0x20, 0);
        gTextInlineGraphicsAndWindowResumeStorage.state = 3;
        break;
    case 3:
        if (GraphicsTransferQueue_ContainsTransfer((s32)gTextInlineItemIconTextureBuffers[i], gTextInlineItemIconTextureOffsetStorage[i]) == 0) {
            if (GraphicsTransferQueue_ContainsTransfer((s32)gTextInlineItemIconPaletteBuffers[i], gTextInlineItemIconPaletteOffsets[i]) == 0) {
                gTextInlineGraphicsAndWindowResumeStorage.state = 4;
            }
        }
        break;
    case 4:
        gTextInlineGraphicsAndWindowResumeStorage.state = 0;
        return 1;
    }
    return 0;
}
