#include "types.h"

extern u32 Obj_GetStateById(u32 a);
extern u32 func_02053a58(u32 a);

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

u32 func_ov008_02134c9c(CB *p, u32 q)
{
    for (;;) {
        u32 r = Obj_GetStateById(q);
        switch (r) {
        case 7:
            return func_02053a58(q) == 0;
        case 9:
            return 0;
        default:
            break;
        }
        p->cb(1);
    }
}
