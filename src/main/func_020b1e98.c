#include "types.h"

typedef struct {
    u8 pad[0x78];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 pad2 : 8;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

extern void func_020b133c(void *p);
extern void func_020b199c(void *p);
extern void func_0201f188(void *p);

void func_020b1e98(O *o)
{
    if (o == 0) {
        return;
    }
    func_020b133c((u8 *)o + 0x24);
    func_020b199c(o);
    if (o->b1 == 0) {
        return;
    }
    if (o->busy != 0) {
        o->busy = 0;
        o->id = 0;
    } else {
        func_0201f188(o);
    }
}
