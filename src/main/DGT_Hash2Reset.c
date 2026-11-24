#include "types.h"

typedef struct { u32 f[8]; } H;

void DGT_Hash2Reset(H *h)
{
    h->f[0] = 0x67452301;
    h->f[1] = 0xefcdab89;
    h->f[2] = 0x98badcfe;
    h->f[3] = 0x10325476;
    h->f[4] = 0xc3d2e1f0;
    h->f[5] = 0;
    h->f[6] = 0;
    h->f[7] = 0;
}
