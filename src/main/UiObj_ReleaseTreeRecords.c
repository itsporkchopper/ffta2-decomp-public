#include "ui_object.h"



extern UiObj *UiObj_StepPostorderCursor(UiObj *cursor, void *visitedObjectOut);
extern void UiObj_ReleaseRecord(void *object);
extern void UiObj_RemoveChildEntry(UiObj *parentNode, UiObj *childNode);

void UiObj_ReleaseTreeRecords(UiObj *treeRoot)
{
    UiObj *cursor;
    UiObj *parentNode;
    void *visitedObject;

    if (treeRoot->childCount != 0) {
        cursor = treeRoot;
        for (;;) {
            cursor = UiObj_StepPostorderCursor(cursor, &visitedObject);
            if (cursor == 0) break;
            if (visitedObject != 0) {
                UiObj_ReleaseRecord(visitedObject);
            }
        }
    }
    parentNode = treeRoot->parent;
    UiObj_ReleaseRecord(treeRoot);
    if (parentNode == 0) {
        return;
    }
    UiObj_RemoveChildEntry(parentNode, treeRoot);
}
