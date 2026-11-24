#include "types.h"
extern void Heap_FreeById(s32 a, void *v);
void func_ov004_02133050(const char *fmt, ...) {
    Heap_FreeById(13, &fmt);
}
