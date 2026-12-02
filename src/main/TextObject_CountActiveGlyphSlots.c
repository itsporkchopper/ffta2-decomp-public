#include "types.h"

typedef struct {
    u16 a;
    u16 b : 15;
    u16 f : 1;
} E;

s32 TextObject_CountActiveGlyphSlots(u8 *textObject)
{
    E *p = (E *)(textObject + 0x24);
    s32 n, i;
    i = n = 0;
    goto cond;
body:
    if (p->f) n++;
    i++;
    p++;
cond:
    if (i < 0x3e) goto body;
    return n;
}
