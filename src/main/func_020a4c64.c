#include "types.h"
typedef struct { s32 a, b, c; } V3;
extern const V3 data_0211a964;
extern const V3 data_0211a970;
extern void func_0200523c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void func_020052a0(void *a, void *b, void *c, s32 d, void *e);
extern void func_020b2ff0(s32 a);
void func_020a4c64(void)
{
    V3 z;
    V3 v20;
    V3 v14;
    func_0200523c(0, 0xc0, 0, 0x100, 0, 0x80000, 0x1000, 1, 0);
    v20 = data_0211a964;
    v14 = data_0211a970;
    { s32 *p = (s32 *)&z; p[0] = 0; p[1] = 0; p[2] = 0; }
    func_020052a0(&z, &v14, &v20, 1, 0);
    func_020b2ff0(1);
}
