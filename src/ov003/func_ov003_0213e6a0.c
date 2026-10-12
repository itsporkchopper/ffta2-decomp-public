#include "types.h"
typedef struct { s16 x; s16 y; } T;
typedef struct { u8 pad0[4]; s32 x; s32 y; u8 pad1[0x50 - 0xc]; s32 z; } P;
typedef struct {
    u8 pad0[0xd8 - 0x0]; u8 *tbl;
    u8 pad1[0xec - 0xdc]; s32 ox; s32 oy;
    u8 pad2[0x1bc - 0xf4]; P *p; P *q;
} S;
extern S *data_ov003_0213f0a0;
extern const s8 data_ov003_0213ee2c[];
extern s32 func_020d0c50(u32 a);
extern void func_ov003_0213dd74(void);
extern void func_ov003_02134d80(void);
void func_ov003_0213e6a0(void)
{
    s32 k = (func_020d0c50(0x16) == 9) ? 10 : 9;
    s32 v = data_ov003_0213ee2c[k];
    T *t = (T *)(data_ov003_0213f0a0->tbl + 8);
    data_ov003_0213f0a0->q->x = t[v].x << 12;
    data_ov003_0213f0a0->p->x = data_ov003_0213f0a0->q->x;
    data_ov003_0213f0a0->q->y = t[v].y << 12;
    data_ov003_0213f0a0->p->y = data_ov003_0213f0a0->q->y;
    data_ov003_0213f0a0->p->z = 0;
    data_ov003_0213f0a0->ox = (t[v].x + 0x80) << 12;
    data_ov003_0213f0a0->oy = 0;
    func_ov003_0213dd74();
    func_ov003_02134d80();
}
