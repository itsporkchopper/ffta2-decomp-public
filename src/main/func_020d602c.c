#include "types.h"
typedef struct {
    u32 b0 : 5;
    s32 f5 : 1;
    s32 f6 : 1;
} Fl;
typedef struct {
    u8 p0[0x40];
    Fl f40;
    u8 f44;
} G;
typedef struct { u16 c; u8 p[0x2de]; u16 a; } R;
extern G *data_021315e4;
extern s32 func_020d3d18(void);
extern void func_020d52e0(void);
extern void func_020d4be0(void);
void func_020d602c(void)
{
    R *r;
    G *g;
    if (func_020d3d18() == 0) {
        return;
    }
    g = data_021315e4;
    if (g->f44 != 5) {
        return;
    }
    if (g->f40.f5 == 0) {
        if (g->f40.f6 == 0) {
            return;
        }
    }
    if (g->f40.f5 != 0) {
        func_020d52e0();
    }
    r = (R *)0x4000060;
    r->c = (r->c & ~0x3000) | 4;
    r->a = 0;
    r->c = (r->c & ~0x3000) | 8;
    if (data_021315e4->f40.f6 == 0) {
        return;
    }
    func_020d4be0();
}
