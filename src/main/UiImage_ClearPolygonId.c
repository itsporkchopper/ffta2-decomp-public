#include "types.h"

typedef struct {
    u8 pad[0x1b];
    u8 b1b;
} O;

void UiImage_ClearPolygonId(O *o)
{
    o->b1b = 0;
}
