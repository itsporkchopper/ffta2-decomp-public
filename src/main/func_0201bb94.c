#include "types.h"
typedef struct Ch { u8 pad0[4]; u8 *f4; u8 pad[0x35]; u8 f3d; } Ch;
extern u8 data_02123dd8[];
extern void NNS_FndRemoveListObject(void *l, void *c);
extern void func_0201b97c(void *l, void *c);
extern void func_0201b9cc(Ch *c);
void func_0201bb94(Ch *c, u8 pri)
{
    u8 *p = c->f4;
    if (p != 0) {
        NNS_FndRemoveListObject(p, c);
        c->f4 = 0;
    }
    NNS_FndRemoveListObject(data_02123dd8, c);
    c->f3d = pri;
    if (p != 0) {
        func_0201b97c(p, c);
    }
    func_0201b9cc(c);
}
