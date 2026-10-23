#include "types.h"

extern u8 *func_020bca94(void);
extern u32 func_020b5278(void *r, s32 id);
extern u32 func_020b4e18(void *w, s32 id);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

u8 *func_020b57c4(s32 id)
{
    u8 *p = func_020bca94();
    void *r;
    s32 i;

    if (id < 0xc0 || id > 0xd1) {
        return p;
    }
    i = 0;
    goto cond;
body:
    r = (void *)func_020b5278(p, 0x4a);
    if (!isz(r)) {
        if (id == func_020b4e18(r, 3)) {
            return p;
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    return 0;
}
