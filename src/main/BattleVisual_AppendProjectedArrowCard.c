#include "types.h"

typedef struct { u8 b0, b1; u16 h2; s16 a, b, c; } E;
typedef struct { u16 f0; u16 n; u32 pad; E e[1]; } S;
typedef struct { u16 a, b, c; } T;
extern void Map_ProjectWorldPositionVector(void *dst, void *src);

void BattleVisual_AppendProjectedArrowCard(S *s, u16 a, u16 b, u16 c, u8 p5, u16 p6, u8 p7)
{
    E *e;
    s32 i;
    T t;

    if (s->n + 1 > 0x20) return;
    t.b = b;
    t.c = c;
    t.a = a;
    e = &s->e[s->n];
    Map_ProjectWorldPositionVector(&e->a, &t);
    i = 0;
    goto cond;
body:
    if (e->c == s->e[i].c) {
        e->c++;
        i = 0;
    }
    i++;
cond:
    if (i < s->n) goto body;
    s->n++;
    e->h2 = p6;
    e->b1 = p5;
    e->b0 = p7;
}
