#include "ui_object.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; } Fl;
typedef struct { u8 pad[0x98]; Fl f98; } UiObjectPolygonIdAccess;
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 Graphics_AdvancePolygonId(void);
extern u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);
extern void UiElement_ApplyStoredImageListAttributes(void *object, s32 attributeMode, u32 attributeValue);
void UiObj_RefreshImageListPolygonIds(UiObjectPolygonIdAccess *object, u32 polygonId)
{
    s32 i = 0;
    void *element;
    goto c;
b:
    if (polygonId == Graphics_AdvancePolygonId()) goto done;
    i++;
c:
    if (i < 0x40) goto b;
done:
    if (object->f98.b0 != 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 8), 0, 0);
        element = UiElement_FindById(&((UiObj *)object)->elementStorage, 0x10);
        UiElement_ApplyReferencedImageListAttributesThunk(element, 2, Graphics_AdvancePolygonId());
    } else {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0), 0, 0);
    }
    polygonId = Graphics_AdvancePolygonId();
    UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x1a), 2, polygonId);
    if (object->f98.b1 == 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x1d), 2, polygonId);
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x36), 2, polygonId);
    }
    UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x22), 2, polygonId);
    if (object->f98.b2 != 0) {
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x25), 2, polygonId);
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x3a), 2, polygonId);
    }
    UiElement_ApplyStoredImageListAttributes(object, 2, polygonId);
}
