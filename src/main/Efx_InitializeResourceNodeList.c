#include "types.h"

typedef struct { u32 a; u32 b; u16 c; u16 d; } G;
extern G *gEfxCurrentResourceNodeListPointerStorage;

void Efx_InitializeResourceNodeList(void) {
    gEfxCurrentResourceNodeListPointerStorage->a = 0;
    gEfxCurrentResourceNodeListPointerStorage->b = 0;
    gEfxCurrentResourceNodeListPointerStorage->c = 0;
    gEfxCurrentResourceNodeListPointerStorage->d = 0;
}
