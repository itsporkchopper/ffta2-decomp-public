#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct { u32 f0 : 1; u32 f1 : 1; s32 f2 : 1; } Fl;
typedef struct { u8 opcode; u8 operandByte; union { s16 h[7]; u16 u[7]; }; } Cmd;
typedef struct { u8 id; u8 pad[0xb]; } Ec_;

typedef struct Ec {
    u8 id; u8 p1; s16 h2; s16 h4, h6, h8, ha;
} Ec;

typedef struct Er {
    u32 flags;
    s16 h4, h6, h8, ha;
    u8 sub0c[0x16];
    u8 sub22[0x16];
    s16 h38, h3a, h3c, h3e; u16 h40, h42, h44, h46, h48, h4a;
} Er;

typedef struct Ee {
    u8 elementId; u8 boundsGroupId; u8 textureRectIndex; u8 f3 : 5; u8 m3 : 3;
    s16 h4, h6, h8, ha, hc, he, h10, h12, h14, h16;
    u16 width, height;
    u16 vertexColors[4];
    s16 scaleXFx12, scaleYFx12;
    Er *motionState;
} Ee;

typedef struct Sp { u8 p[4]; u16 h4, h6; } Sp;

typedef struct S {
    u8 p0[4];
    s16 h4, h6, h8, ha;
    u8 pc[4];
    s16 h10, h12, h14, h16;
    u8 p18[0x20];
    u8 f38, f39, elementCount, elementCapacity, motionStateCount, motionStateCapacity, boundsGroupCount, boundsGroupCapacity;
    u32 flags;
    u8 p44[2];
    u8 f46, f47, mappingCount, p49;
    u16 mappingKeys[8];
    u16 mappingValues[8];
    Er *p6c;
    void *p70;
    Ee *elements;
    Er *motionStates;
    Ec *boundsGroups;
} S;

