#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} G;

extern G *data_ov008_02139d10;
extern void func_020a2d04(u32 a);
extern void func_020a3924(u32 a);
extern void func_0201f188(void *p);

void func_ov008_02138db0(void)
{
    G *g = data_ov008_02139d10;
    if (g == 0) {
        return;
    }
    func_020a2d04(g->f4);
    func_020a2d04(g->f8);
    func_020a3924(g->f0);
    g->f0 = 0;
    func_0201f188(data_ov008_02139d10);
    data_ov008_02139d10 = 0;
}
