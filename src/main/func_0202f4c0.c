#include "types.h"

typedef struct G { u8 **p; } G;
typedef struct R { u8 pad[0x220]; u16 id; u8 b222; } R;
extern G *data_02128b84;
extern void func_02030454(u8 *v);
extern R *func_02030214(s32 size, s32 z);

R *func_0202f4c0(u32 idx, u8 b, s32 size)
{
    R *r;
    G *g;
    if (idx != 0) {
        if (data_02128b84->p[idx] != 0) {
            func_02030454(data_02128b84->p[idx]);
            data_02128b84->p[idx] = 0;
        }
        goto alloc;
    }
    idx = 1;
    g = data_02128b84;
    goto c;
b:
    if (g->p[idx] != 0) goto inc;
alloc:
    r = func_02030214(size, 0);
    if (r == 0) return 0;
    r->b222 = b;
    r->id = idx;
    data_02128b84->p[idx] = (u8 *)r;
    return r;
inc:
    idx++;
c:
    if ((s32)idx < 0x80) goto b;
    return 0;
}
