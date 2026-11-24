#include "types.h"
extern void Heap_FreeById(s32 a, void *v);
void func_ov004_02133070(const char *fmt, ...) {
    Heap_FreeById(14, &fmt);
}
