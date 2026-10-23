#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E data_0212e4e8[];
extern void func_0208610c();
extern void func_0201ffe8();
void func_02084ca0(s32 i)
{
    E *e = &data_0212e4e8[i];
    if (e->f10 != 0) {
        func_0208610c();
        e->f10 = 0;
    }
    e->fc = 0;
    if (e->f8 != 0) {
        func_0201ffe8();
        e->f8 = 0;
    }
    e->fc = 0;
    e->f0 = 0;
    if (e->f1c != 0) {
        func_0208610c();
        e->f1c = 0;
    }
    e->f18 = 0;
    if (e->f14 != 0) {
        func_0201ffe8();
        e->f14 = 0;
    }
    e->f18 = 0;
}
