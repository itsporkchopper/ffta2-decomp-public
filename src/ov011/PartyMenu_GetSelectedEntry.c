#include "types.h"

typedef struct {
    u8 pad[0x6c];
    void **p6c;
} Obj;

void *PartyMenu_GetSelectedEntry(u8 *self) {
    Obj *o = *(Obj **)(self + 0x84);
    if (o->p6c != 0) {
        return *o->p6c;
    }
    return 0;
}
