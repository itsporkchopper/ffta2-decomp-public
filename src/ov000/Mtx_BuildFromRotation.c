#include "types.h"
extern void func_ov000_01ffd76c();
extern void MTX_Identity44_(void *);
extern void Mtx_RotateY(void *, u32);
extern void Mtx_RotateZ(void *, u32);
extern void Mtx_RotateX(void *, u32);
extern void func_ov000_01ffdd40();
extern void func_ov000_01ffda68();
extern void func_ov000_01ffd46c();

void Mtx_BuildFromRotation(u32 *a, void *b, u32 c)
{
    switch (c) {
    case 0:
        func_ov000_01ffd76c(a, b);
        break;
    case 1:
        MTX_Identity44_(b);
        Mtx_RotateY(b, a[1]);
        Mtx_RotateZ(b, a[2]);
        Mtx_RotateX(b, a[0]);
        break;
    case 2:
        MTX_Identity44_(b);
        Mtx_RotateZ(b, a[2]);
        Mtx_RotateX(b, a[0]);
        Mtx_RotateY(b, a[1]);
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
