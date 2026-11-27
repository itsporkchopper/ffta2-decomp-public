#include "types.h"

typedef struct {
    u8 pad[0x15];
    u8 b15;
} D;

typedef struct {
    D *d;
} O;

u8 UiImage_GetDescriptorTextureRectIndex(O *o)
{
    return o->d->b15;
}
