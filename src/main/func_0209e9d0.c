#include "types.h"
typedef struct { u8 b0, b1; } Q;
extern Q *EventScript_GetSceneLoadParameters(void);
extern void func_02023f58(u32 a, u32 b);
s32 func_0209e9d0(void *s, u8 *a) {
    s32 x, f;
    Q *q = EventScript_GetSceneLoadParameters();
    x = a[2];
    f = (x & 1) == 0;
    if (q->b1 != 0) func_02023f58(f, ((x >> 1) & 1) == 0);
    return 0x10;
}
