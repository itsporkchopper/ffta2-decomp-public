#include "types.h"
typedef struct { s32 left, right, top, bottom; } DisplayOverlapRect;
typedef struct { s16 positionX, positionY; } DisplayPosition;
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *BattleVisual_FindActiveDisplayByKey();
extern u8 *BattleVisual_FindNextActiveDisplayByKey(u8 *);
extern void BattleVisual_MakeDisplayOverlapRect(DisplayOverlapRect *, u8 *);
extern void Rect_Union(DisplayOverlapRect *, DisplayOverlapRect *, DisplayOverlapRect *);
void BattleVisual_CalculateDisplayOverlapOffset(u8 *displayContext, DisplayPosition *position, u32 displayKey, s16 *overlapOffset)
{
    DisplayOverlapRect overlapRect, displayRect;
    u8 *firstDisplay;
    u8 *nextDisplay;
    MI_CpuFill8(overlapOffset, 0, 6);
    firstDisplay = BattleVisual_FindActiveDisplayByKey(displayContext, displayKey);
    if (firstDisplay == 0) return;
    BattleVisual_MakeDisplayOverlapRect(&overlapRect, firstDisplay + 0x20);
    nextDisplay = BattleVisual_FindNextActiveDisplayByKey(firstDisplay);
    goto cond;
body:
    BattleVisual_MakeDisplayOverlapRect(&displayRect, nextDisplay + 0x20);
    Rect_Union(&overlapRect, &overlapRect, &displayRect);
    nextDisplay = BattleVisual_FindNextActiveDisplayByKey(nextDisplay);
cond:
    if (nextDisplay != 0) goto body;
    if (overlapRect.left >= position->positionX) return;
    if (overlapRect.right <= position->positionX) return;
    if (overlapRect.top >= position->positionY) return;
    if (overlapRect.bottom > position->positionY) { overlapOffset[1] = overlapRect.top - position->positionY - 16; return; }
    return;
}
