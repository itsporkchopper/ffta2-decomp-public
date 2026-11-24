#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { u32 f0; u32 f4; N *fl; N *ul; } L;

extern N *Heap_FindRegionByAddress(u32 a, N *n);
extern N *Pool_AllocEntryThunk(u32 a, u32 b, u32 c);
extern void Pool_FreeEntry(u32 a, N *n);
extern void func_0208632c(N *n, N **h, u32 a);
extern void DList_Remove(N *n, N **h);

s32 Heap_FreeAddress(L *l, u32 key, u32 a, u32 b)
{
    N *f;
    N *n;

    f = Heap_FindRegionByAddress(key, l->ul);
    if (f == 0) {
        return 0;
    }
    n = Pool_AllocEntryThunk(a, b, 0x14);
    n->a = f->a;
    n->sz = f->sz;
    func_0208632c(n, &l->fl, a);
    DList_Remove(f, &l->ul);
    Pool_FreeEntry(a, f);
    return 1;
}
