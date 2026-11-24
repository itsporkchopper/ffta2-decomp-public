#include "types.h"

typedef struct {
    u8 pad[4];
    u16 *f4;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern s32 func_ov013_021361cc(void);
extern void DC_InvalidateRange(void *p, u32 n);
extern G data_ov013_0213f5c0;

s32 func_ov013_021361e8(void)
{
    s32 r = func_ov013_021361cc();
    if (r != 0) return r;
    DC_InvalidateRange(data_ov013_0213f5c0.p->f4, 2);
    return (*data_ov013_0213f5c0.p->f4 <= 1) ? 3 : 0;
}
