#include "types.h"
typedef struct {
    u32 b0 : 3;
    u32 f3 : 1;
    u32 f4 : 1;
} Fl;
typedef struct {
    u8 p0[0x40];
    Fl f40;
} G;
extern G *data_021315e4;
extern s32 func_020d3d18(void);
void func_020d6224(s32 w, u8 v)
{
    if (func_020d3d18() == 0) {
        return;
    }
    switch (w) {
    case 1:
        data_021315e4->f40.f3 = v;
        return;
    case 2:
        data_021315e4->f40.f4 = v;
        return;
    }
}
