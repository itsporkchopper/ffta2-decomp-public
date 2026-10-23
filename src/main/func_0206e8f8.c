#include "types.h"
typedef struct E { struct E *next; struct E *prev; u8 pad[8]; u8 kind; u8 val; u16 fl; u16 arg; } E;
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_020622f8(s32 a, s32 b);
extern s32 func_02040740(void);
extern s32 func_02064d9c(u8 *a);
extern s32 func_020624c8(u8 *a);
extern s32 func_020591cc(u8 *a);
extern s32 func_020591ac(u8 *a);
extern E *func_02064358(u8 *a, u8 *b);
extern s32 func_0206de38(s32 a, s32 b, s32 c);
extern s32 func_02011d18(s32 a);
extern s32 func_0206de14(s32 a);
extern u8 data_0211a188[];

s32 func_0206e8f8(s32 a, s32 b, s32 c)
{
    u8 *h;
    s32 r6;
    E *e, *n;
    s32 r9, r10;

    h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return 0;
    func_020622f8(a, 0);
    if (func_02040740() != 0) return 0;
    if (b == func_02064d9c(h)) return 0;
    r6 = func_020624c8(h);
    n = *(E **)(h + 0xc4);
    if (n == 0) goto none;
    for (;;) {
        if (n->next == 0) break;
        n = n->next;
    }
    for (;;) {
        if (n == 0) {
        none:
            r9 = func_020591cc(h);
            r10 = func_020591ac(h);
            break;
        }
        if (n->kind == 0 || n->kind == 4) {
            u16 f = n->fl;
            r6 = n->arg;
            r9 = (f & 2) != 0;
            r10 = (f & 4) != 0;
            break;
        }
        n = n->prev;
    }
    if (c == 0) {
        e = func_02064358(func_020672ec() + 0x1b8 + 0x9c00, h);
        e->kind = 0;
        e->arg = r6;
        e->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 ? 4 : 0));
        e->val = b;
    } else {
        s32 p, last, q, step, x, y;
        p = func_0206de38(0, func_02064d9c(h), 1);
        last = func_0206de38(p, b, 1);
        q = func_0206de38(p, b, -1);
        x = func_02011d18(last - p);
        y = func_02011d18(q - p);
        if (x < y) {
            step = 1;
        } else {
            step = -1;
            last = q;
        }
        p += step;
        for (;;) {
            e = func_02064358(func_020672ec() + 0x1b8 + 0x9c00, h);
            e->kind = 0;
            e->arg = r6;
            e->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 ? 4 : 0));
            e->val = data_0211a188[func_0206de14(p)];
            if (p == last) break;
            e = func_02064358(func_020672ec() + 0x1b8 + 0x9c00, h);
            e->kind = 5;
            e->arg = c;
            e->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 ? 4 : 0));
            p += step;
        }
    }
    return 1;
}
