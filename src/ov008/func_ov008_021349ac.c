#include "types.h"

extern void UiObj_RequestDestroy(void *p);
extern BOOL func_020b204c(void *p);

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

void func_ov008_021349ac(void **p, CB *q)
{
    void *h = *p;
    if (h == 0) {
        return;
    }
    UiObj_RequestDestroy(h);
    do {
        q->cb(1);
    } while (func_020b204c(h) == 0);
    *p = 0;
}
