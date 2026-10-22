#include "types.h"

typedef struct { u8 p[0x48]; u32 f48; } G;

extern G *func_0208a404(void);
extern void func_0201ee98(s32 a);
extern void func_0201f698(s32 a);
extern void func_02113fac(void);
extern s32 func_0201f134(s32 a, s32 b, s32 c, s32 d);
extern s32 func_ov014_02133100(void *self, s32 h, u16 *out);
extern void func_02006ba0(u32 a);
extern void func_0201f188(s32 h);
extern void func_02113fc0(void);
extern void func_0201ee78(s32 a);
extern void func_0210dd04(void *self, s32 a);
extern void func_ov014_02133084(void *self, s32 a, s32 b);
extern void func_0201eb38(void);

void func_ov014_02133354(void *self)
{
    u16 w;
    G *g;
    s32 h;
    s32 r;
    g = func_0208a404();
    func_0201ee98(1);
    func_0201f698(1);
    func_02113fac();
    h = func_0201f134(5, 0x69c8, 3, 1);
    r = func_ov014_02133100(self, h, &w);
    func_02006ba0(w);
    w = 0;
    func_0201f188(h);
    func_02113fc0();
    func_0201f698(0);
    func_0201ee78(1);
    if (r != 0) {
        func_0210dd04(self, 0x90a7);
    } else {
        func_ov014_02133084(self, 0x90be, 0x48);
    }
    func_0201eb38();
    g->f48 = 0;
}
