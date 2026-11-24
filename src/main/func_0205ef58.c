#include "types.h"

extern void func_0205ef90(void *n);
extern void UnitActor_RebuildPaletteBuffer(void *self, void *n);

typedef struct N { struct N *next; } N;

void func_0205ef58(u8 *self)
{
    N *n;
    n = *(N **)(self + 0x25a0);
    goto cond;
body:
    func_0205ef90(n);
    UnitActor_RebuildPaletteBuffer(self, n);
    n = n->next;
cond:
    if (n != 0) goto body;
}
