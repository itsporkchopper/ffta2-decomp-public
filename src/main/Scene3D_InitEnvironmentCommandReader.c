#include "types.h"
typedef struct { u32 *a; u32 b; } Q;
void Scene3D_InitEnvironmentCommandReader(Q *q, u32 *p)
{
    q->a = p;
    q->b = *p;
}
