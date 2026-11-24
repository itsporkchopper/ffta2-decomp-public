#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 k);
extern u16 func_020b68b0(s32 n);
extern s32 func_020b76ac(void *w, s32 id);
extern u32 Inventory_GetOwnedCount(s32 v);

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

u32 func_020b7728(void *w, s32 id)
{
    s32 ok = 1;

    if (!c1(w)) {
        if (!c4(w)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        return func_020b76ac(w, func_020b68b0(id));
    }
    return Inventory_GetOwnedCount(func_020b68b0(id)) & 0xff;
}
