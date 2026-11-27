#include "types.h"
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad9;
    u16 fa;
    u8 fc;
    u8 padd;
    u16 fe;
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
    u8 f1a;
} P;
extern s32 gTextEntryDetailSubstitutionValue;
extern u16 gTextSubstitutionToken4MessageId;
extern s32 gTextSubstitutionToken5Value;
extern u16 gTextSubstitutionToken6MessageId;
extern s32 gTextSubstitutionToken7Value;
extern u16 gTextSubstitutionToken8MessageId;
extern s32 gTextSubstitutionToken9Value;
extern u16 gTextSubstitutionToken10MessageId;
extern s32 gTextSubstitutionToken11Value;
extern u16 gTextSubstitutionToken41MessageId;
extern s32 gTextSubstitutionToken42Value;
extern u16 gTextSubstitutionToken43MessageId;
extern s32 gTextSubstitutionToken44Value;
extern s32 Inventory_GetOwnedMinusEquippedCount(u32);
void Text_SetEntryDetailSubstitutions(P *p)
{
    s32 a;
    s32 b;
    if (p->f4 != -1) gTextEntryDetailSubstitutionValue = p->f4;
    if (p->f8 >= 1) {
        gTextSubstitutionToken4MessageId = p->fa + 0x2af8;
        a = p->fc;
        b = a - Inventory_GetOwnedMinusEquippedCount(p->fa);
        if (b <= 0) b = a;
        gTextSubstitutionToken5Value = b;
    }
    if (p->f8 >= 2) {
        gTextSubstitutionToken6MessageId = p->fe + 0x2af8;
        a = p->f10;
        b = a - Inventory_GetOwnedMinusEquippedCount(p->fe);
        if (b <= 0) b = a;
        gTextSubstitutionToken7Value = b;
    }
    if (p->f12 >= 1) {
        gTextSubstitutionToken8MessageId = p->f13 + 0x429b;
        gTextSubstitutionToken9Value = p->f14;
    }
    if (p->f12 >= 2) {
        gTextSubstitutionToken10MessageId = p->f15 + 0x429b;
        gTextSubstitutionToken11Value = p->f16;
    }
    if (p->f12 >= 3) {
        gTextSubstitutionToken41MessageId = p->f17 + 0x429b;
        gTextSubstitutionToken42Value = p->f18;
    }
    if (p->f12 >= 4) {
        gTextSubstitutionToken43MessageId = p->f19 + 0x429b;
        gTextSubstitutionToken44Value = p->f1a;
    }
}
