#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { u32 f0; u32 f4; N *fl; N *ul; } L;

extern N *func_0208645c(L *l, u32 s);
extern N *Pool_AllocEntryThunk(u32 a, u32 b, u32 c);
extern void func_020861ac(u32 a, N *n);
extern void DList_Append(N *n, N **h);
extern void DList_Remove(N *n, N **h);

s32 func_020864ac(L *l, u32 s, u32 a, u32 b)
{
    N *f;
    N *n;

    f = func_0208645c(l, s);
    if (f != 0) {
        n = Pool_AllocEntryThunk(a, b, 0x14);
        n->a = f->a;
        n->sz = s;
        DList_Append(n, &l->ul);
        f->a = f->a + n->sz;
        f->sz = f->sz - n->sz;
        if (f->sz == 0) {
            DList_Remove(f, &l->fl);
            func_020861ac(a, f);
        }
        return n->a;
    }
    return -1;
}
