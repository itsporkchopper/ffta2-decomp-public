#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    void *p;
} G;

extern G data_ov013_0213f5c0;

void *func_ov013_021361bc(void)
{
    return data_ov013_0213f5c0.p;
}
