#include "types.h"
#include "os_printf.h"
typedef struct {
    u8 p0[0x38];
    u8 weatherTextureResourceId;
    u8 p39[0xb];
    u8 environmentState;
} EnvironmentContextView;
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern const char gScene3DWeatherResourceNameFormatStorage[];
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern u32 strlen(const char *buf);
extern void strcpy(char *dst, const char *src);
extern void strncpy(char *dst, const char *src, u32 n);
BOOL Scene3D_GetWeatherResourceName(char *nameBuffer, u32 *nameBufferLength)
{
    char formattedName[0x40];
    u32 nameLengthWithTerminator;
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->environmentState != 5) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->weatherTextureResourceId == 0xff) {
        return 0;
    }
    if (nameBufferLength == 0) {
        return 0;
    }
    OS_SPrintf(formattedName, gScene3DWeatherResourceNameFormatStorage, gScene3DEnvironmentContextPointerStorage->weatherTextureResourceId);
    nameLengthWithTerminator = strlen(formattedName) + 1;
    if (nameBuffer != 0) {
        if (*nameBufferLength < nameLengthWithTerminator) {
            nameLengthWithTerminator = *nameBufferLength - 1;
            strncpy(nameBuffer, formattedName, nameLengthWithTerminator);
            nameBuffer[nameLengthWithTerminator] = 0;
            return 0;
        }
        strcpy(nameBuffer, formattedName);
    } else {
        *nameBufferLength = nameLengthWithTerminator;
    }
    return 1;
}
