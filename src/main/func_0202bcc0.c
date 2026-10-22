#include "types.h"

extern void func_02030454(void *p);
extern void *func_02030214(s32 size, s32 a);

typedef struct { u8 pad[0x42]; u16 id; u8 kind; } O;
typedef struct { O **tab; } G;
extern G *data_02128b74;

O *func_0202bcc0(s32 idx, s32 kind, s32 size)
{
    O *o;
    if (idx != 0) {
        if (data_02128b74->tab[idx] != 0) {
            func_02030454(data_02128b74->tab[idx]);
            data_02128b74->tab[idx] = 0;
        }
    } else {
        idx = 1;
        goto cond;
body:
        if (data_02128b74->tab[idx] != 0) goto next;
    }
    o = func_02030214(size, 0);
    if (o == 0) return 0;
    o->kind = kind;
    o->id = idx;
    data_02128b74->tab[idx] = o;
    return o;
next:
    idx++;
cond:
    if (idx < 0x80) goto body;
    return 0;
}
