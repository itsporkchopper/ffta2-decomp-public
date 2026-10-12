#include "types.h"

typedef struct { u8 pad0[0x972]; s8 sel; u8 pad1[0x8d98-0x973]; s8 tbl[16]; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G data_ov004_0213e0c8;
extern void func_020d0c50(s32);
extern void func_020e89b4(void);
extern s32 func_020e8a70(void);
extern void func_ov004_02136d24(s32, s32, s32, s32, s32);

void func_ov004_0213cfc4(void)
{
    func_020d0c50(0x16);
    func_020e89b4();
    if (func_020e8a70() == 0) return;
    {
        G *g = &data_ov004_0213e0c8;
        D *d = g->d;
        s32 k = d->sel;
        func_ov004_02136d24(*(s32 *)(g->p + 0x88), 0, 3, k, d->tbl[k]);
    }
}
