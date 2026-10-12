#include "types.h"
typedef struct {
    u8 pad[0x804];
    u8 size;
    u8 head;
    u8 tail;
    u8 count;
} R;
extern s32 func_01ff92cc(R *r);
extern u32 _s32_div_f(u32 a, u32 b);
u32 func_01ff9534(R *r)
{
    if (func_01ff92cc(r) != 0) {
        return 0;
    }
    r->tail = (r->tail + 1) % r->size;
    r->count++;
    return 1;
}
