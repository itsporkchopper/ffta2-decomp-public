#include "types.h"

typedef struct {
    u8 pad[8];
    u32 lo : 24;
    u32 g : 2;
} O;

void UiText_SetAlignment(O *o, u32 alignment)
{
    o->g = alignment;
}
