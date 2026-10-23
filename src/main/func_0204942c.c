#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u32 f10; } N;
typedef struct { u8 p[0xc]; N *head; } S;
extern N *func_02049404(S *s, u32 v);
extern N *func_020415ec(N *h, N *n);
extern void func_02009594(void *p, u32 v, u32 n);
void func_0204942c(S *s, u32 v)
{
    N *n = func_02049404(s, v);
    if (n == 0) return;
    s->head = func_020415ec(s->head, n);
    func_02009594(n, 0, 0x18);
}
