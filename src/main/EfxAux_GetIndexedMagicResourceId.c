#include "types.h"

typedef struct { u32 a[4]; } T;
extern const T gEfxAuxIndexedMagicResourceIds;

u32 EfxAux_GetIndexedMagicResourceId(s32 n)
{
    T t = gEfxAuxIndexedMagicResourceIds;
    return t.a[n - 1];
}
