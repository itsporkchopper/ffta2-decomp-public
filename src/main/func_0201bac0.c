#include "types.h"
typedef struct Ch { u32 *f0; u8 *f4; u8 *f8; u8 pad[0x20]; u8 f2c; } Ch;
extern u8 data_02123dcc[];
extern u8 data_02123dd8[];
extern void func_0201a804(void *l, void *c);
extern void func_0201a6fc(void *l, void *c);
void func_0201bac0(Ch *c)
{
    u8 *p;
    if (c->f0 != 0) {
        *c->f0 = 0;
        c->f0 = 0;
    }
    p = c->f4;
    func_0201a804(p, c);
    c->f4 = 0;
    if (c->f8 != 0) {
        func_0201a6fc(p + 0xc, c->f8);
        *(u32 *)(c->f8 + 0xc) = 0;
        c->f8 = 0;
    }
    func_0201a804(data_02123dd8, c);
    func_0201a6fc(data_02123dcc, c);
    c->f2c = 0;
}
