#include "types.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(u8 *a, u32 b, u32 c, u32 d);
extern void Touch_SuppressRelease(void);
void MenuWidget_MapTouchHitToPadInput(u8 *a, u16 *p, u16 *q, u16 v)
{
    u32 f;
    u8 buf[2];
    u8 *b;

    f = Touch_GetFlags();
    b = a;
    if (b == 0 || (b = *(u8 **)(b + 0xf4)) == 0) return;
    if ((f & 0xc) == 0) return;
    if (Touch_GetPos(buf + 1, buf) == 0) return;
    if (HitRects_FindAt(b + 0x84, buf[1], buf[0], 2) < 0) return;
    if (f & 4) {
        *p = v;
        *q = *p;
    } else {
        *q = v;
    }
    Touch_SuppressRelease();
}
