#include "types.h"

typedef struct B { u8 type; u8 pad1; u16 pad2; u16 handleLow; u16 handleHigh; u8 pad[0x1cc]; struct B *next; } B;
extern B *gEfxInstancesByType[4];

B *Efx_FindInstance(B *prototype)
{
    B *instance;
    u16 handleLow;
    if (prototype == 0) return 0;
    handleLow = prototype->handleLow;
    instance = gEfxInstancesByType[prototype->type];
    if (instance != 0) {
        goto test;
body:
        if (instance->handleLow == handleLow && instance->handleHigh == prototype->handleHigh) return instance;
        instance = instance->next;
test:
        if (instance != 0) goto body;
    }
    return 0;
}
