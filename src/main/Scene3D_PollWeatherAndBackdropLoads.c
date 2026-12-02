#include "scene3d_environment_command.h"
#include "os_printf.h"

typedef struct { s32 weatherTextureReadPending : 1; s32 weatherTextureRequestPending : 1; } Scene3DEnvironmentTextureLoadFlags;
typedef struct {
    u8 p0[0x38];
    u8 weatherTextureResourceId;
    u8 p39[7];
    Scene3DEnvironmentTextureLoadFlags textureLoadFlags;
    u8 p44[0x28];
    void *weatherTextureDataBuffer;
    void *weatherTexture;
    u8 p74[0xc];
    u32 weatherCommandDataAddress;
    u32 backdropCommandDataAddress;
    Scene3DCommandReader weatherCommandReader;
    Scene3DCommandReader backdropCommandReader;
} Scene3DWeatherBackdropLoadContextView;

extern const char gScene3DWeatherTextureNameFormatStorage[];
extern s32 Map_PollPendingFileLoadsComplete(void);
extern void *UiTexture_CreateFromTextureData(void *, u8 *, s32);
extern s32 UiTexture_IsLoadRequestInactive(void *);
extern void Mem_Free(void *);

u32 Scene3D_PollWeatherAndBackdropLoads(Scene3DWeatherBackdropLoadContextView *environmentContext)
{
    u32 weatherCommandsComplete = 1;
    u32 backdropCommandsComplete = 1;
    u8 textureNameBuffer[0x40];

    if (environmentContext->textureLoadFlags.weatherTextureReadPending) {
        if (Map_PollPendingFileLoadsComplete() != 0) {
            OS_SPrintf((char *)textureNameBuffer, gScene3DWeatherTextureNameFormatStorage, environmentContext->weatherTextureResourceId);
            environmentContext->weatherTexture = UiTexture_CreateFromTextureData(environmentContext->weatherTextureDataBuffer, textureNameBuffer, 4);
            environmentContext->textureLoadFlags.weatherTextureReadPending = 0;
            environmentContext->textureLoadFlags.weatherTextureRequestPending = 1;
        } else {
            return 0;
        }
    }
    if (environmentContext->textureLoadFlags.weatherTextureRequestPending) {
        if (UiTexture_IsLoadRequestInactive(environmentContext->weatherTexture) == 0) {
            return 0;
        }
        if (environmentContext->weatherTextureDataBuffer != 0) {
            Mem_Free(environmentContext->weatherTextureDataBuffer);
        }
        environmentContext->weatherTextureDataBuffer = 0;
        environmentContext->textureLoadFlags.weatherTextureRequestPending = 0;
    }
    if (environmentContext->weatherCommandDataAddress != 0) {
        weatherCommandsComplete = Scene3D_ProcessEnvironmentCommandStream(
            (EnvironmentCommandContextPrefix *)environmentContext,
            environmentContext->weatherCommandDataAddress, &environmentContext->weatherCommandReader);
    }
    if (environmentContext->backdropCommandDataAddress != 0) {
        backdropCommandsComplete = Scene3D_ProcessEnvironmentCommandStream(
            (EnvironmentCommandContextPrefix *)environmentContext,
            environmentContext->backdropCommandDataAddress, &environmentContext->backdropCommandReader);
    }
    return weatherCommandsComplete != 0 && backdropCommandsComplete != 0;
}
