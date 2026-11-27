#include "types.h"
typedef struct { s32 weatherTextureReadPending : 1; } Scene3DCommandStreamTextureReadFlagView;
typedef struct { u8 p[0x40]; Scene3DCommandStreamTextureReadFlagView textureReadFlags; } Scene3DCommandStreamContextPrefixView;
extern void Scene3D_InitEnvironmentCommandReader();
extern u32 Scene3D_ExecuteEnvironmentCommand(Scene3DCommandStreamContextPrefixView *environmentContext, void *commandReader);
u32 Scene3D_ProcessEnvironmentCommandStream(Scene3DCommandStreamContextPrefixView *environmentContext, u32 commandDataAddress, u32 *commandReader)
{
    if (*commandReader == 0) {
        Scene3D_InitEnvironmentCommandReader(commandReader, commandDataAddress);
    }
    do {
        if (Scene3D_ExecuteEnvironmentCommand(environmentContext, commandReader) != 0) {
            return 1;
        }
    } while (((volatile Scene3DCommandStreamContextPrefixView *)environmentContext)->textureReadFlags.weatherTextureReadPending == 0);
    return 0;
}
