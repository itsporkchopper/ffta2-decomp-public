#include "types.h"

typedef struct { u32 w[4]; } EfxMeshVectorWords;

// linker-alias: gEfxMeshFacingReferencePositionCopiedFourthWord gEfxMeshFacingReferencePosition 0xc .bss
EfxMeshVectorWords gEfxMeshFacingReferencePosition;
