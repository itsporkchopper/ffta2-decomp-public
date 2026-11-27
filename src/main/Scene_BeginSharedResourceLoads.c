#include "types.h"

extern u8 data_0212ee2c[];
extern const char data_0211ca98[];
extern const char data_0211caa4[];
extern const char data_0211cab0[];
extern const char data_0211cabc[];
extern const char data_0211cac8[];
extern const char data_0211cad4[];
extern const char data_0211cae0[];
extern const char data_0211caf0[];
extern const char data_0211cafc[];
extern const char data_0211cb08[];
extern const char data_0211cb14[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void SystemData_LoadTable(s32 a, s32 b);
extern s32 Scene_GetSubmode(void);
extern void UiTexture_GetOrLoad(s32 a, const char *s, s32 b, s32 c);

void Scene_BeginSharedResourceLoads(s32 m)
{
    MI_CpuFill8(data_0212ee2c, 0, 0x64);
    if (m == 10) {
        return;
    }
    if (m != 7) {
        SystemData_LoadTable(3, -1);
        SystemData_LoadTable(2, -1);
    }
    if (m == 2) {
        if (Scene_GetSubmode() != 3) {
            SystemData_LoadTable(0x15, -1);
        }
    }
    UiTexture_GetOrLoad(0, data_0211ca98, 2, 0);
    if (m != 7) {
        UiTexture_GetOrLoad(0, data_0211caa4, 2, 0);
    }
    if (m == 2) {
        UiTexture_GetOrLoad(0, data_0211cab0, 2, 0);
    }
    UiTexture_GetOrLoad(0, data_0211cabc, 2, 0);
    if (m == 2) {
        UiTexture_GetOrLoad(0, data_0211cac8, 2, 0);
    }
    if (m != 7) {
        UiTexture_GetOrLoad(0, data_0211cad4, 2, 0);
        UiTexture_GetOrLoad(0, data_0211cae0, 2, 0);
    }
    UiTexture_GetOrLoad(0, data_0211caf0, 2, 0);
    if (m != 7) {
        UiTexture_GetOrLoad(0, data_0211cafc, 2, 0);
        UiTexture_GetOrLoad(0, data_0211cb08, 2, 0);
    }
    if (m == 2) {
        if (Scene_GetSubmode() != 3) {
            UiTexture_GetOrLoad(0, data_0211cb14, 2, 0);
        }
    }
}
