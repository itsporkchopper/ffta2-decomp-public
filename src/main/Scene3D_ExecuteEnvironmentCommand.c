#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct { u32 f0 : 1; u32 f1 : 1; s32 backdropBoundsOverrideActive : 1; } Fl;
typedef struct { u8 opcode; u8 operandByte; union { s16 h[7]; u16 u[7]; }; } Scene3DEnvironmentCommandCarrier;
typedef struct { u8 id; u8 pad[0xb]; } Ec_;

typedef struct EnvironmentBoundsGroup {
    u8 id; u8 p1; s16 depth; s16 minimumX, minimumY, maximumX, maximumY;
} EnvironmentBoundsGroup;

typedef struct EnvironmentMotionState {
    u32 flags;
    s16 motionDeltaX, motionDeltaY, motionStepSpan, scaleXAdjustmentFx12;
    u8 motionXStepper[0x16];
    u8 motionYStepper[0x16];
    s16 oscillationScaleXEndpointAFx12, oscillationScaleXEndpointBFx12, oscillationScaleYEndpointAFx12, oscillationScaleYEndpointBFx12; u16 scaleXPhasePeriod, scaleXPhaseCounter, scaleYPhasePeriod, scaleYPhaseCounter, oscillatingScaleXFx12, oscillatingScaleYFx12;
} EnvironmentMotionState;

typedef struct EnvironmentTextureElement {
    u8 elementId; u8 boundsGroupId; u8 textureRectIndex; u8 alpha : 5; u8 vertexOriginMode : 3;
    s16 xPosition, yPosition, vertex0X, vertex0Y, vertex1X, vertex1Y, vertex2X, vertex2Y, vertex3X, vertex3Y;
    u16 textureWidthPixels, textureHeightPixels;
    u16 vertexColors[4];
    s16 scaleXFx12, scaleYFx12;
    EnvironmentMotionState *motionState;
} EnvironmentTextureElement;

typedef struct EnvironmentTextureRectSizeView { u8 p[4]; u16 widthPixels, heightPixels; } EnvironmentTextureRectSizeView;

typedef struct EnvironmentCommandContextPrefix {
    u8 p0[4];
    s16 defaultMinimumX, defaultMinimumY, defaultMaximumX, defaultMaximumY;
    u8 pc[4];
    s16 backdropMinimumX, backdropMinimumY, backdropMaximumX, backdropMaximumY;
    u8 p18[0x20];
    u8 weatherTextureResourceId, f39, elementCount, elementCapacity, motionStateCount, motionStateCapacity, boundsGroupCount, boundsGroupCapacity;
    u32 flags;
    u8 p44[2];
    u8 elementPositionMode, elementVertexOriginMode, gradientStopCount, p49;
    u16 gradientStopPositionsFx12[8];
    u16 gradientStopColorsBgr555[8];
    EnvironmentMotionState *weatherTextureDataBuffer;
    void *weatherTexture;
    EnvironmentTextureElement *elements;
    EnvironmentMotionState *motionStates;
    EnvironmentBoundsGroup *boundsGroups;
} EnvironmentCommandContextPrefix;

