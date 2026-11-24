#include "types.h"

typedef struct {
    u8 pad[0x78];
    u32 b0 : 1;
    u32 releaseStorage : 1;
    u32 pad2 : 8;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectReleaseAccess;

extern void UiElements_ReleaseStorage(void *p);
extern void UiObj_RemoveFromRegistry(void *p);
extern void Mem_Free(void *p);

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
    if (object->busy != 0) {
        object->busy = 0;
        object->id = 0;
    } else {
        Mem_Free(object);
    }
}
