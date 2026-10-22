#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} G;

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 f9;
} L;

extern G *data_ov008_02139d10;
extern u8 data_ov008_02139b24[];
extern u8 data_ov008_02139b2c[];
extern void func_020a4768(void *p);
extern u32 func_020a477c(void *p);
extern u32 func_020a5354(u32 a);
extern u32 func_020a5278(void *p, u32 a, u32 b);

void func_ov008_02138e04(void)
{
    L l;
    G *g = data_ov008_02139d10;
    if (g == 0) {
        return;
    }
    func_020a4768(&l);
    l.f4 = (u32)data_ov008_02139b24;
    l.f8 = 2;
    l.f9 = 3;
    g->f0 = func_020a477c(&l);
    g->f4 = func_020a5354(3);
    g->f8 = func_020a5278(data_ov008_02139b2c, 1, 3);
}
