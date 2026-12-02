#include "types.h"

typedef struct { u32 resourceIds[4]; } EfxAuxMagicResourceIds;
const EfxAuxMagicResourceIds gEfxAuxIndexedMagicResourceIds = {
    { 0x172, 0x173, 0x174, 0x175 },
};


u32 EfxAux_GetIndexedMagicResourceId(s32 n)
{
    EfxAuxMagicResourceIds efxAuxIndexedMagicResourceIds = gEfxAuxIndexedMagicResourceIds;
    return efxAuxIndexedMagicResourceIds.resourceIds[n - 1];
}
