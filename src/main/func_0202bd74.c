#include "types.h"

extern void *func_0202bcc0(s32 idx, s32 kind, s32 size);
extern void func_02009650(void *src, void *dst, s32 n);
extern void func_0202bac0(void *o, void *p);
extern s32 data_027e1368;

typedef struct { u16 id; s8 kind; } H;

void *func_0202bd74(u8 *p, s32 n)
{
    s32 k = ((H *)p)->kind;
    u32 id = ((H *)p)->id;
    u8 *o;
    s32 n2 = n;
    o = func_0202bcc0(id, k, n2);
    if (o == 0) return 0;
    func_02009650(p + 4, o, n2);
    func_0202bac0(o, o + data_027e1368);
    return p + 4 + n2;
}
