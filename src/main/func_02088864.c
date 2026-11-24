#include "types.h"

typedef struct { u8 pad[0x60]; s32 f60; } G;
extern G data_0212ee2c;
extern const char data_0211cb44[];
extern const char data_0211cb54[];
extern s32 Scene_GetSubmode(void);
extern void func_020dffe4(s32 a);
extern void func_020a4b40(void);
extern void UiTexture_FindByName(const char *s);
extern void func_020a2d04(void);
extern void func_020e1940(void);

void func_02088864(void)
{
    G *g = &data_0212ee2c;
    if (Scene_GetSubmode() == 8 || g->f60 == 0) {
        return;
    }
    func_020dffe4(0);
    func_020a4b40();
    UiTexture_FindByName(data_0211cb44);
    func_020a2d04();
    UiTexture_FindByName(data_0211cb54);
    func_020a2d04();
    func_020e1940();
    g->f60 = 0;
}
