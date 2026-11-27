#include "types.h"
extern void Efx_ParseResourceCommand(void *p, s32 q);
typedef struct { u16 chunkClass; u16 pad; u32 relocationBase; } M;
extern u32 gEfxResourceRelocationBaseScratch;
void Efx_ParseResourceChunk(M *chunk, s32 chunkBytes)
{
    u32 relocationBase = chunk->relocationBase;
    u32 *relocationBaseScratch = &gEfxResourceRelocationBaseScratch;
    *relocationBaseScratch = relocationBase;
    switch (chunk->chunkClass) {
    case 0x100:
        Efx_ParseResourceCommand(chunk, chunkBytes);
        break;
    case 0x101:
    case 0x102:
    case 0x103:
        break;
    }
}
