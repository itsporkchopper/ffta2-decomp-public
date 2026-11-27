#include "types.h"

typedef struct EfxInstanceDrawAccessView {
    u8 pad0[0x38];
    u8 transformListStorage[8];
    u8 firstTwoSequenceSlots[8];
    u8 pad1[0x88 - 0x48];
    u8 f88[0x1d0 - 0x88];
    u8 *resourceGroup;
    struct EfxInstanceDrawAccessView *next;
    u8 pad2[0x1e8 - 0x1d8];
    u16 updateDelayTicks;
    u8 pad3[0x214 - 0x1ea];
    void *drawTransformMatrix;
    u8 pad4[0x228 - 0x218];
    u32 f228_pad : 5;
    u32 mirrorDrawX : 1;
    u32 mirrorDrawY : 1;
    u32 drawingSuppressed : 1;
} EfxInstanceDrawAccessView;
typedef struct EfxDrawMatrixStackRegisterView { vu32 matrixPushCommand; vu32 matrixPopCommand; } EfxDrawMatrixStackRegisterView;
typedef struct Tab { EfxInstanceDrawAccessView *tab[4]; } Tab;
extern EfxInstanceDrawAccessView *gEfxInstancesByType[4];
extern struct { u8 pad[0x2a]; u16 h2a; u16 h2c; } gEfxResourceGroupsByType;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern void G3_MultMtx43(void *matrix43);
extern void MTX_Scale43_(void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void Efx_CopyInstanceStateToContext(EfxInstanceDrawAccessView *instance);
extern void EfxNode_DrawAllThunk(void);

u32 Efx_DrawInstancesByType(s32 typeIndex)
{
    EfxInstanceDrawAccessView *instance = gEfxInstancesByType[typeIndex];
    EfxInstanceDrawAccessView *nextInstance;
    u8 *resourceGroupBase;
    u8 reflectionMatrix43[0x30];
    EfxDrawMatrixStackRegisterView *matrixStackRegisters = (EfxDrawMatrixStackRegisterView *)0x04000444;
    if (instance == 0) return 0;
    if ((((gEfxResourceGroupsByType.h2a & gEfxResourceGroupsByType.h2c) >> (typeIndex - 1)) & 1) == 0) return 0;
    goto test;
body:
    matrixStackRegisters->matrixPushCommand = 0;
    nextInstance = instance->next;
    if (instance->updateDelayTicks != 0) goto next;
    if (instance->drawingSuppressed == 1) goto next;
    if (instance->drawTransformMatrix != 0) G3_MultMtx43(instance->drawTransformMatrix);
    if (instance->mirrorDrawX != 1 && instance->mirrorDrawY != 1) goto glob;
    if (instance->mirrorDrawX == 1 && instance->mirrorDrawY == 1) {
        MTX_Scale43_(reflectionMatrix43, -0x1000, -0x1000, 0x1000);
    } else if (instance->mirrorDrawX == 1) {
        MTX_Scale43_(reflectionMatrix43, -0x1000, 0x1000, 0x1000);
    } else if (instance->mirrorDrawY == 1) {
        MTX_Scale43_(reflectionMatrix43, 0x1000, -0x1000, 0x1000);
    }
    G3_MultMtx43(reflectionMatrix43);
glob:
    resourceGroupBase = instance->resourceGroup;
    gEfxCurrentResourceNodeListPointerStorage = resourceGroupBase + 0x10;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    gEfxCurrentResourceGroup = resourceGroupBase;
    gEfxCurrentSequenceResourceTable = resourceGroupBase + 0x1c;
    gEfxCurrentTransformResourceTableSlot = resourceGroupBase + 0x220;
    gEfxCurrentNodeResourceTableSlot = resourceGroupBase + 0x224;
    gEfxCurrentElementResourceTableSlot = resourceGroupBase + 0x228;
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    gEfxCurrentInstance = instance;
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    Efx_CopyInstanceStateToContext(instance);
    EfxNode_DrawAllThunk();
next:
    instance = nextInstance;
    matrixStackRegisters->matrixPopCommand = 1;
test:
    if (instance != 0) goto body;
    return 1;
}
