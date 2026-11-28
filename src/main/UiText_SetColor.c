#include "types.h"

typedef struct {
    u8 pad[0x24];
    u16 h24;
} O;

void UiText_SetColor(O *o, u16 color)
{
    o->h24 = color;
}
