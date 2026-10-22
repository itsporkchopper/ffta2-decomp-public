#include "types.h"
typedef struct Ch { u8 pad[0x3d]; u8 f3d; } Ch;
extern u8 data_02123dcc[];
extern u8 data_02123dd8[];
extern Ch *func_0201a864(void *l, Ch *c);
extern void func_0201a804(void *l, Ch *c);
extern void func_0201b9cc(Ch *c);
extern void func_0201ba20(Ch *c);
Ch *func_0201ba58(s32 pri)
{
    Ch *c = func_0201a864(data_02123dcc, 0);
    if (c == 0) {
        c = func_0201a864(data_02123dd8, 0);
        if (pri < c->f3d) return 0;
        func_0201ba20(c);
    }
    func_0201a804(data_02123dcc, c);
    c->f3d = pri;
    func_0201b9cc(c);
    return c;
}
