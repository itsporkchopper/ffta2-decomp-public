#include "types.h"

extern s32 data_021299c4[];
extern s32 data_021299bc[];
extern u8 *data_021299b4[];
extern u8 *data_021299ac[];
extern struct { u32 pad0; u32 pad4; s32 f8; s32 state; u32 f10; } data_02129998;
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
    switch (data_02129998.state) {
    case 0:
        if (ItemIcon_GetPaletteData() == 0) {
            data_02129998.f8 = 1;
            ItemIcon_StartPaletteLoad(5);
        } else {
            data_02129998.f8 = 0;
        }
        data_021299b4[i] = Mem_AllocSigned(3, 0x80);
        data_02129998.f10 = ItemIcon_StartTextureRead((s32)data_021299b4[i], a);
        data_02129998.state = 1;
        break;
    case 1:
        if (ItemIcon_PollLoads() != 0) {
            data_02129998.state = 2;
        }
        break;
    case 2:
        data_021299c4[i] = Heap_AllocById(1, 0x80);
        GraphicsTransfer_QueueBuffer(data_021299b4[i], data_021299c4[i], 0x80, 0);
        data_021299ac[i] = Mem_AllocSigned(3, 0x20);
        {
            s32 base = ItemIcon_GetPaletteData();
            MI_CpuCopy8(base + ((data_02129998.f10 << 5) & ~1), data_021299ac[i], 0x20);
        }
        if (a == 0x27b) {
            *(u16 *)(data_021299ac[i] + 4) = 0x318c;
        }
        data_021299bc[i] = Heap_AllocById(9, 0x20);
        GraphicsTransfer_QueuePaletteBuffer(data_021299ac[i], data_021299bc[i], 0x20, 0);
        data_02129998.state = 3;
        break;
    case 3:
        if (GraphicsTransferQueue_ContainsTransfer((s32)data_021299b4[i], data_021299c4[i]) == 0) {
            if (GraphicsTransferQueue_ContainsTransfer((s32)data_021299ac[i], data_021299bc[i]) == 0) {
                data_02129998.state = 4;
            }
        }
        break;
    case 4:
        data_02129998.state = 0;
        return 1;
    }
    return 0;
}
