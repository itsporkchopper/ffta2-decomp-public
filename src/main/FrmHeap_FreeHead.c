#include "types.h"

void FrmHeap_FreeHead(u32 *h)
{
    h[9] = h[6];
    h[11] = 0;
}
