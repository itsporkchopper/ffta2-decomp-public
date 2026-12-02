#ifndef FFTA2_SCENE3D_ENVIRONMENT_COMMAND_H
#define FFTA2_SCENE3D_ENVIRONMENT_COMMAND_H

#include "types.h"

typedef struct EnvironmentCommandContextPrefix EnvironmentCommandContextPrefix;

typedef struct {
    u32 commandDataAddress;
    u32 readOffset;
} Scene3DCommandReader;

typedef struct {
    u8 opcode;
    u8 operandByte;
    union {
        s16 h[7];
        u16 u[7];
    };
} Scene3DEnvironmentCommandCarrier;

void Scene3D_InitEnvironmentCommandReader(Scene3DCommandReader *commandReader, u32 commandDataAddress);
u32 Scene3D_ReadEnvironmentCommand(Scene3DCommandReader *commandReader, Scene3DEnvironmentCommandCarrier *destination);
u32 Scene3D_ExecuteEnvironmentCommand(EnvironmentCommandContextPrefix *environmentContext, Scene3DCommandReader *commandReader);
u32 Scene3D_ProcessEnvironmentCommandStream(EnvironmentCommandContextPrefix *environmentContext, u32 commandDataAddress, Scene3DCommandReader *commandReader);

#endif
