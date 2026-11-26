#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

typedef struct G {
    s32 f0, f4, f8, fc, f10, f14, f18, f1c;
    s32 f20, f24;
    u8 pad28[0xfc - 0x28];
    s16 sfc;
    u8 pad_fe[0x108 - 0xfe];
    s32 f108;
    u8 pad10c[4];
    s32 f110;
    u8 pad114[0x118 - 0x114];
    u8 e[4][0x4c];
    u8 pad_e[0x530 - 0x118 - 4 * 0x4c];
    u8 f530[0x90];
    s32 f5c0, f5c4, f5c8;
} G;

extern G *data_ov006_02136200;
extern u16 data_ov006_02136100;
extern s32 data_0212f280;
extern void func_020e8964(CB *, s32);
extern void UiTextPanel_HideById(s32);
extern void Efx_RequestHandleRelease(s32);
extern void TextObject_DestroyById(s32);
extern void UiObj_RequestDestroy(s32);
extern s32 UiObj_TestRegistryAbsence(s32);
extern void func_020e0f6c(void);
extern void Task_SetPostCallback(CB *, s32);
extern void Task_Kill(s32);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void WorldMapMini_ReleaseSubPalettesAndCharacters(s32);
extern void WorldMapMini_ReleaseSubBgTilemaps(s32);
extern void WorldMapMini_ReleaseSubBg0Tilemap(s32);
extern void func_02026e88(void);
extern void func_02083d20(void);
extern void UiResource_FreeLoadedData(s32);
extern void func_020a2c4c(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void func_020b1950(void);
extern void func_020f65b8(void);
extern void Mem_Free(s32);
extern void GraphicsHeap_Shutdown(void);

#pragma opt_strength_reduction off
void WorldMapMini_Cleanup(CB *a)
{
    s32 i;
    s32 h;
    func_020e8964(a, 0x21);
    UiTextPanel_HideById(0x80);
    i = 0;
    goto cond;
body:
    if (*(s32 *)(data_ov006_02136200->e[0] + i * 0x4c) != 0) {
        Efx_RequestHandleRelease(*(s32 *)(data_ov006_02136200->e[0] + i * 0x4c + 4));
        *(s32 *)(data_ov006_02136200->e[0] + i * 0x4c) = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
    if (data_ov006_02136200->sfc != -1) TextObject_DestroyById(data_ov006_02136200->sfc);
    UiObj_RequestDestroy(data_ov006_02136200->f20);
    UiObj_RequestDestroy(data_ov006_02136200->f24);
    UiObj_RequestDestroy(data_ov006_02136200->f110);
    h = data_ov006_02136200->f20;
  w0:
    if (UiObj_TestRegistryAbsence(h) == 0) { a->f(1); goto w0; }
    h = data_ov006_02136200->f24;
  w1:
    if (UiObj_TestRegistryAbsence(h) == 0) { a->f(1); goto w1; }
    h = data_ov006_02136200->f110;
  w2:
    if (UiObj_TestRegistryAbsence(h) == 0) { a->f(1); goto w2; }
    a->f(2);
    func_020e0f6c();
    h = 0;
  w3:
    if (UiObj_TestRegistryAbsence(h) == 0) { a->f(1); goto w3; }
    Task_SetPostCallback(a, 0);
    Task_Kill(data_ov006_02136200->f0);
    Task_Kill(data_ov006_02136200->f4);
    Task_Kill(data_ov006_02136200->f8);
    Task_Kill(data_ov006_02136200->fc);
    Task_Kill(data_ov006_02136200->f10);
    Task_Kill(data_ov006_02136200->f14);
    switch (data_ov006_02136100) {
    case 2:
        SubOam_ClearRange(0, -1);
        MenuGraphics_QueueSubOam();
        MenuGraphics_ReleaseSprites(data_ov006_02136200->f530, 1);
        WorldMapMini_ReleaseSubPalettesAndCharacters(0);
        WorldMapMini_ReleaseSubBgTilemaps(0);
        WorldMapMini_ReleaseSubBg0Tilemap(0);
        break;
    case 6:
        break;
    }
    func_02026e88();
    func_02083d20();
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    UiResource_FreeLoadedData(data_ov006_02136200->f18);
    UiResource_FreeLoadedData(data_ov006_02136200->f1c);
    func_020a2c4c();
    UiResource_ReleaseAllLoadRequests();
    func_020b1950();
    func_020f65b8();
    if (data_ov006_02136200->f5c0 != 0) Mem_Free(data_ov006_02136200->f5c0);
    if (data_ov006_02136200->f5c4 != 0) Mem_Free(data_ov006_02136200->f5c4);
    if (data_ov006_02136200->f5c8 != 0) Mem_Free(data_ov006_02136200->f5c8);
    Mem_Free(data_ov006_02136200->f108);
    Mem_Free((s32)data_ov006_02136200);
    data_ov006_02136200 = 0;
    GraphicsHeap_Shutdown();
}
#pragma opt_strength_reduction reset
