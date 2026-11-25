#include "types.h"

typedef struct UiScrollbarInitAccess { s32 z; u8 pad4[4]; u8 height; u8 visibleCount; s16 totalCount; s16 position; } UiScrollbarInitAccess;
typedef struct UiScrollbarSourceAccess { u8 pad0[0x68c]; u8 totalCount, visibleCount, b68e, b68f; u8 pad690[9]; u8 height; } UiScrollbarSourceAccess;
extern void MI_CpuFill8(void *, u32, u32);

#pragma opt_propagation off
void UiScrollbar_InitDrawInfo(UiScrollbarInitAccess *drawInfo, UiScrollbarSourceAccess *source)
{
    u32 defaultZ;
    MI_CpuFill8(drawInfo, 0, 0x10);
    defaultZ = -300;
    drawInfo->z = defaultZ;
    if (source == 0) {
        drawInfo->position = defaultZ >> 16;
        return;
    }
    drawInfo->height = source->height;
    drawInfo->totalCount = source->totalCount;
    drawInfo->visibleCount = source->visibleCount;
    drawInfo->position = source->b68e - source->b68f;
}
