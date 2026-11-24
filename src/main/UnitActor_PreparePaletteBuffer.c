#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetProperty(void *o, u32 k);
extern u32 UnitActor_GetSourcePalette(void *s, void *n, u32 *out);
extern u32 Mem_AllocHeap6(u32 a, u32 b);
extern void func_0205ed58(void *s, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

typedef struct {
    u8 pad[0xe4];
    u32 e4;
    u32 e8;
    u16 ec;
    u8 pad2[0xf4 - 0xee];
    u8 f4;
} N;

static inline BOOL chk(void *n)
{
    return (Unit_GetProperty(UnitActor_GetUnit(n), 8) & 0x20) != 0;
}

u32 UnitActor_PreparePaletteBuffer(void *s, N *n)
{
    u32 tmp;
    u32 ret = 1;
    u32 r, t;
    if (chk(n)) return 1;
    r = UnitActor_GetSourcePalette(s, n, &tmp);
    if (r == 0) return 0;
    if (n->e4 == 0) {
        n->ec = r;
        t = tmp;
        n->e8 = t;
        n->e4 = Mem_AllocHeap6(r, t);
        n->f4 |= 0x40;
    } else if (n->ec = r, n->e8 != tmp) {
        n->e8 = tmp;
        n->f4 |= 0x40;
        ret |= 2;
    }
    if (n->ec != 0) {
        func_0205ed58(s, n);
        UnitActor_BindPaletteOverrideThunk(n);
    }
    return ret;
}
