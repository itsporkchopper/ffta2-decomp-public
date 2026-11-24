#include "types.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);
extern u32 func_0205ebac(void *o, void *n, u32 *out);
extern void func_0205ed58(void *o, void *n);
extern void func_0205e924(void *n);

typedef struct N {
    struct N *next;
    u8 pad[0xe8 - 4];
    u32 e8;
} N;

void func_0205ece8(u8 *o, u32 x)
{
    u32 tmp;
    u32 *p;
    N *n;
    n = *(N **)(o + 0x25a0);
    p = &tmp;
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(n, x);
    if (x != 0) {
        if (func_0205ebac(o, n, p) != 0) {
            n->e8 = tmp;
        }
        func_0205ed58(o, n);
        func_0205e924(n);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
