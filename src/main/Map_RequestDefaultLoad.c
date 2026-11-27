#include "types.h"
extern void Map_RequestLoad(void *a, void *b);
void Map_RequestDefaultLoad(void *a)
{
    Map_RequestLoad(a, 0);
}
