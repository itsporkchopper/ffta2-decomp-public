#include "types.h"

typedef struct { u8 pad[0xc]; u8 *fc; } G1;
typedef struct { u8 pad[0x1c]; u8 *f1c; } G2;
extern G1 gItemInfoState;
extern G2 data_02132ae0;
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern s32 JobLabel_GetAtlasIndex(u32 v);
extern void TransferQueue_PushAndFree(u32 a, u8 *b, void *c, u32 d);

void ItemInfo_UploadJobLabel(u32 sel0, u32 v)
{
    u32 sel = sel0;
    u8 *buf;
    s32 t;
    u8 *g;
    buf = Mem_AllocByCategory(0x200, 0);
    MI_CpuFill8(buf, 0, 0x200);
    switch (sel) {
    case 0: sel = 0x2b00; break;
    case 1: sel = 0x2f00; break;
    case 2: sel = 0x3200; break;
    default: return;
    }
    t = JobLabel_GetAtlasIndex(v);
    g = gItemInfoState.fc + (((t >> 2) << 6) + (((u32)t << 30) >> 27)) * 0x20;
    MI_CpuCopy8(g, buf, 0x80);
    MI_CpuCopy8(g + 0x400, buf + 0x80, 0x80);
    MI_CpuCopy8(g + 0x80, buf + 0x100, 0x80);
    MI_CpuCopy8(g + 0x480, buf + 0x180, 0x80);
    TransferQueue_PushAndFree(0x23, data_02132ae0.f1c + sel, buf, 0x200);
}
