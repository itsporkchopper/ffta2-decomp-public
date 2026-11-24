#include "types.h"

extern void *Mem_AllocTailByCategory(s32 size, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_02028638(void *p, s32 a, s32 b);
extern s32 func_02028660(void *p);

typedef struct Node {
    u8 pad0[0xe0];
    u8 *d;
    struct Node *prev;
    struct Node *next;
    u8 pad1[8];
    u16 h;
    s8 b;
} Node;
typedef struct { Node *first; Node *last; } G;
typedef struct { u8 **tab; } T;
extern T *data_02128b64;
extern G *data_02128b60;

BOOL func_02029174(s32 idx, s32 unused, u16 id, s8 b, u8 s0, u8 s1)
{
    u8 *src;
    Node *n = 0;
    src = data_02128b64->tab[idx];
    if (src == 0) return 0;
    switch (src[0x9e]) {
    case 0:
        n = Mem_AllocTailByCategory(0x148, 0);
        MI_CpuFill8(n, 0, 0x148);
        break;
    case 1:
        n = Mem_AllocTailByCategory(0x194, 0);
        MI_CpuFill8(n, 0, 0x194);
        break;
    case 2:
        n = Mem_AllocTailByCategory(0x198, 0);
        MI_CpuFill8(n, 0, 0x198);
        break;
    case 3:
        n = Mem_AllocTailByCategory(0x19c, 0);
        MI_CpuFill8(n, 0, 0x19c);
        break;
    }
    if (n == 0) return 0;
    func_02028638(n, s0, s1);
    n->h = id;
    n->b = b;
    n->d = src;
    if (data_02128b60->last != 0) data_02128b60->last->next = n;
    n->prev = data_02128b60->last;
    n->next = 0;
    data_02128b60->last = n;
    if (data_02128b60->first == 0) data_02128b60->first = n;
    if (func_02028660(n) == 0) return 0;
    return 1;
}
