#include "types.h"

typedef struct { u32 a; u32 b; u16 c; u16 d; } G;
extern G *data_02128f1c;

void Efx_InitializeResourceNodeList(void) {
    data_02128f1c->a = 0;
    data_02128f1c->b = 0;
    data_02128f1c->c = 0;
    data_02128f1c->d = 0;
}
