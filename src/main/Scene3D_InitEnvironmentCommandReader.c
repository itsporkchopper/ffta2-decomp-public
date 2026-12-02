#include "scene3d_environment_command.h"

void Scene3D_InitEnvironmentCommandReader(Scene3DCommandReader *commandReader, u32 commandDataAddress)
{
    commandReader->commandDataAddress = commandDataAddress;
    commandReader->readOffset = *(u32 *)commandDataAddress;
}