extern const char gWeatherDstFileNameFmt[];
extern u32 Scene3D_ReadEnvironmentCommand(void *commandReader, Scene3DEnvironmentCommandCarrier *commandOut);
extern EnvironmentTextureElement *Scene3D_FindEnvironmentElement(EnvironmentCommandContextPrefix *environmentContext, u32 elementId);
extern EnvironmentBoundsGroup *Scene3D_FindEnvironmentBoundsGroup(EnvironmentCommandContextPrefix *environmentContext, u32 boundsGroupId);
extern EnvironmentBoundsGroup *Scene3D_AllocateEnvironmentBoundsGroup(EnvironmentCommandContextPrefix *environmentContext, u8 boundsGroupId);
extern EnvironmentMotionState *Scene3D_GetOrAllocateEnvironmentMotionState(EnvironmentCommandContextPrefix *environmentContext, EnvironmentTextureElement *element);
extern EnvironmentMotionState *Map_QueueBackgroundReadByName(u8 *fileName);
extern void OS_SPrintf(u8 *, const char *, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void LineStepper_Init(void *stepper, s16 startX, s16 startY, s16 endX, s16 endY);
extern EnvironmentTextureRectSizeView *UiTexture_GetRect(void *, u32);

u32 Scene3D_ExecuteEnvironmentCommand(EnvironmentCommandContextPrefix *environmentContext, void *commandReader)
{
    Scene3DEnvironmentCommandCarrier command;
    u8 backgroundFileName[0x40];
    EnvironmentTextureElement *element = 0;
    EnvironmentMotionState *motionState;
    EnvironmentTextureRectSizeView *textureRect;
    EnvironmentBoundsGroup *boundsGroup;
    s32 i;
    u8 mappingCount;
    s32 insertionIndex;

    if (Scene3D_ReadEnvironmentCommand(commandReader, &command) != 0) {
        return 1;
    }
    switch (command.opcode) {
    case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13:
        element = Scene3D_FindEnvironmentElement(environmentContext, command.operandByte);
        if (element == 0) {
            return 0;
        }
    }
    switch (command.opcode) {
    case 0:
        environmentContext->elementPositionMode = command.operandByte;
        environmentContext->defaultMinimumX = command.h[0] + 0x200;
        environmentContext->defaultMinimumY = command.h[1] + 0x100;
        environmentContext->defaultMaximumX = command.h[2] + 0x200;
        environmentContext->defaultMaximumY = command.h[3] + 0x100;
        if (((Fl *)&environmentContext->flags)->backdropBoundsOverrideActive == 0) {
            environmentContext->backdropMinimumX = environmentContext->defaultMinimumX;
            environmentContext->backdropMinimumY = environmentContext->defaultMinimumY;
            environmentContext->backdropMaximumX = environmentContext->defaultMaximumX;
            environmentContext->backdropMaximumY = environmentContext->defaultMaximumY;
        }
        break;
    case 1:
        if (environmentContext->weatherTextureResourceId == 0xff) {
            u32 weatherResourceId = command.operandByte;
            environmentContext->weatherTextureResourceId = weatherResourceId;
            OS_SPrintf(backgroundFileName, gWeatherDstFileNameFmt, weatherResourceId);
            environmentContext->weatherTextureDataBuffer = Map_QueueBackgroundReadByName(backgroundFileName);
            if (environmentContext->weatherTextureDataBuffer != 0) {
                ((Fl *)&environmentContext->flags)->f0 = 1;
            }
        }
        break;
    case 2:
        environmentContext->f39 = command.operandByte;
        break;
    case 3:
        environmentContext->elementCapacity = command.operandByte;
        environmentContext->motionStateCapacity = ((u8 *)command.h)[0];
        environmentContext->boundsGroupCapacity = ((u8 *)command.h)[1];
        {
            s32 elementsByteCount = environmentContext->elementCapacity * 0x2c;
            s32 motionStatesByteCount = environmentContext->motionStateCapacity * 0x4c;
            s32 boundsGroupsByteCount = environmentContext->boundsGroupCapacity * 0xc;
            s32 environmentStorageByteCount = boundsGroupsByteCount + (elementsByteCount + motionStatesByteCount);
            void *environmentStorage = Mem_AllocFromHeap(6, environmentStorageByteCount >= 0 ? environmentStorageByteCount : -environmentStorageByteCount, 5, 1);
            MI_CpuFill8(environmentStorage, 0, environmentStorageByteCount);
            environmentContext->elements = (EnvironmentTextureElement *)environmentStorage;
            environmentContext->motionStates = (EnvironmentMotionState *)((u8 *)environmentStorage + elementsByteCount);
            environmentContext->boundsGroups = (EnvironmentBoundsGroup *)((u8 *)environmentStorage + elementsByteCount + motionStatesByteCount);
            boundsGroup = environmentContext->boundsGroups;
            i = 0;
            goto c0;
        b0:
            boundsGroup->minimumX = environmentContext->defaultMinimumX;
            boundsGroup->minimumY = environmentContext->defaultMinimumY;
            boundsGroup->maximumX = environmentContext->defaultMaximumX;
            boundsGroup->maximumY = environmentContext->defaultMaximumY;
            i++;
            boundsGroup++;
        c0:
            if (i < environmentContext->boundsGroupCapacity) goto b0;
        }
        break;
    case 4:
        textureRect = 0;
        if (environmentContext->elementCount >= environmentContext->elementCapacity) {
            break;
        }
        if (Scene3D_FindEnvironmentElement(environmentContext, command.operandByte) != 0) {
            break;
        }
        boundsGroup = Scene3D_FindEnvironmentBoundsGroup(environmentContext, ((u8 *)command.h)[1]);
        if (boundsGroup == 0) {
            boundsGroup = Scene3D_AllocateEnvironmentBoundsGroup(environmentContext, ((u8 *)command.h)[1]);
            if (boundsGroup == 0) {
                break;
            }
        }
        element = &environmentContext->elements[environmentContext->elementCount];
        element->elementId = command.operandByte;
        element->boundsGroupId = ((u8 *)command.h)[1];
        element->textureRectIndex = ((u8 *)command.h)[0];
        if (environmentContext->weatherTexture != 0) {
            textureRect = UiTexture_GetRect(environmentContext->weatherTexture, element->textureRectIndex);
        }
        if (textureRect == 0) {
            break;
        }
        element->textureWidthPixels = (textureRect != 0) ? textureRect->widthPixels : 0;
        element->textureHeightPixels = (textureRect != 0) ? textureRect->heightPixels : 0;
        element->xPosition = 0;
        element->yPosition = 0;
        switch (environmentContext->elementVertexOriginMode) {
        case 0:
            element->vertex0X = -element->textureWidthPixels / 2;
            element->vertex0Y = -element->textureHeightPixels / 2;
            break;
        case 1:
        default:
            element->vertex0X = 0;
            element->vertex0Y = 0;
        }
        element->vertex1X = element->vertex0X;
        element->vertex1Y = element->vertex0Y + element->textureHeightPixels;
        element->vertex2X = element->vertex0X + element->textureWidthPixels;
        element->vertex2Y = element->vertex0Y + element->textureHeightPixels;
        element->vertex3X = element->vertex0X + element->textureWidthPixels;
        element->vertex3Y = element->vertex0Y;
        i = 0;
        goto c4;
    b4:
        element->vertexColors[i] = 0x7fff;
        i++;
    c4:
        if (i < 4) goto b4;
        element->alpha = 0x1f;
        element->vertexOriginMode = environmentContext->elementVertexOriginMode;
        element->scaleXFx12 = 0x1000;
        element->scaleYFx12 = 0x1000;
        element->motionState = 0;
        environmentContext->elementCount = environmentContext->elementCount + 1;
        break;
    case 5:
        if (environmentContext->elementPositionMode == 0) {
            element->xPosition = environmentContext->defaultMinimumX + command.h[0];
            element->yPosition = environmentContext->defaultMinimumY + command.h[1];
        } else {
            element->xPosition = command.h[0] + 0x200;
            element->yPosition = command.h[1] + 0x100;
        }
        break;
    case 6:
        i = 0;
        goto c6;
    b6:
        element->vertexColors[i] = ((volatile Scene3DEnvironmentCommandCarrier *)&command)->u[0];
        i++;
    c6:
        if (i < 4) goto b6;
        break;
    case 7:
        i = 0;
        goto c7;
    b7:
        element->vertexColors[i] = ((u16 *)command.h)[i];
        i++;
    c7:
        if (i < 4) goto b7;
        break;
    case 8:
        element->alpha = ((u8 *)command.h)[0];
        break;
    case 9:
        element->scaleXFx12 = command.h[0];
        element->scaleYFx12 = command.h[0];
        break;
    case 10:
        element->scaleXFx12 = command.h[0];
        element->scaleYFx12 = command.h[1];
        break;
    case 11:
        motionState = Scene3D_GetOrAllocateEnvironmentMotionState(environmentContext, element);
        if (motionState == 0) {
            break;
        }
        motionState->motionDeltaX = command.h[0];
        motionState->motionDeltaY = command.h[1];
        motionState->motionStepSpan = command.u[2];
        motionState->scaleXAdjustmentFx12 = 0x1000 / ((element->vertex2X - element->vertex0X) / 2);
        LineStepper_Init(motionState->motionXStepper, element->xPosition, 0, (s16)(element->xPosition + motionState->motionDeltaX), motionState->motionStepSpan);
        LineStepper_Init(motionState->motionYStepper, element->yPosition, 0, (s16)(element->yPosition + motionState->motionDeltaY), motionState->motionStepSpan);
        ((Fl *)&motionState->flags)->f0 = 1;
        element->motionState = motionState;
        break;
    case 12:
        motionState = Scene3D_GetOrAllocateEnvironmentMotionState(environmentContext, element);
        if (motionState == 0) {
            break;
        }
        motionState->oscillationScaleXEndpointAFx12 = command.h[0];
        motionState->oscillationScaleXEndpointBFx12 = command.h[1];
        motionState->scaleXPhasePeriod = command.u[2];
        motionState->scaleXPhaseCounter = 0;
        motionState->oscillatingScaleXFx12 = 0x100;
        motionState->oscillationScaleYEndpointAFx12 = command.h[0];
        motionState->oscillationScaleYEndpointBFx12 = command.h[1];
        motionState->oscillatingScaleYFx12 = 0x100;
        motionState->scaleYPhasePeriod = command.u[2];
        motionState->scaleYPhaseCounter = 0;
        motionState->oscillatingScaleYFx12 = 0x100;
        motionState->flags |= 2;
        element->motionState = motionState;
        break;
    case 13:
        motionState = Scene3D_GetOrAllocateEnvironmentMotionState(environmentContext, element);
        if (motionState == 0) {
            break;
        }
        motionState->oscillationScaleXEndpointAFx12 = command.h[0];
        motionState->oscillationScaleXEndpointBFx12 = command.h[1];
        motionState->scaleXPhasePeriod = command.u[2];
        motionState->scaleXPhaseCounter = 0;
        motionState->oscillatingScaleXFx12 = 0x100;
        motionState->oscillationScaleYEndpointAFx12 = command.h[3];
        motionState->oscillationScaleYEndpointBFx12 = command.h[4];
        motionState->scaleYPhasePeriod = command.u[5];
        motionState->scaleYPhaseCounter = 0;
        motionState->oscillatingScaleYFx12 = 0x100;
        motionState->flags |= 2;
        element->motionState = motionState;
        break;
    case 14:
        boundsGroup = Scene3D_FindEnvironmentBoundsGroup(environmentContext, command.operandByte);
        if (boundsGroup == 0) {
            boundsGroup = Scene3D_AllocateEnvironmentBoundsGroup(environmentContext, command.operandByte);
            if (boundsGroup == 0) {
                break;
            }
        }
        {
            s32 leftBoundsExtent;
            s32 b;
            s32 upperBoundsExtent;
            s32 f;
            boundsGroup->depth = command.h[0];
            leftBoundsExtent = 0x200 - environmentContext->defaultMinimumX;
            b = environmentContext->defaultMaximumX - 0x200;
            upperBoundsExtent = 0x100 - environmentContext->defaultMinimumY;
            f = environmentContext->defaultMaximumY - 0x100;
            leftBoundsExtent = leftBoundsExtent + leftBoundsExtent * (100 - boundsGroup->depth) / 100;
            b = b + b * (100 - boundsGroup->depth) / 100 + 0x200;
            upperBoundsExtent = upperBoundsExtent + upperBoundsExtent * (100 - boundsGroup->depth) / 100;
            f = f + f * (100 - boundsGroup->depth) / 100 + 0x100;
            boundsGroup->minimumX = 0x200 - leftBoundsExtent;
            boundsGroup->maximumX = b;
            boundsGroup->minimumY = 0x100 - upperBoundsExtent;
            boundsGroup->maximumY = f;
        }
        break;
    case 15:
        environmentContext->backdropMinimumX = command.h[0] + 0x200;
        environmentContext->backdropMinimumY = command.h[1] + 0x100;
        environmentContext->backdropMaximumX = command.h[2] + 0x200;
        environmentContext->backdropMaximumY = command.h[3] + 0x100;
        environmentContext->flags |= 4;
        break;
    case 16:
        i = 0;
        goto c1;
    b1:
        if (command.u[0] == environmentContext->gradientStopPositionsFx12[i]) goto x1;
        i++;
    c1:
        mappingCount = environmentContext->gradientStopCount;
        if (i < mappingCount) goto b1;
    x1:
        if (i < mappingCount) {
            environmentContext->gradientStopColorsBgr555[i] = command.u[1];
            break;
        }
        if (mappingCount >= 8) {
            break;
        }
        i = 0;
        goto c2;
    b2:
        if (command.u[0] < environmentContext->gradientStopPositionsFx12[i]) goto x2;
        i++;
    c2:
        if (i < mappingCount) goto b2;
    x2:
        insertionIndex = i;
        i = mappingCount - 1;
        goto c3;
    b3:
        environmentContext->gradientStopPositionsFx12[i + 1] = environmentContext->gradientStopPositionsFx12[i];
        environmentContext->gradientStopColorsBgr555[i + 1] = environmentContext->gradientStopColorsBgr555[i];
        i--;
    c3:
        if (i >= insertionIndex) goto b3;
        environmentContext->gradientStopPositionsFx12[insertionIndex] = command.u[0];
        environmentContext->gradientStopColorsBgr555[insertionIndex] = command.u[1];
        environmentContext->gradientStopCount = environmentContext->gradientStopCount + 1;
        break;
    case 17:
        environmentContext->elementVertexOriginMode = command.operandByte;
        break;
    }
    return 0;
}
