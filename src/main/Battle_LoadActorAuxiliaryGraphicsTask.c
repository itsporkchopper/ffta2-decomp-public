#include "types.h"
extern u8 *Battle_GetContext(void);
extern struct { u32 pad; u8 f4; u8 pad2[7]; u32 n; } gBattleControl;
extern void UnitActorManager_LoadSplashGraphics(void *a, void *b, s32 c);
extern void UnitActorManager_LoadShadowTexture(void *a, void *b, s32 c, s32 d);
extern void UnitActorManager_LoadXLShadowTexture(void *a, void *b, s32 c, s32 d);
extern void SpriteAnim_RequestAllGraphicsUploads(void *p);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
void Battle_LoadActorAuxiliaryGraphicsTask(M *m)
{
    UnitActorManager_LoadSplashGraphics(Battle_GetContext() + 0x9db8, m, 1);
    UnitActorManager_LoadShadowTexture(Battle_GetContext() + 0x9db8, m, (*(s32 **)(Battle_GetContext() + 0xc454))[2], 1);
    if (gBattleControl.f4 & 2) {
        UnitActorManager_LoadXLShadowTexture(Battle_GetContext() + 0x9db8, m, (*(s32 **)(Battle_GetContext() + 0xc454))[2], 1);
    }
    SpriteAnim_RequestAllGraphicsUploads(Battle_GetContext() + 0x3dec);
    m->cb(4);
    gBattleControl.n = 1;
}
