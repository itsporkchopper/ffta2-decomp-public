#include "types.h"
typedef struct {
    u8 pad[0x804];
    u8 size;
    u8 head;
    u8 tail;
    u8 count;
} R;
u32 GraphicsTransferQueue_PopReadEntry(R *r)
{
    if (r->count == 0) {
        return 0;
    }
    r->head = (r->head + 1) % r->size;
    r->count--;
    return 1;
}
