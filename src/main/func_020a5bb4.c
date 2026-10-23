#include "types.h"
typedef struct { u8 pad[0x2e0]; void *key; u8 pad2[0x2f4 - 0x2e4]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *data_0213050c;
u32 func_020a5bb4(void *k)
{
    G *t;
    u8 i;
    if (k == 0) return 0;
    i = 0;
    t = data_0213050c;
    goto cond;
body:
    if (t->b[i].key == k) return i;
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
