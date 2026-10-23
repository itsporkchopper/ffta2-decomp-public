#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 p[0x11]; u32 f44, f48, f4c, f50, f54, f58, f5c; } G;
extern G data_0212f054;
extern u32 data_0212f098[];
extern void func_02009594(void *, u32, u32);
extern void *func_02086094(u32, u32);
#define ALLOC_ALL(L) i = 0; \
    goto c##L; \
b##L: \
    if (data_0212f098[i] != 0) { \
        data_0212f054.p[i] = (u32)func_02086094(i, data_0212f098[i] * 0x14); \
        func_02009594((void *)data_0212f054.p[i], 0, data_0212f098[i] * 0x14); \
    } \
    i++; \
c##L: \
    if (i < 0x11) goto b##L;
void func_020a0c84(u32 mode) {
    u8 i;
    func_02009594(&data_0212f054, 0, 0x88);
    switch (mode) {
    default:
        data_0212f054.f50 = 0x80;
        data_0212f054.f54 = 0x40;
        ALLOC_ALL(A)
        return;
    case 2:
    case 3:
        data_0212f054.f50 = 0x80;
        data_0212f054.f54 = 0x80;
        data_0212f054.f5c = 0x40;
        ALLOC_ALL(B)
        return;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        data_0212f054.f50 = 0x40;
        data_0212f054.f54 = 0x80;
        data_0212f054.f5c = 0x40;
        ALLOC_ALL(C)
        return;
    }
}
