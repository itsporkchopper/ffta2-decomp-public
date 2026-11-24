#include "types.h"
extern void func_ov000_01ffd76c();
extern void MTX_Identity44_(void *);
extern void func_ov000_01ffd3bc(void *, u32);
extern void func_ov000_01ffd414(void *, u32);
extern void func_ov000_01ffd364(void *, u32);
extern void func_ov000_01ffdd40();
extern void func_ov000_01ffda68();
extern void func_ov000_01ffd46c();

void func_ov000_01ffe028(u32 *a, void *b, u32 c)
{
    switch (c) {
    case 0:
        func_ov000_01ffd76c(a, b);
        break;
    case 1:
        MTX_Identity44_(b);
        func_ov000_01ffd3bc(b, a[1]);
        func_ov000_01ffd414(b, a[2]);
        func_ov000_01ffd364(b, a[0]);
        break;
    case 2:
        MTX_Identity44_(b);
        func_ov000_01ffd414(b, a[2]);
        func_ov000_01ffd364(b, a[0]);
        func_ov000_01ffd3bc(b, a[1]);
        break;
    case 3:
        func_ov000_01ffdd40(a, b);
        break;
    case 4:
        func_ov000_01ffda68(a, b);
        break;
    case 5:
        func_ov000_01ffd46c(a, b);
        break;
    }
}
