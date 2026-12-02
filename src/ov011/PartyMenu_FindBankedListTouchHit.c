#include "types.h"

typedef struct { u8 pad[0x218]; u8 *st; } Obj;

extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);

s16 PartyMenu_FindBankedListTouchHit(Obj *o, u32 flags)
{
    u8 *st = o->st;
    u8 touchX;
    u8 touchY;
    if (flags & 5) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            s32 r = HitRects_FindAt(st + 0x40, touchX, touchY, 4);
            if (r != -1) {
                return r;
            }
        }
    }
    return -1;
}
