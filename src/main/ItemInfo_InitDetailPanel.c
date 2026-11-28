#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0xc]; u16 scrollPosition; u16 panelY; } ItemInfoDetailPositionPrefixView;
extern ItemInfoDetailPositionPrefixView gItemInfoDetailPanel;
extern s32 gItemInfoDetailTextHandles[];

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);

void ItemInfo_InitDetailPanel(void)
{
    s32 textIndex;
    MI_CpuFill8(&gItemInfoDetailPanel, 0, 0x50);
    gItemInfoDetailPanel.scrollPosition = 0x180;
    gItemInfoDetailPanel.panelY = 0x60;
    textIndex = 0;
    goto c;
b:
    gItemInfoDetailTextHandles[textIndex] = -1;
    ((u16 *)(gItemInfoDetailTextHandles + 10))[textIndex] = -1;
    textIndex++;
c:
    if (textIndex < 10) goto b;
}
