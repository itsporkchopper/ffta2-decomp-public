#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; u8 b2; u8 b3; } R;
typedef struct { u8 p[0x29]; u8 b29; } C;
typedef struct { u8 lo : 3; } P;
extern R *func_020f21b8(u32 id);
extern s32 func_020f2330(R *r);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
extern void *SystemData_GetTable(s32 n);
extern C *func_020cb288(u32 id);
void func_020f50bc(u32 id, P *p)
{
    R *r = func_020f21b8(id);
    if (func_020f2330(r) == 0) return;
    MI_CpuCopy8(&r->b3, p, 1);
    if (SystemData_GetTable(11) == 0) return;
    p->lo = func_020cb288(id)->b29;
}
