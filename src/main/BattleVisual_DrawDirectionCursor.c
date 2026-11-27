#include "types.h"
typedef struct { s32 p; s16 x; s16 y; u8 pad[2]; u8 d; u8 f; } O;
extern void SpriteFrame_DrawAtFullAlpha(s32 p, u16 f, s16 x, s16 y, s32 a, s32 b, s32 c, s32 e);
void BattleVisual_DrawDirectionCursor(O *o)
{
    u16 f;
    f = o->d == 0 ? o->f + 2 : 5;
    SpriteFrame_DrawAtFullAlpha(o->p, f, o->x - 0x10, o->y + 6, 0x1000, 1, 0, 0x16);
    f = o->d == 2 ? o->f + 2 : 5;
    SpriteFrame_DrawAtFullAlpha(o->p, f, o->x + 0x10, o->y + 6, 0x1000, 3, 0, 0x16);
    f = o->d == 1 ? o->f : 4;
    SpriteFrame_DrawAtFullAlpha(o->p, f, o->x - 0x10, o->y - 6, 0x1000, 1, 0, 0x16);
    f = o->d == 3 ? o->f : 4;
    SpriteFrame_DrawAtFullAlpha(o->p, f, o->x + 0x10, o->y - 6, 0x1000, 3, 0, 0x16);
}
