#include "types.h"
typedef struct { s32 p; s16 x; s16 y; u8 pad[2]; u8 selectedDirection; u8 f; } O;
extern void SpriteFrame_DrawAtFullAlpha(s32 frameSet, u16 frameId, s16 x, s16 y, s32 drawZ, s32 flags, s32 c, s32 polygonId);
void BattleVisual_DrawDirectionCursor(O *cursorState)
{
    u16 f;
    f = cursorState->selectedDirection == 0 ? cursorState->f + 2 : 5;
    SpriteFrame_DrawAtFullAlpha(cursorState->p, f, cursorState->x - 0x10, cursorState->y + 6, 0x1000, 1, 0, 0x16);
    f = cursorState->selectedDirection == 2 ? cursorState->f + 2 : 5;
    SpriteFrame_DrawAtFullAlpha(cursorState->p, f, cursorState->x + 0x10, cursorState->y + 6, 0x1000, 3, 0, 0x16);
    f = cursorState->selectedDirection == 1 ? cursorState->f : 4;
    SpriteFrame_DrawAtFullAlpha(cursorState->p, f, cursorState->x - 0x10, cursorState->y - 6, 0x1000, 1, 0, 0x16);
    f = cursorState->selectedDirection == 3 ? cursorState->f : 4;
    SpriteFrame_DrawAtFullAlpha(cursorState->p, f, cursorState->x + 0x10, cursorState->y - 6, 0x1000, 3, 0, 0x16);
}
