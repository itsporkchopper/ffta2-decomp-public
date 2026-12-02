#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"

void Efx_ParseResourceChunk(EfxResourceChunkHeader *chunk, s32 chunkBytes)
{
    u32 relocationBase = chunk->relocationBase;
    u32 *relocationBaseScratch = &gEfxResourceRelocationBaseScratch.relocationBase;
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
