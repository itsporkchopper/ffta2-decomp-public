#ifndef FFTA2_GRAPHICS_COMMAND_STORAGE_H
#define FFTA2_GRAPHICS_COMMAND_STORAGE_H

#include "types.h"

struct GraphicsCommandContext;

typedef struct {
    u32 matrixWords[16];
} GraphicsProjectionMatrix;

typedef struct {
    u32 endAndPopCommandOpcodes;
    u32 matrixPopCount;
} GraphicsCommandTrailerWords;

typedef struct {
    u32 materialCommandOpcodes;
    u32 polygonAttributes;
    u32 textureImageParameters;
    u32 paletteBaseOperand;
    u32 matrixAndBeginCommandOpcodes;
    u8 matrix[0x40];
    u32 primitiveMode;
} GraphicsCommandTemplate;

typedef struct {
    u32 forcedPolygonFogOverride;
    u32 bufferSwapPending;
    struct GraphicsCommandContext *commandContext;
    GraphicsProjectionMatrix clippedQuadProjection;
    GraphicsProjectionMatrix offsetQuadProjection;
    GraphicsProjectionMatrix projectionScratch;
    u16 toonTable[32];
    GraphicsCommandTrailerWords commandTrailer;
    GraphicsCommandTemplate commandTemplate;
    fx32 depthScaledView[12];
    GraphicsProjectionMatrix defaultProjection;
    fx32 quadView[12];
    GraphicsProjectionMatrix centeredQuadProjection;
    fx32 normalizedThirdColumn[3];
    u16 normalizedSecondColumn[3];
    u8 normalizedSecondColumnUnreferencedStorage[2];
    u16 normalizedFirstColumn[3];
    u8 normalizedFirstColumnUnreferencedStorage[2];
} GraphicsCommandStorage;

typedef char GraphicsCommandStorageSizeCheck[(sizeof(GraphicsCommandStorage) == 0x268) ? 1 : -1];
typedef char GraphicsCommandTemplateSizeCheck[(sizeof(GraphicsCommandTemplate) == 0x58) ? 1 : -1];

extern GraphicsCommandStorage gGraphicsForcedPolygonFogOverride;

#endif
