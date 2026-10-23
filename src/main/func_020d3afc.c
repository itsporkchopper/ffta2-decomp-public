#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *func_020d3a48(void);
s8 func_020d3afc(void)
{
    return func_020d3a48()->n;
}
