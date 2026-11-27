#include "types.h"
typedef struct {
    u8 pad[0x28];
    void *f28;
    u32 f2c;
} O;
extern u32 UiElement_ApplyImageListAttributes(void *a, u32 n, u32 m, u32 v);
u32 UiElement_ApplyStoredImageListAttributes(O *o, u32 a, u32 b)
{
    if (o == 0) {
        return 0xff;
    }
    return UiElement_ApplyImageListAttributes(o->f28, o->f2c, a, b);
}
