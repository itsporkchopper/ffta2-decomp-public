#include "types.h"
typedef struct { u8 pad[0xb]; u8 b; u8 c; } O;
void BattleVisual_UpdateDirectionCursorBlink(O *o)
{
    o->c++;
    if (o->c < 0x10) {
        return;
    }
    o->c = 0;
    o->b++;
    if (o->b >= 2) {
        o->b = 0;
    }
}
