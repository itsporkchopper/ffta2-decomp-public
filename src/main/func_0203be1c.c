#include "types.h"
typedef struct N { struct N *next; u32 a; s32 cnt; u32 key; void *h; } N;
typedef struct { u8 pad[0x220]; void *list; } S;
extern const char data_0211c060[];
extern void func_01ff9218(void *, const char *, ...);
extern void *func_02041624(void *, u32);
extern void *func_020415d8(void *, void *);
extern N *func_0203b780(S *);
extern void *func_0201db30(u32, void *, u32, u32);
extern void func_0201dcb8(void *);
extern void func_0203b7bc(void *);
s32 func_0203be1c(S *s)
{
    u32 a;
    s32 b;
    N *n;
    func_01ff9218(s, data_0211c060, &a, &b);
    n = func_02041624(s->list, a);
    if (b != 0) {
        if (n == 0) {
            n = func_0203b780(s);
            n->key = a;
            n->cnt++;
            n->h = func_0201db30(5, func_0203b7bc, 0, 0xa9);
            *(S **)((u8 *)n->h + 8) = s;
            s->list = func_020415d8(s->list, n);
        }
    } else if (n != 0) {
        func_0201dcb8(n->h);
        n->h = 0;
        n->cnt--;
        s->list = func_02041624(s->list, (u32)n);
    }
    return 2;
}
