#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; } Fl;
typedef struct { u8 pad[0x98]; Fl f98; } O;
extern void *UiElement_FindById(void *p, u32 id);
extern u32 Graphics_AdvancePolygonId(void);
extern void UiElement_ApplyReferencedImageListAttributesThunk(void *e, s32 a, u32 b);
extern void UiElement_ApplyStoredImageListAttributes(void *o, s32 a, u32 b);
void UiObj_RefreshImageListPolygonIds(O *o, u32 id)
{
    s32 i = 0;
    void *e;
    goto c;
b:
    if (id == Graphics_AdvancePolygonId()) goto done;
    i++;
c:
    if (i < 0x40) goto b;
done:
    if (o->f98.b0 != 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 8), 0, 0);
        e = UiElement_FindById((u8 *)o + 0x24, 0x10);
        UiElement_ApplyReferencedImageListAttributesThunk(e, 2, Graphics_AdvancePolygonId());
    } else {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0), 0, 0);
    }
    id = Graphics_AdvancePolygonId();
    UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x1a), 2, id);
    if (o->f98.b1 == 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x1d), 2, id);
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x36), 2, id);
    }
    UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x22), 2, id);
    if (o->f98.b2 != 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x25), 2, id);
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById((u8 *)o + 0x24, 0x3a), 2, id);
    }
    UiElement_ApplyStoredImageListAttributes(o, 2, id);
}
