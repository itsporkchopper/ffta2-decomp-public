#include "types.h"

typedef struct {
    u8 pad[0x1b];
    u8 b1b;
    u8 pad1c[5];
    u8 b21;
} O;

extern u8 UiImage_NextPolygonId(void);
extern u8 func_ov000_01ffcf68(void);

void UiImage_UpdatePolygonId(O *o)
{
    if (o->b21 & 0x10) {
        o->b1b = UiImage_NextPolygonId();
        return;
    }
    o->b1b = func_ov000_01ffcf68();
}
