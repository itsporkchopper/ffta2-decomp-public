#include "types.h"

typedef struct {
    u8 pad[0x18];
    u8 b18;
    u8 b19;
    u8 pad1a[6];
    u8 b20;
} O;

void UiImage_SetColorIndices(O *o, u8 a, u8 b, u32 c)
{
    o->b20 = c & 3;
    o->b18 = a;
    o->b19 = b;
}
