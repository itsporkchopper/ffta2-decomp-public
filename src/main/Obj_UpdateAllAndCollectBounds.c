#include "obj_bounds_storage.h"
#include "obj_window.h"
#pragma opt_propagation off
extern ObjWindowManager gObjManager;
extern s32 Obj_UpdateMessageWindow(ObjMessageWindow *messageWindow);
extern s32 Obj_UpdateFramedWindow(ObjFramedWindow *framedWindow);
extern s32 Obj_UpdateListWindow(ObjListWindow *listWindow);
extern void Obj_DestroyById(s32 *objectIdInOut);
void Obj_UpdateAllAndCollectBounds(void)
{
    ObjWindow *nextObject;
    ObjWindow *object;
    s32 boundsInsetX;
    s32 boundsInsetY;
    s32 collectBounds;
    boundsInsetX = 0;
    boundsInsetY = 0;
    object = gObjManager.objectList->head;
    goto cond;
body:
    nextObject = object->next;
    collectBounds = 0;
    switch (object->kind) {
    case 0:
        boundsInsetX = 12;
        boundsInsetY = 6;
        collectBounds = 1;
        if (Obj_UpdateMessageWindow((ObjMessageWindow *)object) != 0) {
            Obj_DestroyById(&object->id);
            collectBounds = 0;
        }
        break;
    case 1:
        boundsInsetX = -2;
        boundsInsetY = -1;
        if (((ObjFramedWindow *)object)->frameStyle == 0) collectBounds = 1;
        if (Obj_UpdateFramedWindow((ObjFramedWindow *)object) != 0) {
            Obj_DestroyById(&object->id);
            collectBounds = 0;
        }
        break;
    case 2:
        boundsInsetX = -2;
        boundsInsetY = -1;
        collectBounds = 1;
        if (Obj_UpdateListWindow((ObjListWindow *)object) != 0) {
            Obj_DestroyById(&object->id);
            collectBounds = 0;
        }
        break;
    case 3:
        break;
    }
    if (object->destroyWhenClosed != 0 && object->statusCode == 5) Obj_DestroyById(object->closeDestroyObjectIdInOut);
    if (collectBounds != 0 && gObjManager.boundsCount < 3 && object->statusCode != 5) {
        s32 frameScaleFx12 = object->frameScaleFx12;
        s32 boundsIndex = gObjManager.boundsCount++;
        ObjBoundsRecord *boundsRect = &gObjBoundsRectangles[boundsIndex];
        s32 unscaledLeft, x1, unscaledTop, y1, halfWidth, halfHeight, scaledHalfWidth, scaledHalfHeight;
        s16 centerX, centerY;
        boundsRect->firstPoint.x = object->x + boundsInsetX;
        boundsRect->firstPoint.y = object->y + boundsInsetY;
        boundsRect->secondPoint.x = object->x + object->width - boundsInsetX;
        boundsRect->secondPoint.y = object->y + object->height - boundsInsetY;
        if (boundsRect->firstPoint.x > boundsRect->secondPoint.x) boundsRect->firstPoint.x = boundsRect->secondPoint.x;
        if (boundsRect->firstPoint.y > boundsRect->secondPoint.y) boundsRect->firstPoint.y = boundsRect->secondPoint.y;
        unscaledLeft = boundsRect->firstPoint.x;
        x1 = boundsRect->secondPoint.x;
        unscaledTop = boundsRect->firstPoint.y;
        y1 = boundsRect->secondPoint.y;
        x1 = (x1 - unscaledLeft) << 15;
        y1 = (y1 - unscaledTop) << 15;
        centerX = unscaledLeft + (x1 >> 16);
        halfWidth = x1 >> 16;
        centerY = unscaledTop + (y1 >> 16);
        halfHeight = y1 >> 16;
        scaledHalfWidth = halfWidth * frameScaleFx12 >> 12;
        boundsRect->firstPoint.x = centerX - scaledHalfWidth;
        scaledHalfHeight = halfHeight * frameScaleFx12 >> 12;
        boundsRect->secondPoint.x = scaledHalfWidth + centerX;
        boundsRect->firstPoint.y = centerY - scaledHalfHeight;
        boundsRect->secondPoint.y = scaledHalfHeight + centerY;
    }
    object = nextObject;
cond:
    if (object != 0) goto body;
}
