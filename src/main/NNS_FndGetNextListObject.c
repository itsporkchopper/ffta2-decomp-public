#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct {
    u8 *prev;
    u8 *next;
} Link;

u8 *NNS_FndGetNextListObject(List *list, u8 *obj)
{
    if (obj == 0) {
        return list->head;
    }
    return ((Link *)(obj + list->offset))->next;
}
