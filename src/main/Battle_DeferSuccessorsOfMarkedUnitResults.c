#include "types.h"

typedef struct N {
    u8 pad[0x1a];
    u8 f1a;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} N;

extern u32 func_0207b998(void *);
extern u32 func_0207b9a0(void *, u32);
extern u32 List_Remove(u32, u32);
extern u32 List_Append(u32, u32);

void Battle_DeferSuccessorsOfMarkedUnitResults(u8 *a)
{
    u8 *p;
    u32 cur;
    u32 head;
    u32 nx;
    p = a;
    head = 0;
    cur = func_0207b998(p);
    goto cond;
body:
    nx = func_0207b9a0(p, cur);
    if (((N *)cur)->b6 && nx != 0) {
        *(u32 *)(p + 0x3c) = List_Remove(*(u32 *)(p + 0x3c), nx);
        head = List_Append(head, nx);
        nx = func_0207b9a0(p, cur);
    }
    cur = nx;
cond:
    if (cur != 0) goto body;
    if (head == 0) return;
    ((N *)head)->f1a |= 0x10;
    *(u32 *)(p + 0x3c) = List_Append(*(u32 *)(p + 0x3c), head);
}
