#include "graphics_transfer_operation.h"

/* The texture and clear operations interpret some register operands as signed. */
extern void GraphicsTransfer_LoadTexture(s32 source, s32 offset, s32 byteCount);
extern void GraphicsTransfer_LoadTexturePaletteWithOverride(s32 source, s32 offset, s32 byteCount);
extern void GraphicsTransfer_LoadClearImageColor(u32 source, u32 b, u32 byteCount);
extern void GraphicsTransfer_LoadClearImageDepth(u32 source, u32 b, u32 byteCount);
extern void GX_LoadBG0Char(u32 source, u32 b, u32 c);
extern void GX_LoadBG1Char(u32 source, u32 b, u32 c);
extern void GX_LoadBG2Char(u32 source, u32 b, u32 c);
extern void GX_LoadBG3Char(u32 source, u32 b, u32 c);
extern void GX_LoadBG0Scr(u32 source, u32 b, u32 c);
extern void GX_LoadBG1Scr(u32 source, u32 b, u32 c);
extern void GX_LoadBG2Scr(u32 source, u32 b, u32 c);
extern void GX_LoadBG3Scr(u32 source, u32 offset, u32 byteCount);
extern void GraphicsTransfer_LoadMainBg2Tilemap(u32 source, u32 b, u32 c);
extern void GraphicsTransfer_LoadOrClearMainBg3Tilemap(s32 source, u32 offset, u32 byteCount);
extern void GX_LoadOBJPltt(u32 source, u32 offset, u32 byteCount);
extern void GX_LoadBGPltt(u32 src, u32 dst, u32 size);
extern void GraphicsTransfer_LoadMainObjExtendedPalette(u32 source, u32 offset, u32 byteCount);
extern void GraphicsTransfer_LoadMainBgExtendedPalette(u32 source, u32 offset, u32 byteCount);
extern void GX_LoadOAM(u32 source, u32 offset, u32 byteCount);
extern void GX_LoadOBJ(u32 source, u32 offset, u32 byteCount);
extern void GXS_LoadBG0Char(u32 source, u32 destinationByteOffset, u32 byteCount);
extern void GXS_LoadBG1Char(u32 source, u32 b, u32 c);
extern void GXS_LoadBG2Char(u32 source, u32 destinationByteOffset, u32 byteCount);
extern void GXS_LoadBG3Char(u32 source, u32 b, u32 c);
extern void GXS_LoadBG0Scr(u32 source, u32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG1Scr(u32 source, u32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG2Scr(u32 source, u32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG3Scr(u32 source, u32 destinationOffset, u32 byteCount);
extern void GraphicsTransfer_LoadSubBg2Tilemap(u32 source, u32 destinationOffset, u32 byteCount);
extern void GraphicsTransfer_LoadSubBg3Tilemap(u32 source, u32 destinationOffset, u32 byteCount);
extern void GXS_LoadOBJPltt(u32 source, u32 destinationOffset, u32 byteCount);
extern void GXS_LoadBGPltt(u32 src, u32 dst, u32 size);
extern void GraphicsTransfer_LoadSubObjExtendedPalette(u32 source, u32 offset, u32 byteCount);
extern void GraphicsTransfer_LoadSubBgExtendedPalette(u32 source, u32 offset, u32 byteCount);
extern void GXS_LoadOAM(u32 source, u32 b, u32 n);
extern void GXS_LoadOBJ(u32 source, u32 b, u32 c);
extern void GraphicsTransfer_CopyMappedTexturePaletteBytes(u32 source, u32 destination, u32 byteCount);

const GraphicsTransferOperation gGraphicsTransferOperations[] = {
    (GraphicsTransferOperation)GraphicsTransfer_LoadTexture,
    (GraphicsTransferOperation)GraphicsTransfer_LoadTexturePaletteWithOverride,
    GraphicsTransfer_LoadClearImageColor,
    GraphicsTransfer_LoadClearImageDepth,
    GX_LoadBG0Char,
    GX_LoadBG1Char,
    GX_LoadBG2Char,
    GX_LoadBG3Char,
    GX_LoadBG0Scr,
    GX_LoadBG1Scr,
    GX_LoadBG2Scr,
    GX_LoadBG3Scr,
    GraphicsTransfer_LoadMainBg2Tilemap,
    (GraphicsTransferOperation)GraphicsTransfer_LoadOrClearMainBg3Tilemap,
    GX_LoadOBJPltt,
    GX_LoadBGPltt,
    GraphicsTransfer_LoadMainObjExtendedPalette,
    GraphicsTransfer_LoadMainBgExtendedPalette,
    GX_LoadOAM,
    GX_LoadOBJ,
    GXS_LoadBG0Char,
    GXS_LoadBG1Char,
    GXS_LoadBG2Char,
    GXS_LoadBG3Char,
    GXS_LoadBG0Scr,
    GXS_LoadBG1Scr,
    GXS_LoadBG2Scr,
    GXS_LoadBG3Scr,
    GraphicsTransfer_LoadSubBg2Tilemap,
    GraphicsTransfer_LoadSubBg3Tilemap,
    GXS_LoadOBJPltt,
    GXS_LoadBGPltt,
    GraphicsTransfer_LoadSubObjExtendedPalette,
    GraphicsTransfer_LoadSubBgExtendedPalette,
    GXS_LoadOAM,
    GXS_LoadOBJ,
    GraphicsTransfer_CopyMappedTexturePaletteBytes,
};

typedef char GraphicsTransferOperationsSizeCheck[(sizeof(gGraphicsTransferOperations) == 0x94) ? 1 : -1];
