#include "types.h"

typedef struct {
    u8 pad[6];
    u8 f6 : 1;
    u8 pad7;
} E;

typedef struct {
    u8 pad[0x128];
    E e[4];
} O;

#pragma opt_strength_reduction off
E *TextObject_AllocInlineGraphicSlot(O *o)
{
    s32 i = 0;
    goto cond;
body:
    if (o->e[i].f6 == 0) {
        o->e[i].f6 = 1;
        return &o->e[i];
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
