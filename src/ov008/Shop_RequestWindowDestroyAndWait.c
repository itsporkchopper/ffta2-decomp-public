#include "types.h"

extern void UiObj_RequestDestroy(void *p);
extern BOOL UiObj_TestRegistryAbsence(void *p);

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

void Shop_RequestWindowDestroyAndWait(void **p, CB *q)
{
    void *h = *p;
    if (h == 0) {
        return;
    }
    UiObj_RequestDestroy(h);
    do {
        q->cb(1);
    } while (UiObj_TestRegistryAbsence(h) == 0);
    *p = 0;
}
