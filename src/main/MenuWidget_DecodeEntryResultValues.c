#include "types.h"
typedef struct { u32 a : 10; u32 b : 6; u32 c : 10; u32 d : 6; } P;
typedef struct {
    u8 pad[0x4c];
    u16 h4c;
    u8 b4e;
    u8 b4f;
    P p50;
    P p54;
    u8 pad2[2];
    s8 s5a, s5b, s5c, s5d;
} Src;
typedef struct { u16 v; u8 c; u8 pad; } Ent;
typedef struct {
    u16 h0;
    u16 h2;
    u8 b4;
    u8 n;
    Ent e[4];
    u8 pad[0x16 - 0x16];
} Dst;
typedef struct {
    u16 h0;
    u16 h2;
    u8 b4;
    u8 n;
    Ent e[4];
    s16 s[4];
} D2;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void MenuWidget_DecodeEntryResultValues(Src *s, D2 *d, s32 flag)
{
    if (s == 0 || d == 0) return;
    MI_CpuFill8(d, 0, 0x1e);
    d->h0 = s->h4c;
    d->h2 = s->b4e;
    d->b4 = s->b4f;
    d->n = 0;
    if (s->p50.b != 0) {
        d->e[d->n].v = s->p50.a;
        d->e[d->n].c = s->p50.b;
        d->n++;
    }
    if (s->p50.d != 0) {
        d->e[d->n].v = s->p50.c;
        d->e[d->n].c = s->p50.d;
        d->n++;
    }
    if (s->p54.b != 0) {
        d->e[d->n].v = s->p54.a;
        d->e[d->n].c = s->p54.b;
        d->n++;
    }
    if (flag != 0 && s->p54.d != 0) {
        d->e[d->n].v = s->p54.c;
        d->e[d->n].c = s->p54.d;
        d->n++;
    }
    d->s[0] = s->s5a;
    d->s[1] = s->s5b;
    d->s[2] = s->s5c;
    d->s[3] = s->s5d;
}
