#include "types.h"
typedef struct { u16 a, b, c; } Pt;
typedef struct {
    u8 pad[0x10];
    s16 x, y, z;
    s16 px, py, pz;
    s16 qx, qy, qz;
} N;
extern void func_02092058(void *a, void *b);
extern s32 func_0208fb5c(void *a);
void func_02103e10(N *n)
{
    if (n->px == n->qx && n->py == n->qy && n->pz == n->qz) return;
    func_02092058(&n->x, &n->qx);
    n->z += func_0208fb5c(&n->qx);
    *(Pt *)&n->px = *(Pt *)&n->qx;
}
