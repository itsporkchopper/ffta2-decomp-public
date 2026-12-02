#include "scene3d_environment_command.h"

typedef struct { s32 weatherTextureReadPending : 1; } Scene3DCommandStreamTextureReadFlagView;
typedef struct { u8 p[0x40]; Scene3DCommandStreamTextureReadFlagView textureReadFlags; } Scene3DCommandStreamContextPrefixView;

u32 Scene3D_ProcessEnvironmentCommandStream(EnvironmentCommandContextPrefix *environmentContext, u32 commandDataAddress, Scene3DCommandReader *commandReader)
{
    if (commandReader->commandDataAddress == 0) {
        Scene3D_InitEnvironmentCommandReader(commandReader, commandDataAddress);
    }
    do {
        if (Scene3D_ExecuteEnvironmentCommand(environmentContext, commandReader) != 0) {
            return 1;
        }
    } while (((volatile Scene3DCommandStreamContextPrefixView *)environmentContext)->textureReadFlags.weatherTextureReadPending == 0);
    return 0;
}
