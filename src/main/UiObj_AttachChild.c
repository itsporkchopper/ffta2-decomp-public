#include "ui_object.h"



extern void UiObj_AddToRegistry(UiObj *object);

void UiObj_AttachChild(UiObj *parentNode, UiObj *childNode)
{
    if (childNode == 0) {
        return;
    }
    if (childNode->attached != 0) {
        return;
    }
    if (parentNode != 0 && parentNode->childCount < 4) {
        parentNode->children[parentNode->childCount] = childNode;
        parentNode->childCount++;
        parentNode->childOrderDirty = 1;
    }
    childNode->parent = parentNode;
    childNode->attached = 1;
    childNode->registryOrderDirty = 1;
    if (parentNode == 0) {
        UiObj_AddToRegistry(childNode);
    }
}
