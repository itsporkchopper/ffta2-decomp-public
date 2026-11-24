#include "types.h"

typedef struct {
    u32 a, b, c;
} T;
extern T gSceneTable[];

void func_0201f578(u32 n, u32 v)
{
    T *t = &gSceneTable[n];
    t->c = v;
}
