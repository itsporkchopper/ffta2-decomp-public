#include "types.h"
typedef struct { u8 pad[0x388]; u32 v[8]; } M;
BOOL PXI_IsCallbackReady(u32 a, u32 b) {
    M *m = (M *)0x27ffc00;
    return (m->v[b] & (1 << a)) != 0;
}
