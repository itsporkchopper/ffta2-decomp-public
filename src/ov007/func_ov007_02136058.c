#include "types.h"

extern void func_020b1cfc(u32 a, u32 b, void *fn, void *c);
extern void func_ov007_02135bf0(void);

void func_ov007_02136058(u8 v)
{
    struct {
        u8 b;
        u8 pad[3];
        u32 f4;
        u8 *p;
        u32 fc;
    } s;
    s.b = v;
    s.p = &s.b;
    func_020b1cfc(0, 0xe0, func_ov007_02135bf0, &s.f4);
}