extern const char gWeatherDstFileNameFmt[];
extern u32 Scene3D_ReadEnvironmentCommand(void *rd, Cmd *c);
extern Ee *Scene3D_FindEnvironmentElement(S *s, u32 id);
extern Ec *Scene3D_FindEnvironmentBoundsGroup(S *s, u32 id);
extern Ec *Scene3D_AllocateEnvironmentBoundsGroup(S *s, u8 id);
extern Er *Scene3D_GetOrAllocateEnvironmentMotionState(S *s, Ee *e);
extern Er *Map_QueueBackgroundReadByName(u8 *buf);
extern void OS_SPrintf(u8 *, const char *, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void LineStepper_Init(void *p, s16 a, s16 b, s16 c, s16 d);
extern Sp *UiTexture_GetRect(void *, u32);

u32 Scene3D_ExecuteEnvironmentCommand(S *environmentContext, void *commandReader)
{
    Cmd command;
    u8 backgroundFileName[0x40];
    Ee *element = 0;
    Er *motionState;
    Sp *textureRect;
    Ec *boundsGroup;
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
        environmentContext->f46 = command.operandByte;
        environmentContext->h4 = command.h[0] + 0x200;
        environmentContext->h6 = command.h[1] + 0x100;
        environmentContext->h8 = command.h[2] + 0x200;
        environmentContext->ha = command.h[3] + 0x100;
        if (((Fl *)&environmentContext->flags)->f2 == 0) {
            environmentContext->h10 = environmentContext->h4;
            environmentContext->h12 = environmentContext->h6;
            environmentContext->h14 = environmentContext->h8;
            environmentContext->h16 = environmentContext->ha;
        }
        break;
    case 1:
        if (environmentContext->f38 == 0xff) {
            u32 weatherResourceId = command.operandByte;
            environmentContext->f38 = weatherResourceId;
            OS_SPrintf(backgroundFileName, gWeatherDstFileNameFmt, weatherResourceId);
            environmentContext->p6c = Map_QueueBackgroundReadByName(backgroundFileName);
            if (environmentContext->p6c != 0) {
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
            s32 a = environmentContext->elementCapacity * 0x2c;
            s32 b = environmentContext->motionStateCapacity * 0x4c;
            s32 d = environmentContext->boundsGroupCapacity * 0xc;
            s32 t = d + (a + b);
            void *environmentStorage = Mem_AllocFromHeap(6, t >= 0 ? t : -t, 5, 1);
            MI_CpuFill8(environmentStorage, 0, t);
            environmentContext->elements = (Ee *)environmentStorage;
            environmentContext->motionStates = (Er *)((u8 *)environmentStorage + a);
            environmentContext->boundsGroups = (Ec *)((u8 *)environmentStorage + a + b);
            boundsGroup = environmentContext->boundsGroups;
            i = 0;
            goto c0;
        b0:
            boundsGroup->h4 = environmentContext->h4;
            boundsGroup->h6 = environmentContext->h6;
            boundsGroup->h8 = environmentContext->h8;
            boundsGroup->ha = environmentContext->ha;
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
        if (environmentContext->p70 != 0) {
            textureRect = UiTexture_GetRect(environmentContext->p70, element->textureRectIndex);
        }
        if (textureRect == 0) {
            break;
        }
        element->width = (textureRect != 0) ? textureRect->h4 : 0;
        element->height = (textureRect != 0) ? textureRect->h6 : 0;
        element->h4 = 0;
        element->h6 = 0;
        switch (environmentContext->f47) {
        case 0:
            element->h8 = -element->width / 2;
            element->ha = -element->height / 2;
            break;
        case 1:
        default:
            element->h8 = 0;
            element->ha = 0;
        }
        element->hc = element->h8;
        element->he = element->ha + element->height;
        element->h10 = element->h8 + element->width;
        element->h12 = element->ha + element->height;
        element->h14 = element->h8 + element->width;
        element->h16 = element->ha;
        i = 0;
        goto c4;
    b4:
        element->vertexColors[i] = 0x7fff;
        i++;
    c4:
        if (i < 4) goto b4;
        element->f3 = 0x1f;
        element->m3 = environmentContext->f47;
        element->scaleXFx12 = 0x1000;
        element->scaleYFx12 = 0x1000;
        element->motionState = 0;
        environmentContext->elementCount = environmentContext->elementCount + 1;
        break;
    case 5:
        if (environmentContext->f46 == 0) {
            element->h4 = environmentContext->h4 + command.h[0];
            element->h6 = environmentContext->h6 + command.h[1];
        } else {
            element->h4 = command.h[0] + 0x200;
            element->h6 = command.h[1] + 0x100;
        }
        break;
    case 6:
        i = 0;
        goto c6;
    b6:
        element->vertexColors[i] = ((volatile Cmd *)&command)->u[0];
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
        element->f3 = ((u8 *)command.h)[0];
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
        motionState->h4 = command.h[0];
        motionState->h6 = command.h[1];
        motionState->h8 = command.u[2];
        motionState->ha = 0x1000 / ((element->h10 - element->h8) / 2);
        LineStepper_Init(motionState->sub0c, element->h4, 0, (s16)(element->h4 + motionState->h4), motionState->h8);
        LineStepper_Init(motionState->sub22, element->h6, 0, (s16)(element->h6 + motionState->h6), motionState->h8);
        ((Fl *)&motionState->flags)->f0 = 1;
        element->motionState = motionState;
        break;
    case 12:
        motionState = Scene3D_GetOrAllocateEnvironmentMotionState(environmentContext, element);
        if (motionState == 0) {
            break;
        }
        motionState->h38 = command.h[0];
        motionState->h3a = command.h[1];
        motionState->h40 = command.u[2];
        motionState->h42 = 0;
        motionState->h48 = 0x100;
        motionState->h3c = command.h[0];
        motionState->h3e = command.h[1];
        motionState->h4a = 0x100;
        motionState->h44 = command.u[2];
        motionState->h46 = 0;
        motionState->h4a = 0x100;
        motionState->flags |= 2;
        element->motionState = motionState;
        break;
    case 13:
        motionState = Scene3D_GetOrAllocateEnvironmentMotionState(environmentContext, element);
        if (motionState == 0) {
            break;
        }
        motionState->h38 = command.h[0];
        motionState->h3a = command.h[1];
        motionState->h40 = command.u[2];
        motionState->h42 = 0;
        motionState->h48 = 0x100;
        motionState->h3c = command.h[3];
        motionState->h3e = command.h[4];
        motionState->h44 = command.u[5];
        motionState->h46 = 0;
        motionState->h4a = 0x100;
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
            s32 a;
            s32 b;
            s32 d;
            s32 f;
            boundsGroup->h2 = command.h[0];
            a = 0x200 - environmentContext->h4;
            b = environmentContext->h8 - 0x200;
            d = 0x100 - environmentContext->h6;
            f = environmentContext->ha - 0x100;
            a = a + a * (100 - boundsGroup->h2) / 100;
            b = b + b * (100 - boundsGroup->h2) / 100 + 0x200;
            d = d + d * (100 - boundsGroup->h2) / 100;
            f = f + f * (100 - boundsGroup->h2) / 100 + 0x100;
            boundsGroup->h4 = 0x200 - a;
            boundsGroup->h8 = b;
            boundsGroup->h6 = 0x100 - d;
            boundsGroup->ha = f;
        }
        break;
    case 15:
        environmentContext->h10 = command.h[0] + 0x200;
        environmentContext->h12 = command.h[1] + 0x100;
        environmentContext->h14 = command.h[2] + 0x200;
        environmentContext->h16 = command.h[3] + 0x100;
        environmentContext->flags |= 4;
        break;
    case 16:
        i = 0;
        goto c1;
    b1:
        if (command.u[0] == environmentContext->mappingKeys[i]) goto x1;
        i++;
    c1:
        mappingCount = environmentContext->mappingCount;
        if (i < mappingCount) goto b1;
    x1:
        if (i < mappingCount) {
            environmentContext->mappingValues[i] = command.u[1];
            break;
        }
        if (mappingCount >= 8) {
            break;
        }
        i = 0;
        goto c2;
    b2:
        if (command.u[0] < environmentContext->mappingKeys[i]) goto x2;
        i++;
    c2:
        if (i < mappingCount) goto b2;
    x2:
        insertionIndex = i;
        i = mappingCount - 1;
        goto c3;
    b3:
        environmentContext->mappingKeys[i + 1] = environmentContext->mappingKeys[i];
        environmentContext->mappingValues[i + 1] = environmentContext->mappingValues[i];
        i--;
    c3:
        if (i >= insertionIndex) goto b3;
        environmentContext->mappingKeys[insertionIndex] = command.u[0];
        environmentContext->mappingValues[insertionIndex] = command.u[1];
        environmentContext->mappingCount = environmentContext->mappingCount + 1;
        break;
    case 17:
        environmentContext->f47 = command.operandByte;
        break;
    }
    return 0;
}
