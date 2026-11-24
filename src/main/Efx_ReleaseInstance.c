#include "types.h"

typedef struct B { u8 type; u8 pad[0x1d3]; struct B *next; struct B *prev; } B;
extern B *gEfxInstancesByType[4];
extern void Efx_DestroyInstance(B *n);

void Efx_ReleaseInstance(B *instanceToRelease)
{
    B *instance;
    B *nextInstance;
    u8 typeIndex;
    if (instanceToRelease == 0) return;
    typeIndex = instanceToRelease->type;
    instance = gEfxInstancesByType[typeIndex];
    goto test;
body:
    nextInstance = instance->next;
    if (instance == instanceToRelease) {
        if (instance->prev == 0) {
            gEfxInstancesByType[typeIndex] = nextInstance;
        } else {
            instance->prev->next = nextInstance;
        }
        if (instance->next != 0) {
            instance->next->prev = instance->prev;
        }
        Efx_DestroyInstance(instance);
        return;
    }
    instance = nextInstance;
test:
    if (instance != 0) goto body;
}
