#include "dgt_hash2.h"

void DGT_Hash2Reset(DgtHash2Context *hashContext)
{
    hashContext->state[0] = 0x67452301;
    hashContext->state[1] = 0xefcdab89;
    hashContext->state[2] = 0x98badcfe;
    hashContext->state[3] = 0x10325476;
    hashContext->state[4] = 0xc3d2e1f0;
    hashContext->bitCountLow = 0;
    hashContext->bitCountHigh = 0;
    hashContext->bufferedByteCount = 0;
}
