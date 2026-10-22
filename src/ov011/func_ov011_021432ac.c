#include "types.h"

typedef struct {
    u8 pad0[0x70];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[0x18 - 0xc];
    void *p18;
    u8 pad1c[0x145 - 0x1c];
    s8 b145;
} G;

extern G data_ov011_02143ca8;
extern void func_ov011_021429fc(Ent *);
extern void func_0201f188(void *);

void func_ov011_021432ac(void) {
    G *g = &data_ov011_02143ca8;
    Ent *e = g->e8;
    s32 i = 0;
    goto cond;
body:
    func_ov011_021429fc(e);
    i++;
    e++;
cond:
    if (i < g->b145) goto body;
    if (g->e8 != 0) {
        func_0201f188(g->e8);
        g->e8 = 0;
    }
    if (g->p18 != 0) {
        func_0201f188(g->p18);
        g->p18 = 0;
    }
}
