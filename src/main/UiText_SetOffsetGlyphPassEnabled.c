#include "types.h"

typedef struct {
    u8 pad[8];
    u32 lo : 23;
    u32 f : 1;
    u32 g : 2;
} O;

void UiText_SetOffsetGlyphPassEnabled(O *o, BOOL v)
{
    o->f = (v != 0);
}
