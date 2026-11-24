#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

extern List *func_0201a8f8(void *n);
extern void NNS_FndRemoveListObject(List *l, void *n);

void func_0201a99c(void *n)
{
    NNS_FndRemoveListObject(func_0201a8f8(n), n);
}
