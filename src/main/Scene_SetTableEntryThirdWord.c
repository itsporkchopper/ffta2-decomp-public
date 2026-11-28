#include "types.h"

typedef struct {
    u32 a, b, c;
} T;
extern T gSceneTable[];

void Scene_SetTableEntryThirdWord(u32 n, u32 v)
{
    T *t = &gSceneTable[n];
    t->c = v;
}
