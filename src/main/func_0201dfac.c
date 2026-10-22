#include "types.h"

typedef struct E { void (*fn)(u32); void (*fn2)(u32); u32 arg; u32 id; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
typedef struct Th { u8 b[0xc0]; } Th;
extern Q data_02125a3c[];
extern u8 data_02125e50[];
extern u8 data_027e0068[];
extern void func_02007240(void *t);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 s);
extern void func_0201def8(s32 i);
extern void func_02007034(void *t, void *fn, u32 arg, void *stk, u32 size, u32 prio);

void func_0201dfac(u32 n, ...)
{
    u32 x = *(volatile u32 *)&n;
    u32 qi = (x << 29) >> 30;
    Q *q = &data_02125a3c[qi];
    E *e = &q->e[(x << 24) >> 27];
    E *ee;
    s32 h;
    u32 s;
    if ((e->id >> 8) != (x >> 8)) return;
    if (e->fn == 0) return;
    func_02007240((data_02125e50 + qi * 0xc0));
    s = func_02008b2c();
    h = q->head;
    ee = q->e;
    if (ee[h].fn != 0) {
        ee[h].fn = 0;
        q->head = (h + 1) % 32;
    }
    func_02008b40(s);
    func_02007034((data_02125e50 + qi * 0xc0), func_0201def8, qi, data_027e0068 + (qi << 11) + 0x800, 0x800, qi + 0x14);
}
