#include "types.h"

typedef struct B { u8 type; u8 pad[0x1cf]; struct B *resourceGroup; struct B *next; struct B *prev; } B;
extern B *gEfxInstancesByType[4];
extern void Efx_DestroyInstance(B *n);

void Efx_ReleaseInstancesByResourceGroup(B *resourceGroup)
{
    B *instance;
    B *nextInstance;
    u8 typeIndex;
    if (resourceGroup == 0) return;
    typeIndex = resourceGroup->type;
    instance = gEfxInstancesByType[typeIndex];
    goto test;
body:
    nextInstance = instance->next;
    if (instance->resourceGroup == resourceGroup) {
        if (instance->prev == 0) {
            gEfxInstancesByType[typeIndex] = nextInstance;
        } else {
            instance->prev->next = nextInstance;
        }
        if (instance->next != 0) {
            instance->next->prev = instance->prev;
        }
        Efx_DestroyInstance(instance);
    }
    instance = nextInstance;
test:
    if (instance != 0) goto body;
}
