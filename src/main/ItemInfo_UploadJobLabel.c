#include "types.h"

typedef struct { u8 pad[0xc]; u8 *sharedGraphicsData; } ItemInfoGraphicsView;
typedef struct { u8 pad[0x1c]; u8 *textureOffset; } SpriteResourceView;
extern ItemInfoGraphicsView gItemInfoState;
extern SpriteResourceView gItemInfoSpriteLoad;
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern s32 JobLabel_GetAtlasIndex(u32 v);
extern void TransferQueue_PushAndFree(u32 a, u8 *b, void *c, u32 d);

void ItemInfo_UploadJobLabel(u32 labelSlotIndex, u32 jobLabelId)
{
    u32 sel = labelSlotIndex;
    u8 *labelTexture;
    s32 atlasIndex;
    u8 *atlasLabel;
    labelTexture = Mem_AllocByCategory(0x200, 0);
    MI_CpuFill8(labelTexture, 0, 0x200);
    switch (sel) {
    case 0: sel = 0x2b00; break;
    case 1: sel = 0x2f00; break;
    case 2: sel = 0x3200; break;
    default: return;
    }
    atlasIndex = JobLabel_GetAtlasIndex(jobLabelId);
    atlasLabel = gItemInfoState.sharedGraphicsData + (((atlasIndex >> 2) << 6) + (((u32)atlasIndex << 30) >> 27)) * 0x20;
    MI_CpuCopy8(atlasLabel, labelTexture, 0x80);
    MI_CpuCopy8(atlasLabel + 0x400, labelTexture + 0x80, 0x80);
    MI_CpuCopy8(atlasLabel + 0x80, labelTexture + 0x100, 0x80);
    MI_CpuCopy8(atlasLabel + 0x480, labelTexture + 0x180, 0x80);
    TransferQueue_PushAndFree(0x23, gItemInfoSpriteLoad.textureOffset + sel, labelTexture, 0x200);
}
