#include "types.h"

extern void Efx_RequestHandleRelease(void *);

void func_ov003_021371ec(u16 *a) {
    Efx_RequestHandleRelease(*(void **)(a + 8));
    a[0] = 0;
}
