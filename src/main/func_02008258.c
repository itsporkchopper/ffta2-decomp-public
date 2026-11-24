#include "types.h"

typedef struct B { struct B *p; struct B *n; u32 size; } B;
typedef struct { s32 size; B *free; B *used; } H;
typedef struct { s32 def; s32 count; u32 lo; u32 hi; H *heaps; } A;

extern A *data_0211ec28[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 func_02008258(u32 idx, s32 h)
{
    u32 total = 0;
    u32 s;
    A *a;
    B *b;

    s = OS_DisableInterrupts();
    a = data_0211ec28[idx];
    if (h < 0) {
        h = a->def;
    }
    b = a->heaps[h].free;
    if (b != 0) {
        do {
            total += b->size - 0x20;
            b = b->n;
        } while (b != 0);
    }
    OS_RestoreInterrupts(s);
    return total;
}
