#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; u8 pad2[0x22c]; u32 f23c; u32 f240; u32 f244; u32 f248; } A;
extern A *gEfxResourceGroupsByType[4];
extern void *gEfxCurrentResourceGroup;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern A *Mem_AllocByCategory(u32 size, u32 z);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void func_02036744(void);
extern void func_0203887c(void);
extern void func_02028db8(void);
extern void func_0202f3bc(void);
extern void func_0202bbbc(void);

A *Efx_CreateResourceGroup(A *a)
{
    A *n;
    A *h;
    u8 t;
    if (a == 0) return 0;
    n = Mem_AllocByCategory(0x24c, 0);
    MI_CpuCopy8(a, n, 0x24c);
    t = a->type;
    h = gEfxResourceGroupsByType[t];
    if (h != 0) {
        h->prev = n;
    } else {
        h = 0;
    }
    n->next = h;
    n->prev = 0;
    gEfxResourceGroupsByType[t] = n;
    n->f23c = 0;
    n->f240 = 0;
    n->f244 = 0;
    n->f248 = 0;
    gEfxCurrentResourceGroup = n;
    data_02128f1c = (u8 *)n + 0x10;
    func_02036744();
    data_02128f34 = (u8 *)n + 0x1c;
    func_0203887c();
    data_02128b64 = (u8 *)n + 0x220;
    func_02028db8();
    data_02128b84 = (u8 *)n + 0x224;
    func_0202f3bc();
    data_02128b74 = (u8 *)n + 0x228;
    func_0202bbbc();
    return n;
}
