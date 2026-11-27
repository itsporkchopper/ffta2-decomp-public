#include "types.h"
typedef struct {
    u8 p0[0x38];
    u8 f38;
    u8 p39[0xb];
    u8 f44;
} G;
extern G *gScene3DEnvironmentContextPointerStorage;
extern const char gScene3DWeatherResourceNameFormatStorage[];
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 v);
extern u32 strlen(const char *s);
extern void strcpy(char *d, const char *s);
extern void strncpy(char *d, const char *s, u32 n);
BOOL Scene3D_GetWeatherResourceName(char *out, u32 *n)
{
    char buf[0x40];
    u32 len;
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->f44 != 5) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->f38 == 0xff) {
        return 0;
    }
    if (n == 0) {
        return 0;
    }
    OS_SPrintf(buf, gScene3DWeatherResourceNameFormatStorage, gScene3DEnvironmentContextPointerStorage->f38);
    len = strlen(buf) + 1;
    if (out != 0) {
        if (*n < len) {
            len = *n - 1;
            strncpy(out, buf, len);
            out[len] = 0;
            return 0;
        }
        strcpy(out, buf);
    } else {
        *n = len;
    }
    return 1;
}
