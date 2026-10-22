#include "types.h"
typedef struct G G;
struct G { u8 pad0[0x40]; void (*f40)(G *); u8 pad44[0x114 - 0x44]; u32 f114; };
extern G data_02120b20;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(u32);
void func_0201048c(void) {
    G *g = &data_02120b20;
    u32 irq;
    for (;;) {
        irq = func_02008b2c();
        while ((g->f114 & 8) == 0) {
            func_020072d4(0);
        }
        func_02008b40(irq);
        g->f40(g);
    }
}
