#include "types.h"

typedef struct {
    u8 pad[8];
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
} H;

extern G gShop;
extern H data_ov008_02139b60;
extern u8 data_ov008_02139c48[];
extern u8 data_ov008_02139c24[];
extern u8 data_ov008_02139bfc[];
extern u8 data_ov008_02139bd8[];
extern u8 data_ov008_02139bb0[];
extern u32 data_ov008_02139b78[];

extern void MenuGraphics_ReleaseSubBgPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSubBgCharacters(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubBgTilemap(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubObjPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSprites(void *p, u32 a);
extern void Mem_FreeAny(u32 a);
extern void func_ov008_0213770c(void);
extern void Obj_DestroyById(void *p);

#pragma opt_strength_reduction off
void Shop_StopSubDisplayPreview(void)
{
    s32 i;
    gShop.f8 = 1;
    gShop.fc = 0;
    MenuGraphics_ReleaseSubBgPalette(data_ov008_02139c48, 1);
    MenuGraphics_ReleaseSubBgCharacters(data_ov008_02139c24, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(data_ov008_02139bfc, 0, 1);
    MenuGraphics_ReleaseSubObjPalette(data_ov008_02139bd8, 1);
    MenuGraphics_ReleaseSprites(data_ov008_02139bb0, 1);
    Mem_FreeAny(data_ov008_02139b60.f44);
    func_ov008_0213770c();
    i = 0;
    goto c;
b:
    Obj_DestroyById(&data_ov008_02139b78[i]);
    i++;
c:
    if (i < 7) goto b;
}
#pragma opt_strength_reduction reset
