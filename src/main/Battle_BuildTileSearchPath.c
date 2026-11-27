#include "types.h"
typedef struct { u8 a, b, c, d; } Q;
typedef struct { u8 pad[0x14]; u8 mode; } S;
typedef struct { u16 h0; u8 b2; u8 b3; } E;
extern E *Battle_GetTileSearchNode();
#pragma opt_lifetimes off
s32 Battle_BuildTileSearchPath(S *s, Q *buf, s32 a, s32 b)
{
    s32 n;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    E *e;
    x = a;
    y = b;
    n = 0;
    do {
        e = Battle_GetTileSearchNode(s, x, y);
        n++;
        x = e->b2;
        y = e->b3;
    } while (e->h0 != 0);
    if (buf != 0) {
        i = n - 1;
        if (i < 0) return n;
        buf[i].b = 0xff;
        buf[i].c = a;
        buf[i].d = b;
        if (i > 0) {
            j = i - 1;
            e = Battle_GetTileSearchNode(s, a, b);
            x = e->b2;
            y = e->b3;
            do {
                e = Battle_GetTileSearchNode(s, x, y);
                buf[j].c = a;
                buf[j].d = b;
                a = x;
                b = y;
                j--;
                x = e->b2;
                y = e->b3;
                if (j < 0) break;
            } while (e->h0 != 0);
        }
    }
    if (s->mode == 3 && n > 1 && n < 3) {
        n++;
        if (buf != 0) {
            Q *p = &buf[n - 2];
            Q *q = &buf[n - 1];
            *q = *p;
            p->b = 0;
        }
    }
    return n;
}
