#include "types.h"
#pragma opt_propagation off
typedef struct ObjectUpdateBoundsAccessView ObjectUpdateBoundsAccessView;
struct ObjectUpdateBoundsAccessView {
    s32 pad0; ObjectUpdateBoundsAccessView *nextObject; s32 objectId; s32 objectKind;
    s16 windowX; s16 windowY; u16 windowWidth; u8 windowHeight;
    u8 p1[0x1a4 - 0x17];
    s32 windowStatusCode; s32 frameScaleFx12;
    u8 p2[0x268 - 0x1ac]; s32 *closeDestroyObjectIdInOut; u32 pad270; u32 destroyWhenClosed : 1;
    u8 p3[0x388 - 0x274]; s32 f388;
};
typedef struct { ObjectUpdateBoundsAccessView *head; u16 n; } ObjectUpdateListPrefixView;
typedef struct { u8 boundsCount; u8 pad[3]; ObjectUpdateListPrefixView *objectList; ObjectUpdateBoundsAccessView *cur; } ObjectBoundsManagerPrefixView;
typedef struct { s16 left, top, right, bottom; } ObjectBoundsRectS16;
extern ObjectBoundsManagerPrefixView gObjManager;
extern ObjectBoundsRectS16 gObjBoundsRectangles[];
extern s32 Obj_UpdateMessageWindow(ObjectUpdateBoundsAccessView *messageWindow);
extern s32 Obj_UpdateFramedWindow(ObjectUpdateBoundsAccessView *framedWindow);
extern s32 Obj_UpdateListWindow(ObjectUpdateBoundsAccessView *listWindow);
extern void Obj_DestroyById(s32 *objectIdInOut);
void Obj_UpdateAllAndCollectBounds(void)
{
    ObjectUpdateBoundsAccessView *nextObject;
    ObjectUpdateBoundsAccessView *object;
    s32 boundsInsetX;
    s32 boundsInsetY;
    s32 collectBounds;
    boundsInsetX = 0;
    boundsInsetY = 0;
    object = gObjManager.objectList->head;
    goto cond;
body:
    nextObject = object->nextObject;
    collectBounds = 0;
    switch (object->objectKind) {
    case 0:
        boundsInsetX = 12;
        boundsInsetY = 6;
        collectBounds = 1;
        if (Obj_UpdateMessageWindow(object) != 0) {
            Obj_DestroyById((s32 *)((u8 *)object + 8));
            collectBounds = 0;
        }
        break;
    case 1:
        boundsInsetX = -2;
        boundsInsetY = -1;
        if (object->f388 == 0) collectBounds = 1;
        if (Obj_UpdateFramedWindow(object) != 0) {
            Obj_DestroyById((s32 *)((u8 *)object + 8));
            collectBounds = 0;
        }
        break;
    case 2:
        boundsInsetX = -2;
        boundsInsetY = -1;
        collectBounds = 1;
        if (Obj_UpdateListWindow(object) != 0) {
            Obj_DestroyById((s32 *)((u8 *)object + 8));
            collectBounds = 0;
        }
        break;
    case 3:
        break;
    }
    if (object->destroyWhenClosed != 0 && object->windowStatusCode == 5) Obj_DestroyById(object->closeDestroyObjectIdInOut);
    if (collectBounds != 0 && gObjManager.boundsCount < 3 && object->windowStatusCode != 5) {
        s32 frameScaleFx12 = object->frameScaleFx12;
        s32 boundsIndex = gObjManager.boundsCount++;
        ObjectBoundsRectS16 *boundsRect = &gObjBoundsRectangles[boundsIndex];
        s32 unscaledLeft, x1, unscaledTop, y1, halfWidth, halfHeight, scaledHalfWidth, scaledHalfHeight;
        s16 centerX, centerY;
        boundsRect->left = object->windowX + boundsInsetX;
        boundsRect->top = object->windowY + boundsInsetY;
        boundsRect->right = object->windowX + object->windowWidth - boundsInsetX;
        boundsRect->bottom = object->windowY + object->windowHeight - boundsInsetY;
        if (boundsRect->left > boundsRect->right) boundsRect->left = boundsRect->right;
        if (boundsRect->top > boundsRect->bottom) boundsRect->top = boundsRect->bottom;
        unscaledLeft = boundsRect->left;
        x1 = boundsRect->right;
        unscaledTop = boundsRect->top;
        y1 = boundsRect->bottom;
        x1 = (x1 - unscaledLeft) << 15;
        y1 = (y1 - unscaledTop) << 15;
        centerX = unscaledLeft + (x1 >> 16);
        halfWidth = x1 >> 16;
        centerY = unscaledTop + (y1 >> 16);
        halfHeight = y1 >> 16;
        scaledHalfWidth = halfWidth * frameScaleFx12 >> 12;
        boundsRect->left = centerX - scaledHalfWidth;
        scaledHalfHeight = halfHeight * frameScaleFx12 >> 12;
        boundsRect->right = scaledHalfWidth + centerX;
        boundsRect->top = centerY - scaledHalfHeight;
        boundsRect->bottom = scaledHalfHeight + centerY;
    }
    object = nextObject;
cond:
    if (object != 0) goto body;
}
