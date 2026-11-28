#include "types.h"

typedef struct {
    u8 pad[0x78];
    u32 b0 : 1;
    u32 releaseStorage : 1;
    u32 pad2 : 8;
    u32 pooledRecordInUse : 1;
    u32 poolReservationCode : 8;
    u32 rest : 13;
} UiObjectReleaseAccess;

extern void UiElements_ReleaseStorage(void *elementStorage);
extern void UiObj_RemoveFromRegistry(void *object);
extern void Mem_Free(void *allocation);

void UiObj_ReleaseRecord(UiObjectReleaseAccess *object)
{
    if (object == 0) {
        return;
    }
    UiElements_ReleaseStorage((u8 *)object + 0x24);
    UiObj_RemoveFromRegistry(object);
    if (object->releaseStorage == 0) {
        return;
    }
    if (object->pooledRecordInUse != 0) {
        object->pooledRecordInUse = 0;
        object->poolReservationCode = 0;
    } else {
        Mem_Free(object);
    }
}
