#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

void NNS_FndInitList(List *l, u16 offset)
{
    l->head = 0;
    l->tail = 0;
    l->count = 0;
    l->offset = offset;
}
