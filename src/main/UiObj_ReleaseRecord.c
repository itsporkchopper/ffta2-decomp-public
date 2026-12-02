#include "ui_object.h"



extern void UiElements_ReleaseStorage(void *elementStorage);
extern void UiObj_RemoveFromRegistry(void *object);
extern void Mem_Free(void *allocation);

void UiObj_ReleaseRecord(UiObj *object)
{
    if (object == 0) {
        return;
    }
    UiElements_ReleaseStorage(&((UiObj *)object)->elementStorage);
    UiObj_RemoveFromRegistry(object);
    if (object->releaseStorage == 0) {
        return;
    }
    if (object->pooledSlotInUse != 0) {
        object->pooledSlotInUse = 0;
        object->poolSlotId = 0;
    } else {
        Mem_Free(object);
    }
}
