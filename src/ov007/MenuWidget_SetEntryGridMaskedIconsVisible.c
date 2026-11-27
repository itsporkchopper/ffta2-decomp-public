#include "types.h"

typedef struct O { u8 pad[0x9c]; u32 a : 2; u32 f : 1; } O;
typedef struct S { u8 pad[0x720]; O *o; } S;

void MenuWidget_SetEntryGridMaskedIconsVisible(S *s, u32 v)
{
    O *o = s->o;
    if (o == 0) return;
    o->f = v;
}
