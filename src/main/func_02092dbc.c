#include "types.h"
typedef struct { u8 valid; u8 pad[3]; u32 flags; u32 w8; } B;
typedef struct { u8 x, y, px, py; s16 cost; u16 h6; } E;
typedef struct { s32 tail; E q[256]; } T;
typedef struct { s16 h0; u8 b2, b3; u16 h4; } N;
typedef struct { s16 x, y; } D;
typedef struct { u8 pad[0x10]; u8 w; u8 h; u8 sx; u8 sy; u8 mode; u8 b15; u8 pad2[2]; u32 f18; } O;
extern const D data_0211a2fc[];
extern N *func_02092808();
extern void func_02009594();
extern s32 func_02011d18();
extern s32 func_02090384();
extern s32 func_0205d774();
extern s32 func_020428e0();
extern s32 func_020928bc();
extern E *func_02092c9c();
extern s32 func_02092cfc();
void func_02092dbc(O *o)
{
    T t;
    B b2;
    B b1;
    N cp;
    s32 v28, v24, v20;
    s32 flag;
    s32 head;
    E *e;
    N *n;
    E *r;
    s32 cost;
    s32 nx, ny;
    s32 adx, ady, dist;
    u32 d;
    u8 *p;
    s32 i;
    t.tail = 0;
    func_02009594(t.q, 0xff, 0x800);
    i = t.tail++;
    t.q[i].x = o->sx;
    t.q[i].y = o->sy;
    t.q[i].px = o->sx;
    t.q[i].py = o->sy;
    t.q[i].cost = 0;
    t.q[i].h6 = 0;
    n = func_02092808(o, t.q[i].x, t.q[i].y);
    head = 0;
    n->h0 = 0;
    n->b2 = o->sx;
    n->b3 = o->sy;
    n->h4 = head;
    if (o->f18 & 1) return;
top:
    e = &t.q[head];
    if (e->cost == -1) return;
    head++;
    if (head >= 0x100) head = 0;
    d = 0;
    p = (u8 *)o + 0x14;
    goto cond;
body:
    nx = e->x + data_0211a2fc[d].x;
    ny = e->y + data_0211a2fc[d].y;
    ady = func_02011d18(data_0211a2fc[d].y);
    adx = func_02011d18(data_0211a2fc[d].x);
    dist = adx + ady;
    if (o->mode == 2 || o->mode == 3) {
        if (adx > 1 || ady > 1) goto next;
    }
    if (nx < 0 || ny < 0 || !(nx < o->w && ny < o->h)) goto next;
    if (nx == e->px && ny == e->py) goto next;
    n = func_02092808(o, nx, ny);
    if (func_02090384(&b2, (u8)nx, (u8)ny) == 0 || b2.valid == 0) goto next;
    flag = 0;
    if (func_0205d774((u8)nx, (u8)ny) != 0) flag = 1;
    func_02090384(&b1, e->x, e->y);
    if (func_020928bc(&b2, &b1, e->x, e->y, nx, ny, p, o->f18) == 0) goto next;
    cost = e->cost + dist;
    if (!(b2.flags & 2)) goto acc;
    if (o->b15 == 4 || o->b15 == 3) goto acc;
    if (o->b15 == 2) goto acc;
    if (o->mode != 3) goto next;
acc:
    r = func_02092c9c(&t, head, nx, ny);
    if (r != 0) {
        cp.b2 = r->py;
        cp.b3 = r->px;
        cp.h4 = r->h6;
        cp.h0 = r->cost;
        v20 = func_020428e0(p, &b2);
        if (func_02092cfc(&cp, e, flag, nx, ny, cost, &data_0211a2fc[d], v20, func_020428e0(p, &b1)) == 0) goto next;
    }
    v24 = func_020428e0(p, &b2);
    if (func_02092cfc(n, e, flag, nx, ny, cost, &data_0211a2fc[d], v24, func_020428e0(p, &b1)) == 0) goto next;
    n->b2 = e->x;
    n->b3 = e->y;
    n->h0 = cost;
    v28 = func_020428e0(p, &b2);
    n->h4 = e->h6 + func_02011d18(v28 - func_020428e0(p, &b1));
    if (flag != 0) n->h4 += 0x40;
    if (t.tail >= 0x100) t.tail = 0;
    if (r == 0) r = &t.q[t.tail++];
    r->cost = cost;
    r->x = nx;
    r->y = ny;
    r->px = e->x;
    r->py = e->y;
    r->h6 = n->h4;
next:
    d++;
cond:
    if (d < 8) goto body;
    e->cost = -1;
    goto top;
}
