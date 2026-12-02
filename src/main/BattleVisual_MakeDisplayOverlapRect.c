#include "types.h"
typedef struct { s32 left, right, top, bottom; } DisplayOverlapRect;
typedef struct { s16 positionX, positionY; } DisplayPosition;
void BattleVisual_MakeDisplayOverlapRect(DisplayOverlapRect *overlapRect, DisplayPosition *position)
{
    overlapRect->left = position->positionX - 4;
    overlapRect->right = overlapRect->left + 8;
    overlapRect->top = position->positionY - 4;
    overlapRect->bottom = overlapRect->top + 8;
}
