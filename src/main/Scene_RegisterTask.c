#include "types.h"

typedef struct {
    u32 a, b, c;
} T;
extern T gSceneTable[];
extern T data_021260dc[];

void Scene_RegisterTask(u32 n, u32 a, u32 b)
{
    gSceneTable[n].a = a;
    data_021260dc[n].a = b;
}
