#include "types.h"

typedef struct B { u8 type; u8 pad[0x1cf]; struct B *owner; struct B *next; struct B *prev; } B;
extern B *gEfxInstancesByType[4];
extern void Efx_DestroyInstance(B *n);

void Efx_ReleaseInstancesByResourceGroup(B *a)
{
    B *n;
    B *nx;
    u8 t;
    if (a == 0) return;
    t = a->type;
    n = gEfxInstancesByType[t];
    goto test;
body:
    nx = n->next;
    if (n->owner == a) {
        if (n->prev == 0) {
            gEfxInstancesByType[t] = nx;
        } else {
            n->prev->next = nx;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        Efx_DestroyInstance(n);
    }
    n = nx;
test:
    if (n != 0) goto body;
}
