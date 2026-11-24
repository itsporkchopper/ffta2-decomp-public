#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern E gResourceHeaps[];
extern E gResourceHeapSizes[];
extern char gResourceHeapEntryPools[];
extern struct { u32 f0; u32 f4; } gResourceHeapArena;
extern void DList_FreeAllToPool(void *a, void *b);
extern void func_02114074(void);
extern void Mem_FreeThunk(u32 a);
extern void func_02114698(void);
void func_0211431c(void)
{
    u8 i = 0;
    goto cond;
body:
    if (i != 4) {
        E *e = &gResourceHeaps[i];
        DList_FreeAllToPool(&e->f8, gResourceHeapEntryPools);
        DList_FreeAllToPool(&e->fc, gResourceHeapEntryPools);
        gResourceHeaps[i].f0 = 0;
        gResourceHeapSizes[i].f0 = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
    func_02114074();
    if (gResourceHeapArena.f0 != 0) {
        Mem_FreeThunk(gResourceHeapArena.f0);
        gResourceHeapArena.f0 = 0;
    }
    func_02114698();
}
