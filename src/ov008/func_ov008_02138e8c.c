#include "types.h"

typedef struct {
    u32 pad8;
} Q;

typedef struct {
    u8 pad[8];
    u32 f8;
} B;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    B *fc;
    u32 f10;
    u16 f14;
} G;

extern G *data_ov008_02139d10;
extern B *func_0201db30(u32 a, void *f, u32 b, u32 c);
extern void func_ov008_02139948(void);

void func_ov008_02138e8c(u16 v)
{
    G *g = data_ov008_02139d10;
    if (g == 0) {
        return;
    }
    g->f14 = v;
    if (g->fc != 0) {
        return;
    }
    g->fc = func_0201db30(5, func_ov008_02139948, 0, 0xb1);
    g->fc->f8 = 0;
}
