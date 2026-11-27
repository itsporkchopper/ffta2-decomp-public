#include "types.h"
extern s32 Scene_GetSubmode(void);
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteForScene(s32 a)
{
    if (a == 2 && Scene_GetSubmode() == 0) goto z;
    if (a != 3) goto n;
z:
    Text_SelectAndUploadPrimaryFontPalette(0);
    return;
n:
    if (a == 2 && Scene_GetSubmode() == 8) goto t;
    if (a != 7) goto o;
t:
    Text_SelectAndUploadPrimaryFontPalette(2);
    return;
o:
    Text_SelectAndUploadPrimaryFontPalette(1);
}
