#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } O;
typedef struct { u8 pad[0x1bc]; O *a; O *b; u8 pad2[0x2d8 - 0x1c4]; s32 r; } G;
extern G *data_ov003_0213f0a0;
extern s32 func_ov003_02139c14(float a, float b, float c, float d);

void func_ov003_02139cd8(void)
{
    O *a = data_ov003_0213f0a0->a;
    O *b = data_ov003_0213f0a0->b;
    float w = a->x;
    float x = a->y;
    float y = b->x;
    float z = b->y;
    data_ov003_0213f0a0->r = func_ov003_02139c14(w, x, y, z);
}
