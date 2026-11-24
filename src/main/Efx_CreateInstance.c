#include "types.h"

typedef struct B { u8 type; u8 pad[0x1d3]; struct B *next; struct B *prev; u8 pad2[0x38]; u32 f214; } B;
extern B *gEfxInstancesByType[4];
extern void *gEfxCurrentInstance;
extern void *data_02128b60;
extern void *gEfxCurrentSequenceSlots;
extern void *data_02128b80;
extern B *Mem_AllocTailByCategory(u32 size, u32 z);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void func_02029040(void);
extern void Efx_InitSequenceContexts(void);
extern void func_0202f654(void);

B *Efx_CreateInstance(B *a)
{
    B *n;
    B *h;
    u8 t;
    if (a == 0) return 0;
    n = Mem_AllocTailByCategory(0x22c, 0);
    MI_CpuCopy8(a, n, 0x22c);
    t = a->type;
    h = gEfxInstancesByType[t];
    if (h != 0) {
        h->prev = n;
    } else {
        h = 0;
    }
    n->next = h;
    n->prev = 0;
    gEfxInstancesByType[t] = n;
    gEfxCurrentInstance = n;
    data_02128b60 = (u8 *)n + 0x38;
    func_02029040();
    gEfxCurrentSequenceSlots = (u8 *)n + 0x40;
    Efx_InitSequenceContexts();
    data_02128b80 = (u8 *)n + 0x88;
    func_0202f654();
    n->f214 = 0;
    return n;
}
