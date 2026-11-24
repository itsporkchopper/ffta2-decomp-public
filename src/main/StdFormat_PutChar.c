#include "types.h"

typedef struct Buf {
    u32 n;
    u8 *p;
} Buf;

void StdFormat_PutChar(Buf *b, u8 c)
{
    if (b->n != 0) {
        *b->p = c;
        b->n--;
    }
    b->p++;
}
