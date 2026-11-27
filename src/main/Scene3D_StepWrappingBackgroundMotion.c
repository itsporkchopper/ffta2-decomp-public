#include "types.h"

typedef struct { s16 currentX, currentY, targetX, targetY, xDirection, yDirection, absoluteDeltaX, absoluteDeltaY, errorAccumulator, halfDeltaY, remainingSteps; } Scene3DWrappingLineStepper;
typedef struct { u8 boundsGroupId; u8 p1; s16 depth; s16 minimumX, minimumY, maximumX, maximumY; } Scene3DWrappingBoundsGroupView;
typedef struct { u32 flags; s16 motionDeltaX, motionDeltaY, motionStepSpan, scaleXAdjustmentFx12; Scene3DWrappingLineStepper motionXStepper; Scene3DWrappingLineStepper motionYStepper; } Scene3DWrappingMotionPrefixView;
typedef struct { u8 elementId; u8 boundsGroupId; s16 h2; s16 xPosition, yPosition; u8 pad[0x20]; Scene3DWrappingMotionPrefixView *motionState; } Scene3DWrappingTextureElementView;

extern void LineStepper_Step(Scene3DWrappingLineStepper *);
extern u32 LineStepper_IsDone(Scene3DWrappingLineStepper *);
extern void LineStepper_Init(Scene3DWrappingLineStepper *, s32, s32, s32, s32);
extern Scene3DWrappingBoundsGroupView *Scene3D_FindEnvironmentBoundsGroup(void *environmentContext, u32 boundsGroupId);

void Scene3D_StepWrappingBackgroundMotion(void *environmentContext, Scene3DWrappingTextureElementView *element)
{
    Scene3DWrappingMotionPrefixView *motionState = element->motionState;
    s32 restartSteppers = 0;
    Scene3DWrappingBoundsGroupView *boundsGroup;

    LineStepper_Step(&motionState->motionXStepper);
    LineStepper_Step(&motionState->motionYStepper);
    if (LineStepper_IsDone(&motionState->motionXStepper) != 0) {
        restartSteppers = 1;
    }
    element->xPosition = motionState->motionXStepper.currentX;
    element->yPosition = motionState->motionYStepper.currentX;
    boundsGroup = Scene3D_FindEnvironmentBoundsGroup(environmentContext, element->boundsGroupId);
    if (boundsGroup == 0) {
        return;
    }
    if (motionState->motionDeltaX > 0) {
        if (element->xPosition > boundsGroup->maximumX) {
            restartSteppers = 1;
            element->xPosition = boundsGroup->minimumX;
        }
    } else if (motionState->motionDeltaX < 0) {
        if (element->xPosition < boundsGroup->minimumX) {
            element->xPosition = boundsGroup->maximumX;
            restartSteppers = 1;
        }
    }
    if (motionState->motionDeltaY > 0) {
        if (element->yPosition > boundsGroup->maximumY) {
            restartSteppers = 1;
            element->yPosition = boundsGroup->minimumY;
        }
    } else if (motionState->motionDeltaY < 0) {
        if (element->yPosition < boundsGroup->minimumY) {
            element->yPosition = boundsGroup->maximumY;
            restartSteppers = 1;
        }
    }
    if (restartSteppers == 0) {
        return;
    }
    LineStepper_Init(&motionState->motionXStepper, element->xPosition, 0, (s16)(element->xPosition + motionState->motionDeltaX), motionState->motionStepSpan);
    LineStepper_Init(&motionState->motionYStepper, element->yPosition, 0, (s16)(element->yPosition + motionState->motionDeltaY), motionState->motionStepSpan);
}
