#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 b4[0x58 - 4];
    void *p58;
    u8 pad5c[0x70 - 0x5c];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[4];
    void *p10;
    u8 pad14[4];
    void *p18;
    u8 pad1c[0x145 - 0x1c];
    u8 pad145[3];
    s8 b148;
} G;

extern G data_ov011_02143ca8;
extern s32 func_0203edf8(void *, void *, void *);
extern void func_0201f188(void *);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009650(void *, void *, s32);
extern void func_02040580(void *, void *, void *, s32);

s32 func_ov011_02142c84(void) {
    G *g = &data_ov011_02143ca8;
    Ent *e = &g->e8[((s8 *)g)[0x145] + 1];
    s32 v;
    void *buf;
    s32 sg, m;
    if (e->p58 == 0) return 1;
    v = func_0203edf8(g->p10, e->p58, &buf);
    if (v == 0) return 0;
    if (g->p18 != 0) {
        func_0201f188(g->p18);
        g->p18 = 0;
    }
    m = v; sg = v < 0 ? 0 : (m = v, 1);
    g->p18 = func_0201f134(3, m >= 0 ? m : -m, 2, sg);
    g->b148 = -2;
    func_02009650(buf, g->p18, v);
    func_02040580(g->p10, e->p58, g->p18, 0);
    return 1;
}
