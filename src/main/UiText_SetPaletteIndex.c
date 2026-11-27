#include "types.h"

typedef struct {
    u8 pad[0x26];
    u8 b26;
} O;

void UiText_SetPaletteIndex(O *o, u8 v)
{
    o->b26 = v;
}
